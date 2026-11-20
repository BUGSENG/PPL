/* Grid class implementation: simplify().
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

#include "ppl-config.h"
#include "assertions.hh"
#include "Grid_defs.hh"
#include "Integer_Overflow.hh"
#include "Linear_Expression_Impl_defs.hh"
#include <cstdint>
#include <limits>
#include <type_traits>

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
namespace {
using namespace Parma_Polyhedra_Library;

// Keep an admissible exact difference; otherwise its nonnegative residue
// fits because the positive modulus is a configured coefficient. Read all
// operands before assigning result, permitting operand aliasing. No row is
// changed here.
void
subtract_product_modulo(Coefficient& result,
                          Coefficient_traits::const_reference value,
                          Coefficient_traits::const_reference multiplier,
                          Coefficient_traits::const_reference factor,
                          Coefficient_traits::const_reference modulus) {
  PPL_ASSERT(modulus > 0);
  using Native = std::remove_cvref_t<decltype(result.raw_value())>;
  if constexpr (PPL_COEFFICIENT_BITS <= 32) {
    // One product of two N-bit signed values, followed by subtraction from
    // one N-bit value, fits this carrier for N<=32.
    using Wide = std::conditional_t<(PPL_COEFFICIENT_BITS <= 16),
                                     int32_t, int64_t>;
    const Wide difference = Wide(value.raw_value())
      - Wide(multiplier.raw_value()) * Wide(factor.raw_value());
    if (difference >= std::numeric_limits<Native>::min()
        && difference <= std::numeric_limits<Native>::max()) {
      result.raw_value() = static_cast<Native>(difference);
      return;
    }
    Wide residue = difference % Wide(modulus.raw_value());
    if (residue < 0) {
      residue += Wide(modulus.raw_value());
    }
    result.raw_value() = static_cast<Native>(residue);
  }
  else {
    int64_t product, difference;
    if (!Checked::Integer_Overflow::mul(int64_t(multiplier.raw_value()),
                                         int64_t(factor.raw_value()), product)
        && !Checked::Integer_Overflow::sub(int64_t(value.raw_value()), product,
                                            difference)) {
      result.raw_value() = static_cast<Native>(difference);
      return;
    }
    PPL_DIRTY_TEMP(mpz_class, residue);
    PPL_DIRTY_TEMP(mpz_class, a);
    PPL_DIRTY_TEMP(mpz_class, b);
    assign_r(residue, value, ROUND_NOT_NEEDED);
    assign_r(a, multiplier, ROUND_NOT_NEEDED);
    assign_r(b, factor, ROUND_NOT_NEEDED);
    mpz_submul(residue.get_mpz_t(), a.get_mpz_t(), b.get_mpz_t());
    assign_r(a, modulus, ROUND_NOT_NEEDED);
    mpz_mod(residue.get_mpz_t(), residue.get_mpz_t(), a.get_mpz_t());
    assign_r(result, residue, ROUND_NOT_NEEDED);
  }
}
// Form a complete two-product combination before admitting its result to
// coefficient storage. Only a proper congruence constant admits a residue.
using Native_Coefficient
  = std::remove_cvref_t<decltype(Coefficient().raw_value())>;

template <bool Subtract, bool Modulo = false>
void
assign_combination(Coefficient& result,
                    const Native_Coefficient x, const Native_Coefficient y,
                    const Native_Coefficient a, const Native_Coefficient b,
                    const Native_Coefficient modulus = 0) {
  using Native = Native_Coefficient;
  const auto store = [&](const int64_t value) {
    if (value >= std::numeric_limits<Native>::min()
        && value <= std::numeric_limits<Native>::max()) {
      result.raw_value() = static_cast<Native>(value);
    }
    else if constexpr (Modulo) {
      PPL_ASSERT(modulus > 0);
      int64_t residue = value % int64_t(modulus);
      if (residue < 0) {
        residue += int64_t(modulus);
      }
      result.raw_value() = static_cast<Native>(residue);
    }
    else {
      const Checked_Number<Native, Bounded_Integer_Coefficient_Policy>
        checked(value);
      result.raw_value() = checked.raw_value();
    }
  };
  if constexpr (PPL_COEFFICIENT_BITS <= 16) {
    // Two signed N-bit products and their sum fit int64_t for N<=16.
    const int64_t left = int64_t(a) * int64_t(x);
    const int64_t right = int64_t(b) * int64_t(y);
    store(Subtract ? left - right : left + right);
    return;
  }
  else {
    int64_t left, right, value;
    bool products_fit;
    if constexpr (PPL_COEFFICIENT_BITS <= 32) {
      left = int64_t(a) * int64_t(x);
      right = int64_t(b) * int64_t(y);
      products_fit = true;
    }
    else {
      products_fit
        = !Checked::Integer_Overflow::mul(int64_t(a), int64_t(x), left)
          && !Checked::Integer_Overflow::mul(int64_t(b), int64_t(y), right);
    }
    if (products_fit
        && !(Subtract ? Checked::Integer_Overflow::sub(left, right, value)
                       : Checked::Integer_Overflow::add(left, right, value))) {
      store(value);
      return;
    }
  }
  // A native carrier overflow does not establish a stored-result overflow.
  // Recompute from the original operands, never from truncated products.
  PPL_DIRTY_TEMP(mpz_class, exact);
  PPL_DIRTY_TEMP(mpz_class, factor);
  PPL_DIRTY_TEMP(mpz_class, other);
  assign_r(exact, x, ROUND_NOT_NEEDED);
  assign_r(factor, a, ROUND_NOT_NEEDED);
  mpz_mul(exact.get_mpz_t(), exact.get_mpz_t(), factor.get_mpz_t());
  assign_r(other, y, ROUND_NOT_NEEDED);
  assign_r(factor, b, ROUND_NOT_NEEDED);
  if constexpr (Subtract) {
    mpz_submul(exact.get_mpz_t(), other.get_mpz_t(), factor.get_mpz_t());
  }
  else {
    mpz_addmul(exact.get_mpz_t(), other.get_mpz_t(), factor.get_mpz_t());
  }
  if constexpr (Modulo) {
    assign_r(factor, std::numeric_limits<Native>::min(), ROUND_NOT_NEEDED);
    bool fits = exact >= factor;
    assign_r(factor, std::numeric_limits<Native>::max(), ROUND_NOT_NEEDED);
    fits = fits && exact <= factor;
    if (!fits) {
      PPL_ASSERT(modulus > 0);
      assign_r(factor, modulus, ROUND_NOT_NEEDED);
      mpz_mod(exact.get_mpz_t(), exact.get_mpz_t(), factor.get_mpz_t());
    }
  }
  const Checked_Number<Native, Bounded_Integer_Coefficient_Policy>
    checked(exact);
  result.raw_value() = checked.raw_value();
}

template <bool Subtract, typename Row>
void
combine_rows(Row& x, const Row& y,
              const Native_Coefficient a, const Native_Coefficient b,
              const dimension_type start, const dimension_type end) {
  PPL_ASSERT(&x != &y);
  if constexpr (std::is_same_v<Row, Dense_Row>) {
    for (dimension_type index = start; index < end; ++index) {
      assign_combination<Subtract>(x[index], x[index].raw_value(),
                                    y[index].raw_value(), a, b);
    }
  }
  else {
    auto i = x.lower_bound(start);
    // insert/reset update this internal end iterator; copied iterators
    // into the mutable tree would be invalidated by those operations.
    const auto& i_end = x.end();
    auto j = y.lower_bound(start);
    const auto j_end = y.lower_bound(end);
    Coefficient value;
    while ((i != i_end && i.index() < end) || j != j_end) {
      if (i != i_end && i.index() < end
          && (j == j_end || i.index() < j.index())) {
        assign_combination<Subtract>(value, (*i).raw_value(), 0, a, b);
        if (value == 0) {
          i = x.reset(i);
        }
        else {
          *i = value;
          ++i;
        }
      }
      else if (j != j_end
               && (i == i_end || i.index() >= end || j.index() < i.index())) {
        assign_combination<Subtract>(value, 0, (*j).raw_value(), a, b);
        if (value != 0) {
          i = x.insert(i, j.index(), value);
          ++i;
        }
        ++j;
      }
      else {
        assign_combination<Subtract>(value, (*i).raw_value(), (*j).raw_value(), a, b);
        if (value == 0) {
          i = x.reset(i);
        }
        else {
          *i = value;
          ++i;
        }
        ++j;
      }
    }
  }
}

#ifndef NDEBUG
// A Bezout identity can contain cancelling products outside Coefficient.
// Check it without imposing a new coefficient-range precondition.
bool
bezout_identity(Coefficient_traits::const_reference gcd,
                Coefficient_traits::const_reference s,
                Coefficient_traits::const_reference a,
                Coefficient_traits::const_reference t,
                Coefficient_traits::const_reference b) {
  int64_t left, right, sum;
  if (!Checked::Integer_Overflow::mul(int64_t(s.raw_value()),
                                       int64_t(a.raw_value()), left)
      && !Checked::Integer_Overflow::mul(int64_t(t.raw_value()),
                                           int64_t(b.raw_value()), right)
      && !Checked::Integer_Overflow::add(left, right, sum)) {
    return sum == int64_t(gcd.raw_value());
  }
  PPL_DIRTY_TEMP(mpz_class, exact);
  PPL_DIRTY_TEMP(mpz_class, x);
  PPL_DIRTY_TEMP(mpz_class, y);
  assign_r(exact, s, ROUND_NOT_NEEDED);
  assign_r(x, a, ROUND_NOT_NEEDED);
  mpz_mul(exact.get_mpz_t(), exact.get_mpz_t(), x.get_mpz_t());
  assign_r(x, t, ROUND_NOT_NEEDED);
  assign_r(y, b, ROUND_NOT_NEEDED);
  mpz_addmul(exact.get_mpz_t(), x.get_mpz_t(), y.get_mpz_t());
  assign_r(x, gcd, ROUND_NOT_NEEDED);
  return exact == x;
}
#endif
} // namespace
#endif

namespace Parma_Polyhedra_Library {

void
Grid::reduce_line_with_line(Grid_Generator& row, const Grid_Generator& pivot,
                            dimension_type column) {
  Coefficient_traits::const_reference pivot_column = pivot.expr.get(column);
  Coefficient_traits::const_reference row_column = row.expr.get(column);
  PPL_ASSERT(pivot_column != 0);
  PPL_ASSERT(row_column != 0);

  PPL_DIRTY_TEMP_COEFFICIENT(reduced_row_col);
  // Use reduced_row_col temporarily to hold the gcd.
  gcd_assign(reduced_row_col, pivot_column, row_column);
  // Store the reduced ratio between pivot[column] and row[column].
  PPL_DIRTY_TEMP_COEFFICIENT(reduced_pivot_col);
  exact_div_assign(reduced_pivot_col, pivot_column, reduced_row_col);
  exact_div_assign(reduced_row_col, row_column, reduced_row_col);
  // Multiply row, then subtract from it a multiple of pivot such that
  // the result in row[column] is zero.
  neg_assign(reduced_row_col);
  // pivot.space_dimension() is the index for the parameter divisor so we
  // start reducing the line at index pivot.space_dimension() - 2.
  row.expr.linear_combine(pivot.expr,
                          reduced_pivot_col, reduced_row_col,
                          column, pivot.expr.space_dimension());
  PPL_ASSERT(row.OK());
  PPL_ASSERT(row.expr.get(column) == 0);
}

void
Grid::reduce_equality_with_equality(Congruence& row,
                                    const Congruence& pivot,
                                    const dimension_type column) {
  // Assume two equalities.
  PPL_ASSERT(row.modulus() == 0 && pivot.modulus() == 0);

  Coefficient_traits::const_reference pivot_column = pivot.expr.get(column);
  Coefficient_traits::const_reference row_column = row.expr.get(column);
  PPL_ASSERT(pivot_column != 0);
  PPL_ASSERT(row_column != 0);

  PPL_DIRTY_TEMP_COEFFICIENT(reduced_row_col);
  // Use reduced_row_col temporarily to hold the gcd.
  gcd_assign(reduced_row_col, pivot_column, row_column);
  // Store the reduced ratio between pivot[column] and row[column].
  PPL_DIRTY_TEMP_COEFFICIENT(reduced_pivot_col);
  exact_div_assign(reduced_pivot_col, pivot_column, reduced_row_col);
  exact_div_assign(reduced_row_col, row_column, reduced_row_col);
  // Multiply row, then subtract from it a multiple of pivot such that
  // the result in row[column] is zero.
  neg_assign(reduced_row_col);
  row.expr.linear_combine(pivot.expr,
                          reduced_pivot_col, reduced_row_col,
                          0, column + 1);
  PPL_ASSERT(row.OK());
  PPL_ASSERT(row.expr.get(column) == 0);
}

template <typename R>
void
Grid::reduce_pc_with_pc(R& row, R& pivot,
                        const dimension_type column,
                        const dimension_type start,
                        const dimension_type end) {
  PPL_ASSERT(start <= end);
  PPL_ASSERT(start <= column);
  PPL_ASSERT(column < end);

  Linear_Expression& row_e = row.expr;
  Linear_Expression& pivot_e = pivot.expr;

  Coefficient_traits::const_reference pivot_column = pivot_e.get(column);
  Coefficient_traits::const_reference row_column = row_e.get(column);
  PPL_ASSERT(pivot_column != 0);
  PPL_ASSERT(row_column != 0);

  PPL_DIRTY_TEMP_COEFFICIENT(s);
  PPL_DIRTY_TEMP_COEFFICIENT(t);
  PPL_DIRTY_TEMP_COEFFICIENT(reduced_row_col);
  PPL_DIRTY_TEMP_COEFFICIENT(gcd);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  if (pivot_column.raw_value() == std::numeric_limits<Native_Coefficient>::min()
      || row_column.raw_value() == std::numeric_limits<Native_Coefficient>::min()) {
    // The input's positive magnitude need not fit its signed storage, even
    // when the positive gcd and both Bezout coefficients do. Own the working
    // magnitudes and admit only the three completed results.
    mpz_class x, y, divisor, left, right;
    assign_r(x, pivot_column, ROUND_NOT_NEEDED);
    assign_r(y, row_column, ROUND_NOT_NEEDED);
    mpz_gcdext(divisor.get_mpz_t(), left.get_mpz_t(), right.get_mpz_t(),
                 x.get_mpz_t(), y.get_mpz_t());
    using Admitted
      = Checked_Number<Native_Coefficient, Bounded_Integer_Coefficient_Policy>;
    const Admitted admitted_gcd(divisor), admitted_s(left), admitted_t(right);
    gcd.raw_value() = admitted_gcd.raw_value();
    s.raw_value() = admitted_s.raw_value();
    t.raw_value() = admitted_t.raw_value();
  }
  else
#endif
    gcdext_assign(gcd, s, t, pivot_column, row_column);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  PPL_ASSERT(bezout_identity(gcd, s, pivot_column, t, row_column));
#else
  PPL_ASSERT(pivot_e.get(column) * s + row_e.get(column) * t == gcd);
#endif

  // Store the reduced ratio between pivot[column] and row[column].
  PPL_DIRTY_TEMP_COEFFICIENT(reduced_pivot_col);
  exact_div_assign(reduced_pivot_col, pivot_column, gcd);
  exact_div_assign(reduced_row_col, row_column, gcd);

  // Multiply row, then subtract from it a multiple of pivot such that
  // the result in row[column] is zero.  Afterward, multiply pivot,
  // then add to it a (possibly negative) multiple of row such that
  // the result in pivot[column] is the smallest possible positive
  // integer.
  const Linear_Expression old_pivot_e = pivot_e;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  const auto apply = [&]<bool Subtract, typename Row>
    (Linear_Expression_Impl<Row>& x, const Linear_Expression_Impl<Row>& y,
     Coefficient_traits::const_reference c1,
     Coefficient_traits::const_reference c2,
     dimension_type first, const dimension_type last,
     const Native_Coefficient modulus) {
    if constexpr (std::is_same_v<R, Congruence>) {
      if (first == 0 && first < last) {
        const auto constant = [](const Row& coefficients)
          -> Coefficient_traits::const_reference {
          const auto i = coefficients.begin();
          return i != coefficients.end() && i.index() == 0
            ? *i : Coefficient_zero();
        };
        const auto value = constant(x.row).raw_value();
        const auto other = constant(y.row).raw_value();
        if (value != 0 || other != 0) {
          Coefficient result;
          assign_combination<Subtract, true>
            (result, value, other, c1.raw_value(), c2.raw_value(),
             modulus);
          x.Linear_Expression_Impl<Row>::set_inhomogeneous_term(result);
        }
        ++first;
      }
    }
    if (first == last) {
      return;
    }
    // Retain the backend's direct add/subtract and single-product paths.
    // These cannot lose a representable result through cancellation.
    if ((c1 == 1 && (c2 == 1 || c2 == -1))
        || c1 == 0 || c2 == 0) {
      if constexpr (!Subtract) {
        x.linear_combine_lax(y, c1, c2, first, last);
        return;
      }
      else if (c2.raw_value() != std::numeric_limits<Native_Coefficient>::min()) {
        x.linear_combine_lax(y, c1, -c2, first, last);
        return;
      }
    }
    combine_rows<Subtract>(x.row, y.row, c1.raw_value(), c2.raw_value(),
                            first, last);
    PPL_ASSERT(x.OK());
  };
  const auto reduce = [&]<typename Row>() {
    auto& target = static_cast<Linear_Expression_Impl<Row>&>(*row_e.impl);
    auto& source = static_cast<Linear_Expression_Impl<Row>&>(*pivot_e.impl);
    const auto& original
      = static_cast<const Linear_Expression_Impl<Row>&>(*old_pivot_e.impl);
    Native_Coefficient row_modulus = 0;
    Native_Coefficient pivot_modulus = 0;
    if constexpr (std::is_same_v<R, Congruence>) {
      row_modulus = row.modulus().raw_value();
      pivot_modulus = pivot.modulus().raw_value();
    }
    if (start < column) {
      apply.template operator()<false>(source, target, s, t,
                                        start, column, pivot_modulus);
      apply.template operator()<true>(target, original,
                                       reduced_pivot_col, reduced_row_col,
                                       start, column, row_modulus);
    }
    if (column + 1 < end) {
      apply.template operator()<false>(source, target, s, t,
                                        column + 1, end, pivot_modulus);
      apply.template operator()<true>(target, original,
                                       reduced_pivot_col, reduced_row_col,
                                       column + 1, end, row_modulus);
    }
  };
  PPL_ASSERT(row.representation() == pivot.representation());
  if (row.representation() == DENSE) {
    reduce.template operator()<Dense_Row>();
  }
  else {
    reduce.template operator()<Sparse_Row>();
  }
  pivot_e.set(column, gcd);
  row_e.set(column, Coefficient_zero());
#else
  pivot_e.linear_combine_lax(row_e, s, t, start, end);
  row_e.linear_combine(old_pivot_e, reduced_pivot_col, -reduced_row_col, start, end);
#endif
  PPL_ASSERT(pivot_e.get(column) == gcd);
  PPL_ASSERT(row_e.get(column) == 0);
}

void
Grid::reduce_parameter_with_line(Grid_Generator& row,
                                 const Grid_Generator& pivot,
                                 const dimension_type column,
                                 Swapping_Vector<Grid_Generator>& sys,
                                 const dimension_type total_num_columns) {
  // Very similar to reduce_congruence_with_equality below.  Any
  // change here may be needed there too.

  Coefficient_traits::const_reference pivot_column = pivot.expr.get(column);
  Coefficient_traits::const_reference row_column = row.expr.get(column);
  PPL_ASSERT(pivot_column != 0);
  PPL_ASSERT(row_column != 0);

  // Subtract one to allow for the parameter divisor column
  const dimension_type num_columns = total_num_columns - 1;

  // If the elements at column in row and pivot are the same, then
  // just subtract pivot from row.
  if (row_column == pivot_column) {
    row.expr.linear_combine(pivot.expr, Coefficient_one(), Coefficient{-1}, 0, num_columns);
    return;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(reduced_row_col);
  // Use reduced_row_col temporarily to hold the gcd.
  gcd_assign(reduced_row_col, pivot_column, row_column);
  // Store the reduced ratio between pivot[column] and row[column].
  PPL_DIRTY_TEMP_COEFFICIENT(reduced_pivot_col);
  exact_div_assign(reduced_pivot_col, pivot_column, reduced_row_col);
  exact_div_assign(reduced_row_col, row_column, reduced_row_col);


  // Since we are reducing the system to "strong minimal form",
  // ensure that the multiplier is positive, so that the preceding
  // diagonals (including the divisor) remain positive.  It's safe to
  // swap the signs as row[column] will still come out 0.
  if (reduced_pivot_col < 0) {
    neg_assign(reduced_pivot_col);
    neg_assign(reduced_row_col);
  }

  // Multiply row such that a multiple of pivot can be subtracted from
  // it below to render row[column] zero.  This requires multiplying
  // all other parameters to match.
  for (dimension_type index = sys.size(); index-- > 0; ) {
    Grid_Generator& gen = sys[index];
    if (gen.is_parameter_or_point()) {
      // Do not scale the last coefficient.
      gen.expr.mul_assign(reduced_pivot_col, 0, num_columns);
    }
  }

  // Subtract from row a multiple of pivot such that the result in
  // row[column] is zero.
  row.expr.linear_combine(pivot.expr,
                          Coefficient_one(), -reduced_row_col,
                          column, num_columns);
  PPL_ASSERT(row.expr.get(column) == 0);
}

void
Grid::reduce_congruence_with_equality(Congruence& row,
                                      const Congruence& pivot,
                                      const dimension_type column,
                                      Swapping_Vector<Congruence>& sys) {
  // Very similar to reduce_parameter_with_line above.  Any change
  // here may be needed there too.
  PPL_ASSERT(row.modulus() > 0 && pivot.modulus() == 0);

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  const auto subtract_pivot = [&](Coefficient_traits::const_reference factor) {
    const auto combine = [&]<typename Row>(Linear_Expression_Impl<Row>& x,
                                           const Linear_Expression_Impl<Row>& y) {
      // Read the constant from the borrowed row without another virtual call
      // or a sparse-tree search. No iterator survives a subsequent mutation.
      const auto constant = [](const Row& coefficients)
        -> Coefficient_traits::const_reference {
        if constexpr (std::is_same_v<Row, Dense_Row>) {
          return coefficients[0];
        }
        else {
          const auto first = coefficients.begin();
          return first != coefficients.end() && first.index() == 0
            ? *first : Coefficient_zero();
        }
      };
      Coefficient_traits::const_reference value = constant(x.row_data());
      Coefficient_traits::const_reference pivot_value = constant(y.row_data());
      const dimension_type end = x.row_data().size();
      // With |operand|<=b, both the product and difference fit the configured
      // range. Keep the existing whole-row arithmetic for this common case.
      constexpr int64_t bound
        = INT64_C(1) << ((PPL_COEFFICIENT_BITS - 2) / 2);
      const auto small = [](auto v) { return v >= -bound && v <= bound; };
      if (small(value.raw_value()) && small(factor.raw_value())
          && small(pivot_value.raw_value())) {
        x.linear_combine(y, Coefficient_one(), -factor, 0, end);
        return;
      }
      Coefficient residue;
      subtract_product_modulo(residue, value, factor, pivot_value, row.modulus());
      // Coordinates are real: only the constant admits modular reduction.
      x.linear_combine(y, Coefficient_one(), -factor, 1, end);
      x.Linear_Expression_Impl<Row>::set_inhomogeneous_term(residue);
    };
    // All rows of the containing congruence system share a representation.
    if (row.representation() == DENSE) {
      combine(static_cast<Linear_Expression_Impl<Dense_Row>&>(*row.expr.impl),
              static_cast<const Linear_Expression_Impl<Dense_Row>&>
                (*pivot.expr.impl));
    }
    else {
      combine(static_cast<Linear_Expression_Impl<Sparse_Row>&>(*row.expr.impl),
              static_cast<const Linear_Expression_Impl<Sparse_Row>&>
                (*pivot.expr.impl));
    }
  };
#endif

  Coefficient_traits::const_reference pivot_column = pivot.expr.get(column);
  Coefficient_traits::const_reference row_column = row.expr.get(column);

  // If the elements at `column' in row and pivot are the same, then
  // just subtract `pivot' from `row'.
  if (row_column == pivot_column) {
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
    subtract_pivot(Coefficient_one());
#else
    row.expr -= pivot.expr;
#endif
    return;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(reduced_row_col);
  // Use reduced_row_col temporarily to hold the gcd.
  gcd_assign(reduced_row_col, pivot_column, row_column);
  PPL_DIRTY_TEMP_COEFFICIENT(reduced_pivot_col);
  exact_div_assign(reduced_pivot_col, pivot_column, reduced_row_col);
  exact_div_assign(reduced_row_col, row_column, reduced_row_col);
  // Ensure that `reduced_pivot_col' is positive, so that the modulus
  // remains positive when multiplying the proper congruences below.
  // It's safe to swap the signs as row[column] will still come out 0.
  if (reduced_pivot_col < 0) {
    neg_assign(reduced_pivot_col);
    neg_assign(reduced_row_col);
  }
  // Multiply `row', including the modulus, by reduced_pivot_col.  To
  // keep all the moduli the same this requires multiplying all the
  // other proper congruences in the same way.
  for (dimension_type index = sys.size(); index-- > 0; ) {
    Congruence& cg = sys[index];
    if (cg.is_proper_congruence()) {
      cg.scale(reduced_pivot_col);
    }
  }
  // Subtract from row a multiple of pivot such that the result in
  // row[column] is zero.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  subtract_pivot(reduced_row_col);
#else
  sub_mul_assign(row.expr, reduced_row_col, pivot.expr);
#endif
  PPL_ASSERT(row.expr.get(column) == 0);
}

#ifndef NDEBUG
/*! Checks the zero tail before redundant rows are discarded.
    \tparam M Congruence_System or Grid_Generator_System.
    \tparam R The corresponding Congruence or Grid_Generator row type.
    \param system System being simplified.
    \param first First row in the inclusive range.
    \param last Last row in the inclusive range.
    \param row_size Number of leading columns to inspect.
    \return True when every inspected coefficient is zero.
    @satisfies PPL-SPEC-001250
*/
template <typename M, typename R>
bool
Grid::rows_are_zero(M& system, dimension_type first,
                    dimension_type last, dimension_type row_size) {
  while (first <= last) {
    const R& row = system[first++];
    if (!row.expr.all_zeroes(0, row_size)) {
      return false;
    }
  }
  return true;
}
#endif

/*! Normalizes an equivalent grid description.
 * @satisfies PPL-SPEC-001241
 * @satisfies PPL-SPEC-001250
 */
void
Grid::simplify(Grid_Generator_System& ggs, Dimension_Kinds& dimension_kinds) {
  PPL_ASSERT(!ggs.has_no_rows());
  // Changes here may also be required in the congruence version below.

  // Subtract one to allow for the parameter divisor column
  const dimension_type num_columns = ggs.space_dimension() + 1;

  if (dimension_kinds.size() != num_columns) {
    dimension_kinds.resize(num_columns);
  }

  const dimension_type num_rows = ggs.num_rows();
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  // In a discrete system all point/parameter coordinates and divisors
  // share their physical scale. Cancel it only while doing elimination,
  // then restore it to preserve the existing strong-form storage scale.
  Coefficient working_scale = 0;
  for (dimension_type index = 0; index != num_rows; ++index) {
    const Grid_Generator& generator = ggs.sys.rows[index];
    if (generator.is_line()) {
      working_scale = 1;
      break;
    }
    Coefficient row_gcd = generator.expr.gcd(dimension_type{0},
                                             num_columns + 1);
    gcd_assign(working_scale, working_scale, row_gcd);
    if (working_scale == 1) break;
  }
  if (working_scale > 1) {
    for (dimension_type index = 0; index != num_rows; ++index)
      ggs.sys.rows[index].expr /= working_scale;
  }
#endif


  // For each dimension `dim' move or construct a row into position
  // `pivot_index' such that the row has zero in all elements
  // following column `dim' and a value other than zero in column
  // `dim'.
  dimension_type pivot_index = 0;
  dimension_type first_line = num_columns;
  dimension_type first_line_index = 0;
  for (dimension_type dim = 0; dim < num_columns; ++dim) {
    // Consider the pivot and following rows.
    dimension_type row_index = pivot_index;

    // Move down over rows which have zero in column `dim'.
    while ((row_index < num_rows)
           && (ggs.sys.rows[row_index].expr.get(dim) == 0)) {
      ++row_index;
    }

    if (row_index == num_rows) {
      // Element in column `dim' is zero in all rows from the pivot.
      dimension_kinds[dim] = GEN_VIRTUAL;
    }
    else {
      if (row_index != pivot_index) {
        using std::swap;
        swap(ggs.sys.rows[row_index], ggs.sys.rows[pivot_index]);
      }
      Grid_Generator& pivot = ggs.sys.rows[pivot_index];
      bool pivot_is_line = pivot.is_line();

      // Change the matrix so that the value at `dim' in every row
      // following `pivot_index' is 0, leaving an equivalent grid.
      while (row_index < (num_rows - 1)) {
        ++row_index;
        Grid_Generator& row = ggs.sys.rows[row_index];

        if (row.expr.get(dim) == 0) {
          continue;
        }

        if (row.is_line()) {
          if (pivot_is_line) {
            reduce_line_with_line(row, pivot, dim);
          }
          else {
            PPL_ASSERT(pivot.is_parameter_or_point());
            using std::swap;
            swap(row, pivot);
            pivot_is_line = true;
            reduce_parameter_with_line(row, pivot, dim, ggs.sys.rows,
                                       num_columns + 1);
          }
        }
        else {
          PPL_ASSERT(row.is_parameter_or_point());
          if (pivot_is_line) {
            reduce_parameter_with_line(row, pivot, dim, ggs.sys.rows,
                                       num_columns + 1);
          }
          else {
            PPL_ASSERT(pivot.is_parameter_or_point());
            reduce_pc_with_pc(row, pivot, dim, dim, num_columns);
          }
        }
      }

      if (pivot_is_line) {
        dimension_kinds[dim] = LINE;
        if (first_line == num_columns) {
          first_line = dim;
          first_line_index = pivot_index;
        }
      }
      else {
        PPL_ASSERT(pivot.is_parameter_or_point());
        dimension_kinds[dim] = PARAMETER;
      }

      // Since we are reducing the system to "strong minimal form",
      // ensure that a positive value follows the leading zeros.
      if (pivot.expr.get(dim) < 0) {
        pivot.expr.negate(dim, num_columns);
      }

      // Before the first line, all pivot rows scale together.  Thereafter
      // defer reduction until the line and parameter scales are final.
      if (first_line == num_columns) {
        reduce_reduced<Grid_Generator_System>
          (ggs.sys.rows, dim, pivot_index, dim, num_columns - 1, dimension_kinds);
      }

      ++pivot_index;
    }
  }

  // Clip any zero rows from the end of the matrix.
  if (num_rows > pivot_index) {
#ifndef NDEBUG
    const bool ret = rows_are_zero<Grid_Generator_System, Grid_Generator>
      (ggs,
       // index of first
       pivot_index,
       // index of last
       ggs.num_rows() - 1,
       // row size
       ggs.space_dimension() + 1);
    PPL_ASSERT(ret == true);
#endif
    ggs.sys.rows.resize(pivot_index);
  }

  // Later elimination can rescale point and parameter rows independently
  // of earlier line pivots. Reduce from the first such pivot after all
  // scales are final, including later parameter pivots affected by it.
  for (dimension_type dim = first_line, row = first_line_index;
       dim < num_columns; ++dim) {
    if (dimension_kinds[dim] != GEN_VIRTUAL) {
      reduce_reduced<Grid_Generator_System>
        (ggs.sys.rows, dim, row++, dim, num_columns - 1, dimension_kinds);
    }
  }

  // Ensure that the parameter divisors are the same as the system
  // divisor.
  const Coefficient& system_divisor = ggs.sys.rows[0].expr.inhomogeneous_term();
  for (dimension_type i = ggs.sys.rows.size() - 1,
         dim = num_columns - 1; dim > 0; --dim) {
    switch (dimension_kinds[dim]) {
    default:
      // All valid dimension kinds are handled by the case labels.
      break;
    case PARAMETER:
      ggs.sys.rows[i].set_divisor(system_divisor);
      FALLTHROUGH;
      // Fall through.
    case LINE:
      PPL_ASSERT(ggs.sys.rows[i].OK());
      --i;
      break;
    case GEN_VIRTUAL:
      break;
    }
  }

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  if (working_scale > 1) {
    for (dimension_type index = 0; index != ggs.num_rows(); ++index)
      ggs.sys.rows[index].expr *= working_scale;
  }
#endif

  ggs.unset_pending_rows();
  PPL_ASSERT(ggs.sys.OK());
}

/*! Normalizes an equivalent grid description.
 * @satisfies PPL-SPEC-001241
 * @satisfies PPL-SPEC-001250
 */
bool
Grid::simplify(Congruence_System& cgs, Dimension_Kinds& dimension_kinds) {
  PPL_ASSERT(cgs.space_dimension() != 0);
  // Changes here may also be required in the generator version above.

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  // Cancel each congruence's own representational factors before aligning
  // moduli. Retain a nonzero homogeneous-coordinate integrality row.
  for (Congruence& row : cgs.rows) {
    if (!row.is_proper_congruence()) continue;
    const dimension_type end = row.space_dimension() + 1;
    const dimension_type first = row.expr.first_nonzero(1, end);
    if (first == end && row.inhomogeneous_term() % row.modulus() == 0) {
      row.expr.set_inhomogeneous_term(Coefficient_one());
      row.set_modulus(Coefficient_one());
    }
    else if (first == end || row.expr.get(first) != 1
             || row.inhomogeneous_term() < 0
             || row.inhomogeneous_term() >= row.modulus()) {
      row.strong_normalize();
    }
    // A positive leading unit and an admitted constant residue already
    // prove positive sign, primitive scale and canonical residue.
  }
#endif
  // Normalize together to avoid rescaling earlier rows after each insertion.
  cgs.normalize_moduli();

  // NOTE: add one for the inhomogeneous term (but not the modulus).
  const dimension_type num_columns = cgs.space_dimension() + 1;

  if (dimension_kinds.size() != num_columns) {
    dimension_kinds.resize(num_columns);
  }

  const dimension_type num_rows = cgs.num_rows();

  // For each dimension `dim' move or construct a row into position
  // `pivot_index' such that the row has a value of zero in all
  // elements preceding column `dim' and some other value in column
  // `dim'.
  dimension_type pivot_index = 0;
  for (dimension_type dim = num_columns; dim-- > 0; ) {
    // Consider the pivot and following rows.
    dimension_type row_index = pivot_index;

    // Move down over rows which have zero in column `dim'.
    while ((row_index < num_rows) && (cgs.rows[row_index].expr.get(dim) == 0)) {
      ++row_index;
    }

    if (row_index == num_rows) {
      // Element in column `dim' is zero in all rows from the pivot,
      // or `cgs' is empty of rows.
      dimension_kinds[dim] = CON_VIRTUAL;
    }
    else {
      // Here row_index != num_rows.
      if (row_index != pivot_index) {
        using std::swap;
        swap(cgs.rows[row_index], cgs.rows[pivot_index]);
      }

      Congruence& pivot = cgs.rows[pivot_index];
      bool pivot_is_equality = pivot.is_equality();

      // Change the matrix so that the value at `dim' in every row
      // following `pivot_index' is 0, leaving an equivalent grid.
      while (row_index < (num_rows - 1)) {
        ++row_index;
        Congruence& row = cgs.rows[row_index];
        if (row.expr.get(dim) == 0) {
          continue;
        }

        if (row.is_equality()) {
          if (pivot_is_equality) {
            reduce_equality_with_equality(row, pivot, dim);
          }
          else {
            PPL_ASSERT(pivot.is_proper_congruence());
            using std::swap;
            swap(row, pivot);
            pivot_is_equality = true;
            reduce_congruence_with_equality(row, pivot, dim, cgs.rows);
          }
        }
        else {
          PPL_ASSERT(row.is_proper_congruence());
          if (pivot_is_equality) {
            reduce_congruence_with_equality(row, pivot, dim, cgs.rows);
          }
          else {
            PPL_ASSERT(pivot.is_proper_congruence());
            reduce_pc_with_pc(row, pivot, dim, dimension_type{0}, dim + 1);
          }
        }
      }

      if (pivot_is_equality) {
        dimension_kinds[dim] = EQUALITY;
      }
      else {
        PPL_ASSERT(pivot.is_proper_congruence());
        dimension_kinds[dim] = PROPER_CONGRUENCE;
      }

      // Since we are reducing the system to "strong minimal form",
      // ensure that a positive value follows the leading zeros.
      if (pivot.expr.get(dim) < 0) {
        pivot.expr.negate(0, dim + 1);
      }

      // Factor this row out of the preceding ones.
      reduce_reduced<Congruence_System>
        (cgs.rows, dim, pivot_index, dimension_type{0}, dim, dimension_kinds, false);

      PPL_ASSERT(cgs.OK());

      ++pivot_index;
    }
  }

  if (pivot_index > 0) {
    // If the last row is false then make it the equality 1 = 0, and
    // make it the only row.

#ifndef NDEBUG
    {
      const bool ret = rows_are_zero<Congruence_System, Congruence>
        (cgs,
         // index of first
         pivot_index,
         // index of last
         num_rows - 1,
         // row size
         num_columns);
      PPL_ASSERT(ret == true);
    }
#endif

    cgs.remove_trailing_rows(num_rows - pivot_index);
    Congruence& last_row = cgs.rows.back();

    switch (dimension_kinds[0]) {

    case PROPER_CONGRUENCE:
      if (last_row.inhomogeneous_term() % last_row.modulus() == 0) {
        break;
      }
      // The last row is a false proper congruence.
      last_row.set_modulus(Coefficient_zero());
      dimension_kinds[0] = EQUALITY;
      FALLTHROUGH;
      // Fall through.

    case EQUALITY:
      // The last row is a false equality, as all the coefficient terms
      // are zero while the inhomogeneous term (as a result of the
      // reduced form) is some other value.
      last_row.expr.set_inhomogeneous_term(Coefficient_one());
      dimension_kinds.resize(1);
      using std::swap;
      swap(cgs.rows[0], last_row);
      cgs.remove_trailing_rows(cgs.num_rows() - 1);
      PPL_ASSERT(cgs.OK());
      return true;

    default:
      break;
    }
  }
  else {
    // Either `cgs' is empty (it defines the universe) or every column
    // before the modulus column contains only zeroes.

    if (num_rows > 0) {
#ifndef NDEBUG
      const bool ret = rows_are_zero<Congruence_System, Congruence>
        (cgs,
         // index of first
         0,
         // index of last
         num_rows - 1,
         // row size
         num_columns);
      PPL_ASSERT(ret == true);
#endif
      // Ensure that a single row will remain for the integrality congruence.
      cgs.remove_trailing_rows(num_rows - 1);
    }

    // Set up the integrality congruence.
    dimension_kinds[0] = PROPER_CONGRUENCE;
    if (num_rows == 0) {
      Congruence cg;
      cg.set_modulus(Coefficient_one());
      cg.set_space_dimension(cgs.space_dimension());
      cg.expr.set_inhomogeneous_term(Coefficient_one());
      cgs.insert_verbatim(cg, Recycle_Input());

      PPL_ASSERT(cgs.OK());
      return false;
    }

    PPL_ASSERT(cgs.num_rows() == 1);
    cgs.rows.back().set_modulus(Coefficient_one());
  }

  // Ensure that the last row is the integrality congruence.
  if (dimension_kinds[0] == CON_VIRTUAL) {
    // The last row is virtual, append the integrality congruence.
    dimension_kinds[0] = PROPER_CONGRUENCE;
    Congruence new_last_row;
    new_last_row.set_space_dimension(cgs.space_dimension());
    new_last_row.set_modulus(Coefficient_one());
    // Try use an existing modulus.
    dimension_type row_index = cgs.num_rows();
    while (row_index-- > 0) {
      const Congruence& row = cgs[row_index];
      if (row.modulus() > 0) {
        new_last_row.set_modulus(row.modulus());
        break;
      }
    }
    new_last_row.expr.set_inhomogeneous_term(new_last_row.modulus());
    cgs.insert_verbatim(new_last_row, Recycle_Input());
  }
  else {
    cgs.rows.back().expr.set_inhomogeneous_term(cgs.rows.back().modulus());
  }

  // Since we are reducing the system to "strong minimal form",
  // factor the modified integrality congruence out of the other rows;
  reduce_reduced<Congruence_System>
    (cgs.rows, dimension_type{0}, cgs.num_rows() - 1, dimension_type{0}, dimension_type{0}, dimension_kinds, false);

  PPL_ASSERT(cgs.OK());
  return false;
}

} // namespace Parma_Polyhedra_Library

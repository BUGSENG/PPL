/* Grid class implementation: conversion().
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
#include "Grid_defs.hh"
#include <cstddef>
#include "Integer_Overflow.hh"
#include "Exact_Arithmetic.hh"
#include "Linear_Expression_Impl_defs.hh"
#include <limits>
#include <numeric>
#include <optional>
#include <type_traits>
#include <vector>

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
namespace {
using namespace Parma_Polyhedra_Library;

//! Request an owned unbounded replay of a transient conversion overflow.
struct Conversion_Needs_Exact {};

//! Check an inverse-column value without exposing a temporary range failure.
void
assign_conversion_value(Coefficient& result,
                        const Implementation::Exact_Arithmetic& value) {
  using Native = std::remove_cvref_t<decltype(Coefficient().raw_value())>;
  if (value.is_small()) {
    const int64_t n = value.small_value();
    if (n < std::numeric_limits<Native>::min()
        || n > std::numeric_limits<Native>::max()) {
      throw Conversion_Needs_Exact{};
    }
    result.raw_value() = static_cast<Native>(n);
    return;
  }
  const Implementation::Exact_Arithmetic low{
    Coefficient(std::numeric_limits<Native>::min())};
  const Implementation::Exact_Arithmetic high{
    Coefficient(std::numeric_limits<Native>::max())};
  if (value.compare(low) < 0 || value.compare(high) > 0)
    throw Conversion_Needs_Exact{};
  value.assign_to(result);
}

// Diagonal LCMs are working values. Only their exact quotients have to fit
// the configured coefficient storage used by the destination rows.
class Conversion_Diagonal_LCM {
public:
  using Native = std::remove_cvref_t<decltype(Coefficient().raw_value())>;

  // Every diagonal supplied by a regular triangular source is positive.
  void extend(Coefficient_traits::const_reference diagonal) {
    const Native b = diagonal.raw_value();
    if (!unbounded_) {
      Native product;
      if (!Checked::Integer_Overflow::mul(
            Native(native_ / std::gcd(native_, b)), b, product)) {
        native_ = product;
        return;
      }
      unbounded_.emplace();
      assign_r(*unbounded_, diagonal, ROUND_NOT_NEEDED);
      PPL_DIRTY_TEMP(mpz_class, previous);
      assign_r(previous, native_, ROUND_NOT_NEEDED);
      mpz_lcm(unbounded_->get_mpz_t(), unbounded_->get_mpz_t(),
              previous.get_mpz_t());
      return;
    }
    PPL_DIRTY_TEMP(mpz_class, value);
    assign_r(value, diagonal, ROUND_NOT_NEEDED);
    mpz_lcm(unbounded_->get_mpz_t(), unbounded_->get_mpz_t(),
            value.get_mpz_t());
  }

  void quotient(Coefficient& result,
                 Coefficient_traits::const_reference divisor) const {
    if (!unbounded_) {
      result.raw_value() = Native(native_ / divisor.raw_value());
      return;
    }
    PPL_DIRTY_TEMP(mpz_class, value);
    PPL_DIRTY_TEMP(mpz_class, quotient);
    assign_r(value, divisor, ROUND_NOT_NEEDED);
    mpz_divexact(quotient.get_mpz_t(), unbounded_->get_mpz_t(),
                 value.get_mpz_t());
    // This also checks the destination range for native profiles.
    const Checked_Number<Native, Bounded_Integer_Coefficient_Policy>
      checked(quotient);
    result.raw_value() = checked.raw_value();
  }

  bool is_positive() const {
    return unbounded_ ? *unbounded_ > 0 : native_ > 0;
  }

private:
  Native native_ = 1;
  std::optional<mpz_class> unbounded_;
};
} // namespace
#endif

namespace Parma_Polyhedra_Library {

// X 0 0 0  upside down, so  x x x X
// x X 0 0                   x x X 0
// x x X 0                   x X 0 0
// x x x X                   X 0 0 0
//
// Where X is greater than zero and x is an integer.
/* @satisfies PPL-SPEC-001250 */
bool
Grid::lower_triangular(const Congruence_System& sys,
                       const Dimension_Kinds& dimension_kinds) {
  const dimension_type num_columns = sys.space_dimension() + 1;

  // Check for easy square failure case.
  if (sys.num_rows() > num_columns) {
    return false;
  }

  // Check triangularity.

  dimension_type row = 0;
  for (dimension_type dim = num_columns; dim-- > 0; ) {
    if (dimension_kinds[dim] == CON_VIRTUAL) {
      continue;
    }
    const Congruence& cg = sys[row];
    ++row;
    // Check diagonal.
    if (cg.expr.get(dim) <= 0) {
      return false;
    }
    if (!cg.expr.all_zeroes(dim + 1, num_columns)) {
      return false;
    }
  }

  // Check squareness.
  return row == sys.num_rows();
}

// X x x x
// 0 X x x
// 0 0 X x
// 0 0 0 X
//
// Where X is greater than zero and x is an integer.
/* @satisfies PPL-SPEC-001250 */
bool
Grid::upper_triangular(const Grid_Generator_System& sys,
                       const Dimension_Kinds& dimension_kinds) {
  dimension_type num_columns = sys.space_dimension() + 1;
  dimension_type row = sys.num_rows();

  // Check for easy square fail case.
  if (row > num_columns) {
    return false;
  }

  // Check triangularity.
  while (num_columns > 0) {
    --num_columns;
    if (dimension_kinds[num_columns] == GEN_VIRTUAL) {
      continue;
    }
    const Grid_Generator& gen = sys[--row];
    // Check diagonal.
    if (gen.expr.get(num_columns) <= 0) {
      return false;
    }
    // Check elements preceding diagonal.
    if (!gen.expr.all_zeroes(0, num_columns)) {
      return false;
    }
  }

  // Check for squareness.
  return num_columns == row;
}


#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
template <typename Descriptor>
void
Grid::divide_conversion_column(const Coefficient& multiplier, Descriptor& target,
                           Swapping_Vector<Descriptor>& rows,
                           dimension_type count,
                           Coefficient_traits::const_reference divisor,
                           dimension_type column) {
  PPL_ASSERT(multiplier > 0 && divisor > 0);
  if (multiplier == 1) {
    target.expr.exact_div_assign(divisor, column, column + 1);
    return;
  }
  using Native = std::remove_cvref_t<decltype(Coefficient().raw_value())>;
  const Native factor = divisor.raw_value() / multiplier.raw_value();
  Coefficient quotient;
  quotient.raw_value() = target.expr.get(column).raw_value() / factor;
  const auto coupled = [](const Descriptor& row) {
    if constexpr (std::is_same_v<Descriptor, Congruence>)
      return row.is_proper_congruence();
    else
      return row.is_parameter_or_point();
  };
  const bool group = coupled(target);
  const auto rescale = [&](Descriptor& item) {
    const auto coefficients = [&](auto& row) {
      for (auto i = row.begin(), end = row.end(); i != end; ++i) {
        if (&item == &target && i.index() == column) {
          (*i).raw_value() = quotient.raw_value();
        }
        else {
          Native product;
          if (Checked::Integer_Overflow::mul((*i).raw_value(),
                                              multiplier.raw_value(), product)) {
            throw Conversion_Needs_Exact{};
          }
          (*i).raw_value() = product;
        }
      }
    };
    if (item.representation() == DENSE)
      coefficients(static_cast<Linear_Expression_Impl<Dense_Row>&>
                     (*item.expr.impl).row);
    else
      coefficients(static_cast<Linear_Expression_Impl<Sparse_Row>&>
                     (*item.expr.impl).row);
  };
  // LCM quotients initialize a primitive coupled group; unimodular column
  // updates preserve that gcd. Minimal scaling F followed by this entry's
  // exact division preserves it too: gcd(old_value/g, F) is one. There is
  // consequently no additional common factor to cancel after this step.
  // Fuse the selected product/division. Any other oversized working entry
  // requests replay of the complete inverse before final admission.
  // No iterator escapes or is invalidated.
  if (group) {
    for (dimension_type i = 0; i < count; ++i)
      if (coupled(rows[i])) rescale(rows[i]);
  }
  else rescale(target);
}
#endif


#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
/*! \brief Replay inverse-column arithmetic in independently owned integers.

  Require the same triangular source and initialized diagonal destination as
  conversion. Own all working coefficients; preserve source rows and kinds.
  Convert before stored coefficient admission so future divisions can cancel
  oversized inverse-column temporaries. A final unrepresentable entry raises
  the configured range exception. No working row borrows descriptor storage.

  @satisfies PPL-SPEC-001241
  @satisfies PPL-SPEC-001250
*/
template <typename Source, typename Destination>
void
Grid::invert_conversion_rows(const Swapping_Vector<Source>& source,
                              Swapping_Vector<Destination>& destination,
                              const Dimension_Kinds& kinds) {
  const dimension_type dims = kinds.size();
  PPL_DIRTY_TEMP(std::vector<std::vector<mpz_class>>, input);
  PPL_DIRTY_TEMP(std::vector<std::vector<mpz_class>>, output);
  input.resize(source.size());
  output.resize(destination.size());
  for (dimension_type i = 0; i < source.size(); ++i) {
    input[i].resize(dims);
    for (dimension_type j = 0; j < dims; ++j)
      assign_r(input[i][j], source[i].expr.get(j), ROUND_NOT_NEEDED);
  }
  for (dimension_type i = 0; i < destination.size(); ++i) {
    const dimension_type width = destination[i].expr.space_dimension() + 1;
    output[i].resize(width);
    for (dimension_type j = 0; j < width; ++j)
      assign_r(output[i][j], destination[i].expr.get(j), ROUND_NOT_NEEDED);
  }
  const auto coupled = [&](dimension_type i) {
    if constexpr (std::is_same_v<Destination, Congruence>)
      return destination[i].is_proper_congruence();
    else return destination[i].is_parameter_or_point();
  };
  PPL_DIRTY_TEMP(mpz_class, factor);
  PPL_DIRTY_TEMP(mpz_class, common);
  const auto divide_column = [&](dimension_type row, dimension_type column,
                                 const mpz_class& diagonal) {
    mpz_gcd(common.get_mpz_t(), output[row][column].get_mpz_t(),
              diagonal.get_mpz_t());
    mpz_divexact(factor.get_mpz_t(), diagonal.get_mpz_t(), common.get_mpz_t());
    if (factor != 1) {
      for (dimension_type i = 0; i < output.size(); ++i) {
        if (coupled(row) ? coupled(i) : i == row)
          for (auto& coefficient : output[i]) coefficient *= factor;
      }
    }
    PPL_ASSERT(mpz_divisible_p(output[row][column].get_mpz_t(),
                                diagonal.get_mpz_t()));
    mpz_divexact(output[row][column].get_mpz_t(), output[row][column].get_mpz_t(),
                   diagonal.get_mpz_t());
  };
  dimension_type source_index = source.size(), destination_index = 0;
  if constexpr (std::is_same_v<Destination, Grid_Generator>) {
    for (dimension_type dim = 0; dim < dims; ++dim) {
      if (kinds[dim] != CON_VIRTUAL) {
        --source_index;
        for (dimension_type i = destination_index; i-- > 0; )
          divide_column(i, dim, input[source_index][dim]);
      }
      dimension_type next_source = source_index;
      if (kinds[dim] != EQUALITY) ++destination_index;
      for (dimension_type following = dim + 1; following < dims; ++following) {
        if (kinds[following] == CON_VIRTUAL) continue;
        --next_source;
        for (dimension_type i = 0; i < destination_index; ++i)
          mpz_submul(output[i][following].get_mpz_t(),
                       input[next_source][dim].get_mpz_t(),
                       output[i][dim].get_mpz_t());
      }
    }
  }
  else {
    for (dimension_type dim = dims; dim-- > 0; ) {
      if (kinds[dim] != GEN_VIRTUAL) {
        --source_index;
        for (dimension_type i = destination_index; i-- > 0; )
          divide_column(i, dim, input[source_index][dim]);
      }
      dimension_type next_source = source_index;
      if (kinds[dim] != LINE) ++destination_index;
      for (dimension_type preceding = dim; preceding-- > 0; ) {
        if (kinds[preceding] == GEN_VIRTUAL) continue;
        --next_source;
        for (dimension_type i = 0; i < destination_index; ++i)
          mpz_submul(output[i][preceding].get_mpz_t(),
                       input[next_source][dim].get_mpz_t(),
                       output[i][dim].get_mpz_t());
      }
    }
  }
  if constexpr (std::is_same_v<Destination, Congruence>) {
    // The last constant row carries the common modulus and must remain
    // nonzero. Only the other proper-congruence constants admit residues.
    const mpz_class& modulus = output.back()[0];
    PPL_ASSERT(modulus > 0);
    for (dimension_type i = 0; i + 1 < output.size(); ++i)
      if (coupled(i))
        mpz_mod(output[i][0].get_mpz_t(), output[i][0].get_mpz_t(),
                  modulus.get_mpz_t());
  }
  using Native = std::remove_cvref_t<decltype(Coefficient().raw_value())>;
  for (dimension_type i = 0; i < output.size(); ++i) {
    Linear_Expression result(destination[i].representation());
    result.set_space_dimension(destination[i].expr.space_dimension());
    for (dimension_type j = 0; j < output[i].size(); ++j) {
      if (output[i][j] != 0) {
        const Checked_Number<Native, Bounded_Integer_Coefficient_Policy>
          admitted(output[i][j]);
        Coefficient value;
        value.raw_value() = admitted.raw_value();
        result.set(j, value);
      }
    }
    using std::swap;
    swap(destination[i].expr, result);
  }
}
#endif

#if !defined(PPL_CHECKED_INTEGERS) && !defined(PPL_NATIVE_INTEGERS)
/* @satisfies PPL-SPEC-001241
   @satisfies PPL-SPEC-001250 */
void
Grid::multiply_grid(const Coefficient& multiplier, Grid_Generator& gen,
                    Swapping_Vector<Grid_Generator>& dest,
                    const dimension_type num_rows) {
  if (multiplier == 1) {
    return;
  }

  if (gen.is_line()) {
    // Multiply every element of the line.
    gen.expr *= multiplier;
  }
  else {
    PPL_ASSERT(gen.is_parameter_or_point());
    // Multiply every element of every parameter.

    for (dimension_type index = num_rows; index-- > 0; ) {
      Grid_Generator& generator = dest[index];
      if (generator.is_parameter_or_point()) {
        generator.expr *= multiplier;
      }
    }
  }
}

/* @satisfies PPL-SPEC-001241
   @satisfies PPL-SPEC-001250 */
void
Grid::multiply_grid(const Coefficient& multiplier, Congruence& cg,
                    Swapping_Vector<Congruence>& dest,
                    const dimension_type num_rows) {
  if (multiplier == 1) {
    return;
  }

  if (cg.is_proper_congruence()) {
    // Multiply every element of every congruence.
    for (dimension_type index = num_rows; index-- > 0; ) {
      Congruence& congruence = dest[index];
      if (congruence.is_proper_congruence()) {
        congruence.scale(multiplier);
      }
    }
  }
  else {
    PPL_ASSERT(cg.is_equality());
    // Multiply every element of the equality.
    cg.scale(multiplier);
  }
}

#endif

/*! Converts equivalent grid descriptions.
 * @satisfies PPL-SPEC-001241
 * @satisfies PPL-SPEC-001250
 */
void
Grid::conversion(const Grid_Generator_System& source, Congruence_System& dest,
                 Dimension_Kinds& dimension_kinds) {
  // Quite similar to the congruence to generator version below.
  // Changes here may be needed there too.

  PPL_ASSERT(upper_triangular(source, dimension_kinds));

  // Initialize matrix row number counters and compute the LCM of the
  // diagonal entries of the parameters in `source'.
  //
  // The top-down order of the generator system rows corresponds to
  // the left-right order of the dimensions, while the congruence
  // system rows have a bottom-up ordering.
  dimension_type dest_num_rows = 0;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  Conversion_Diagonal_LCM diagonal_lcm;
#else
  PPL_DIRTY_TEMP_COEFFICIENT(diagonal_lcm);
  diagonal_lcm = 1;
#endif
  const dimension_type dims = source.space_dimension() + 1;
  dimension_type source_index = source.num_rows();
  for (dimension_type dim = dims; dim-- > 0; ) {
    if (dimension_kinds[dim] == GEN_VIRTUAL) {
      // Virtual generators map to equalities.
      ++dest_num_rows;
    }
    else {
      --source_index;
      if (dimension_kinds[dim] == PARAMETER) {
        // Dimension `dim' has a parameter row at `source_index' in
        // `source', so include in `diagonal_lcm' the `dim'th element
        // of that row.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
        diagonal_lcm.extend(source[source_index].expr.get(dim));
#else
        lcm_assign(diagonal_lcm, diagonal_lcm, source[source_index].expr.get(dim));
#endif
        // Parameters map to proper congruences.
        ++dest_num_rows;
      }
      // Lines map to virtual congruences.
    }
  }
  PPL_ASSERT(source_index == 0);

  // `source' must be regular.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  PPL_ASSERT(diagonal_lcm.is_positive());
#else
  PPL_ASSERT(diagonal_lcm != 0);
#endif

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  const auto initialize_destination = [&]() {
#endif
    dest.clear();
    dest.set_space_dimension(dims - 1);

    // In `dest' initialize row types and elements, including setting
    // the diagonal elements to the inverse ratio of the `source'
    // diagonal elements.
    source_index = source.num_rows();
    for (dimension_type dim = dims; dim-- > 0; ) {
      if (dimension_kinds[dim] == LINE) {
        --source_index;
      }
      else {
        Linear_Expression le;
        le.set_space_dimension(dest.space_dimension());

        if (dimension_kinds[dim] == GEN_VIRTUAL) {
          le.set(dim, Coefficient_one());
          Congruence cg(le, Coefficient_zero(), Recycle_Input());
          dest.insert_verbatim(cg, Recycle_Input());
        }
        else {
          PPL_ASSERT(dimension_kinds[dim] == PARAMETER);
          --source_index;
          PPL_DIRTY_TEMP_COEFFICIENT(tmp);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
          diagonal_lcm.quotient(tmp, source[source_index].expr.get(dim));
#else
          exact_div_assign(tmp, diagonal_lcm,
                           source[source_index].expr.get(dim));
#endif
          le.set(dim, tmp);
          Congruence cg(le, Coefficient_one(), Recycle_Input());
          dest.insert_verbatim(cg, Recycle_Input());
        }
      }
    }

    PPL_ASSERT(source_index == 0);
    PPL_ASSERT(lower_triangular(dest, dimension_kinds));

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  };
  initialize_destination();
#endif

  // Convert.
  //
  // `source_index' and `dest_index' hold the positions of pivot rows
  // in `source' and `dest'.  The order of the rows in `dest' is the
  // reverse of the order in `source', so the rows are iterated from
  // last to first (index 0) in `source' and from first to last in
  // `dest'.
  source_index = source.num_rows();
  dimension_type dest_index = 0;
  PPL_DIRTY_TEMP_COEFFICIENT(multiplier);

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  try {
#endif
  for (dimension_type dim = dims; dim-- > 0; ) {
    if (dimension_kinds[dim] != GEN_VIRTUAL) {
      --source_index;
      const Coefficient& source_dim = source[source_index].expr.get(dim);

      // In the rows in `dest' above `dest_index' divide each element
      // at column `dim' by `source_dim'.
      for (dimension_type row = dest_index; row-- > 0; ) {
        Congruence& cg = dest.rows[row];

        // Multiply the representation of `dest' such that entry `dim'
        // of `g' is a multiple of `source_dim'.  This ensures that
        // the result of the division that follows is a whole number.
        gcd_assign(multiplier, cg.expression().get(dim), source_dim);
        exact_div_assign(multiplier, source_dim, multiplier);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
        divide_conversion_column(multiplier, cg, dest.rows, dest_num_rows,
                                   source_dim, dim);
#else
        multiply_grid(multiplier, cg, dest.rows, dest_num_rows);
        cg.expr.exact_div_assign(source_dim, dim, dim + 1);
#endif
      }
    }

    // Invert and transpose the source row at `source_index' into the
    // destination row at `dest_index'.
    //
    // Consider each dimension `dim_prec' that precedes `dim', as the
    // rows in `dest' that follow `dim_index' have zeroes at index
    // `dim'.
    dimension_type tmp_source_index = source_index;
    if (dimension_kinds[dim] != LINE) {
      ++dest_index;
    }
    for (dimension_type dim_prec = dim; dim_prec-- > 0; ) {
      if (dimension_kinds[dim_prec] != GEN_VIRTUAL) {
        --tmp_source_index;
        const Coefficient& source_dim = source[tmp_source_index].expr.get(dim);

        // In order to compute the transpose of the inverse of
        // `source', subtract source[tmp_source_index][dim] times the
        // column vector in `dest' at `dim' from the column vector in
        // `dest' at `dim_prec'.
        //
        // I.e., for each row `dest_index' in `dest' that is above the
        // row `dest_index', subtract dest[tmp_source_index][dim]
        // times the entry `dim' from the entry at `dim_prec'.
        PPL_DIRTY_TEMP_COEFFICIENT(tmp);
        for (dimension_type row = dest_index; row-- > 0; ) {
          PPL_ASSERT(row < dest_num_rows);
          Congruence& cg = dest.rows[row];
          tmp = cg.expr.get(dim_prec);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
          Implementation::Exact_Arithmetic value;
          value.add_product(source_dim, cg.expression().get(dim));
          value.subtract_from(tmp, Coefficient_one());
          assign_conversion_value(tmp, value);
#else
          sub_mul_assign(tmp, source_dim, cg.expression().get(dim));
#endif
          cg.expr.set(dim_prec, tmp);
        }
      }
    }
  }
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  }
  catch (const Conversion_Needs_Exact&) {
    initialize_destination();
    invert_conversion_rows(source.sys.rows, dest.rows, dimension_kinds);
  }
#endif

  // Set the modulus in every congruence.
  Coefficient_traits::const_reference modulus
    = dest.rows[dest_num_rows - 1].inhomogeneous_term();
  for (dimension_type row = dest_num_rows; row-- > 0; ) {
    Congruence& cg = dest.rows[row];
    if (cg.is_proper_congruence()) {
      cg.set_modulus(modulus);
    }
  }

  PPL_ASSERT(lower_triangular(dest, dimension_kinds));

  // Since we are reducing the system to "strong minimal form",
  // reduce the coefficients in the congruence system
  // using "diagonal" values.
  for (dimension_type dim = dims, i = 0; dim-- > 0; ) {
    if (dimension_kinds[dim] != CON_VIRTUAL) {
      // Factor the "diagonal" congruence out of the preceding rows.
      reduce_reduced<Congruence_System>
        (dest.rows, dim, i++, dimension_type{0}, dim, dimension_kinds, false);
    }
  }

#ifndef NDEBUG
  // Make sure that all the rows are now OK.
  for (dimension_type i = dest.num_rows(); i-- > 0; ) {
    PPL_ASSERT(dest[i].OK());
  }
#endif

  PPL_ASSERT(dest.OK());
}

/*! Converts equivalent grid descriptions.
 * @satisfies PPL-SPEC-001241
 * @satisfies PPL-SPEC-001250
 */
void
Grid::conversion(const Congruence_System& source, Grid_Generator_System& dest,
                 Dimension_Kinds& dimension_kinds) {
  // Quite similar to the generator to congruence version above.
  // Changes here may be needed there too.

  PPL_ASSERT(lower_triangular(source, dimension_kinds));

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  using Native = Conversion_Diagonal_LCM::Native;
  const auto cancel_source_factor = [&]() {
    using Unsigned = std::make_unsigned_t<Native>;
    Unsigned common = 0;
    const auto combine_row = [&]<typename Row>(const Row& coefficients) {
      for (const auto& coefficient : coefficients) {
        const Native value = coefficient.raw_value();
        const Unsigned magnitude = value < 0
          ? Unsigned(Unsigned(0) - Unsigned(value)) : Unsigned(value);
        common = std::gcd(common, magnitude);
        if (common == 1) {
          break;
        }
      }
    };
    // Include the stored integrality row, which public iterators hide.
    for (const Congruence& cg : source.rows) {
      if (cg.is_equality()) {
        continue;
      }
      common = std::gcd(common, Unsigned(cg.modulus().raw_value()));
      if (cg.representation() == DENSE) {
        combine_row(static_cast<const Linear_Expression_Impl<Dense_Row>&>
                      (*cg.expr.impl).row_data());
      }
      else {
        combine_row(static_cast<const Linear_Expression_Impl<Sparse_Row>&>
                      (*cg.expr.impl).row_data());
      }
      if (common == 1) {
        return false;
      }
    }
    if (common <= 1) {
      return false;
    }
    Coefficient factor;
    factor.raw_value() = static_cast<Native>(common);
    Congruence_System reduced(source);
    for (Congruence& cg : reduced.rows) {
      if (cg.is_proper_congruence()) {
        cg.expr.exact_div_assign(factor, 0, cg.space_dimension() + 1);
        exact_div_assign(cg.modulus_, cg.modulus_, factor);
      }
    }
    // The risky multiplication has not occurred. Rebuild from a reduced
    // source copy, preserving its triangular pattern and dimension kinds.
    conversion(reduced, dest, dimension_kinds);
    return true;
  };
#endif

  // Initialize matrix row number counters and compute the LCM of the
  // diagonal entries of the proper congruences in `source'.
  dimension_type source_num_rows = 0;
  dimension_type dest_num_rows = 0;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  Conversion_Diagonal_LCM diagonal_lcm;
#else
  PPL_DIRTY_TEMP_COEFFICIENT(diagonal_lcm);
  diagonal_lcm = 1;
#endif
  const dimension_type dims = source.space_dimension() + 1;
  for (dimension_type dim = dims; dim-- > 0; ) {
    if (dimension_kinds[dim] == CON_VIRTUAL) {
      // Virtual congruences map to lines.
      ++dest_num_rows;
    }
    else {
      if (dimension_kinds[dim] == PROPER_CONGRUENCE) {
        // Dimension `dim' has a proper congruence row at
        // `source_num_rows' in `source', so include in `diagonal_lcm'
        // the `dim'th element of that row.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
        diagonal_lcm.extend(source[source_num_rows].expr.get(dim));
#else
        lcm_assign(diagonal_lcm, diagonal_lcm, source[source_num_rows].expr.get(dim));
#endif
        // Proper congruences map to parameters.
        ++dest_num_rows;
      }
      // Equalities map to virtual generators.
      ++source_num_rows;
    }

  }
  // `source' must be regular.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  PPL_ASSERT(diagonal_lcm.is_positive());
#else
  PPL_ASSERT(diagonal_lcm != 0);
#endif

  dimension_type source_index = 0;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  const auto initialize_destination = [&]() {
#endif
    dest.clear();
    PPL_ASSERT(dims > 0);
    dest.set_space_dimension(dims - 1);

    // In `dest' initialize row types and elements, including setting
    // the diagonal elements to the inverse ratio of the `source'
    // diagonal elements.
    //
    // The top-down order of the congruence system rows corresponds to
    // the right-left order of the dimensions.
    source_index = source_num_rows;
    // The generator system has a bottom-up ordering.
    for (dimension_type dim = 0; dim < dims; ++dim) {
      if (dimension_kinds[dim] == EQUALITY) {
        --source_index;
      }
      else {
        Grid_Generator g(dest.representation());
        g.set_topology(dest.topology());
        g.expr.set_space_dimension(dims);

        if (dimension_kinds[dim] == CON_VIRTUAL) {
          g.set_is_line();
          g.expr.set(dimension_type{0}, Coefficient_zero());
          g.expr.set(dim, Coefficient_one());
        }
        else {
          PPL_ASSERT(dimension_kinds[dim] == PROPER_CONGRUENCE);
          g.set_is_parameter_or_point();
          --source_index;
          PPL_DIRTY_TEMP_COEFFICIENT(tmp);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
          diagonal_lcm.quotient(tmp, source[source_index].expr.get(dim));
#else
          exact_div_assign(tmp, diagonal_lcm,
                           source[source_index].expr.get(dim));
#endif
          g.expr.set(dimension_type{0}, Coefficient_zero());
          g.expr.set(dim, tmp);
        }
        // Don't assert g.OK() here, because it may fail.
        // All the rows in `dest' are checked at the end of this function.
        dest.insert_verbatim(g);
      }
    }

    PPL_ASSERT(dest.num_rows() == dest_num_rows);
    PPL_ASSERT(dest.first_pending_row() == dest_num_rows);
    PPL_ASSERT(upper_triangular(dest, dimension_kinds));

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  };
  initialize_destination();
#endif

  // Convert.
  //
  // `source_index' and `dest_index' hold the positions of pivot rows
  // in `source' and `dest'.  The order of the rows in `dest' is the
  // reverse of the order in `source', so the rows are iterated from
  // last to first (index 0) in `source' and from first to last in
  // `dest'.
  source_index = source_num_rows;
  dimension_type dest_index = 0;
  PPL_DIRTY_TEMP_COEFFICIENT(reduced_source_dim);

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  try {
#endif
  for (dimension_type dim = 0; dim < dims; ++dim) {
    if (dimension_kinds[dim] != CON_VIRTUAL) {
      --source_index;
      Coefficient_traits::const_reference source_dim
        = source[source_index].expr.get(dim);

      // In the rows in `dest' above `dest_index' divide each element
      // at column `dim' by `source_dim'.

      for (dimension_type i = dest_index; i-- > 0; ) {
        Grid_Generator& g = dest.sys.rows[i];

        // Multiply the representation of `dest' such that entry `dim'
        // of `g' is a multiple of `source_dim'.  This ensures that
        // the result of the division that follows is a whole number.
        gcd_assign(reduced_source_dim, g.expr.get(dim), source_dim);
        exact_div_assign(reduced_source_dim, source_dim, reduced_source_dim);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
        divide_conversion_column(reduced_source_dim, g, dest.sys.rows,
                                   dest_num_rows, source_dim, dim);
#else
        multiply_grid(reduced_source_dim, g, dest.sys.rows, dest_num_rows);
        g.expr.exact_div_assign(source_dim, dim, dim + 1);
#endif
        // Don't assert g.OK() here, because it may fail.
        // All the rows in `dest' are checked at the end of this function.
      }
    }

    // Invert and transpose the source row at `source_index' into the
    // destination row at `dest_index'.
    //
    // Consider each dimension `dim_fol' that follows `dim', as the
    // rows in `dest' that follow row `dest_index' are zero at index
    // `dim'.
    dimension_type tmp_source_index = source_index;
    if (dimension_kinds[dim] != EQUALITY) {
      ++dest_index;
    }
    for (dimension_type dim_fol = dim + 1; dim_fol < dims; ++dim_fol) {
      if (dimension_kinds[dim_fol] != CON_VIRTUAL) {
        --tmp_source_index;
        Coefficient_traits::const_reference source_dim
          = source[tmp_source_index].expr.get(dim);
        // In order to compute the transpose of the inverse of
        // `source', subtract source[tmp_source_index][dim] times the
        // column vector in `dest' at `dim' from the column vector in
        // `dest' at `dim_fol'.
        //
        // I.e., for each row `dest_index' in `dest' that is above the
        // row `dest_index', subtract dest[tmp_source_index][dim]
        // times the entry `dim' from the entry at `dim_fol'.

        PPL_DIRTY_TEMP_COEFFICIENT(tmp);
        for (dimension_type i = dest_index; i-- > 0; ) {
          PPL_ASSERT(i < dest_num_rows);
          Grid_Generator& row = dest.sys.rows[i];
          tmp = row.expr.get(dim_fol);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
          Implementation::Exact_Arithmetic value;
          value.add_product(source_dim, row.expr.get(dim));
          value.subtract_from(tmp, Coefficient_one());
          assign_conversion_value(tmp, value);
#else
          sub_mul_assign(tmp, source_dim,
                         row.expr.get(dim));
#endif
          row.expr.set(dim_fol, tmp);
          // Don't assert row.OK() here, because it may fail.
          // All the rows in `dest' are checked at the end of this function.
        }
      }
    }
  }

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  }
  catch (const Conversion_Needs_Exact&) {
    if (cancel_source_factor()) return;
    initialize_destination();
    invert_conversion_rows(source.rows, dest.sys.rows, dimension_kinds);
  }
#endif

  PPL_ASSERT(upper_triangular(dest, dimension_kinds));

  // Since we are reducing the system to "strong minimal form",
  // reduce the coordinates in the grid_generator system
  // using "diagonal" values.
  for (dimension_type dim = 0, i = 0; dim < dims; ++dim) {
    if (dimension_kinds[dim] != GEN_VIRTUAL) {
      // Factor the "diagonal" generator out of the preceding rows.
      reduce_reduced<Grid_Generator_System>
        (dest.sys.rows, dim, i++, dim, dims - 1, dimension_kinds);
    }
  }

  // Ensure that the parameter divisors are the same as the divisor of
  // the point.
  const Coefficient& system_divisor
    = dest.sys.rows[0].expr.inhomogeneous_term();

  for (dimension_type i = dest.sys.rows.size() - 1, dim = dims; dim-- > 1; ) {
    switch (dimension_kinds[dim]) {
    default:
      // All valid dimension kinds are handled by the case labels.
      break;
    case PARAMETER:
      dest.sys.rows[i].set_divisor(system_divisor);
      FALLTHROUGH;
      // Fall through.
    case LINE:
      --i;
      break;
    case GEN_VIRTUAL:
      break;
    }
  }

#ifndef NDEBUG
  // The previous code can modify the rows' fields, exploiting the friendness.
  // Check that all rows are OK now.
  for (dimension_type i = dest.sys.rows.size(); i-- > 0; ) {
    PPL_ASSERT(dest.sys.rows[i].OK());
  }
#endif

  PPL_ASSERT(dest.sys.OK());
}

} // namespace Parma_Polyhedra_Library

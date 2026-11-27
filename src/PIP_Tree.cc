/* PIP_Tree related class implementation: non-inline functions.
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
#include <ranges>
#include "PIP_Tree_defs.hh"
#include "PIP_Problem_defs.hh"
#include "PIP_Divisibility.hh"
#include "PIP_Compatibility.hh"
#include "Exact_Arithmetic.hh"
#include <utility>
#include <algorithm>
#include <climits>
#include <memory>
#include <optional>
#include <map>
#include <numeric>
#include <limits>
#include <type_traits>
#include <bit>
#include <array>
#include <span>
#include <cstdint>
#include <stdexcept>

namespace Parma_Polyhedra_Library {

namespace {

using PIP_Implementation::coefficient_is_divisible;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
int
compare_products(Coefficient_traits::const_reference a,
                  Coefficient_traits::const_reference b,
                  Coefficient_traits::const_reference c,
                  Coefficient_traits::const_reference d) {
  if constexpr (PPL_COEFFICIENT_BITS <= 32) {
    const int64_t left = int64_t(a.raw_value()) * b.raw_value();
    const int64_t right = int64_t(c.raw_value()) * d.raw_value();
    return (left > right) - (left < right);
  }
  Implementation::Exact_Arithmetic left, right;
  left.add_product(a, b);
  right.add_product(c, d);
  return left.compare(right);
}

int
compare_products(Coefficient_traits::const_reference a,
                  Coefficient_traits::const_reference b,
                  Coefficient_traits::const_reference c,
                  Coefficient_traits::const_reference d,
                  Coefficient_traits::const_reference e,
                  Coefficient_traits::const_reference f) {
  if constexpr (PPL_COEFFICIENT_BITS <= 16) {
    const int64_t left = int64_t(a.raw_value()) * b.raw_value() * c.raw_value();
    const int64_t right = int64_t(d.raw_value()) * e.raw_value() * f.raw_value();
    return (left > right) - (left < right);
  }
  Implementation::Exact_Arithmetic left, right;
  left.add_product(a, b);
  left.multiply(c);
  right.add_product(d, e);
  right.multiply(f);
  return left.compare(right);
}


// Only private working-range exhaustion requests replay. In particular,
// a client may abandon with std::overflow_error, which must not be caught.
struct Compatibility_Needs_Exact : std::overflow_error {
  Compatibility_Needs_Exact()
    : std::overflow_error("PIP context needs unbounded working coefficients") {}
};

[[noreturn]] void
compatibility_requires_exact() {
  throw Compatibility_Needs_Exact();
}

inline void
assign_compatibility_value(Coefficient& result, int64_t value) {
  using Native = std::remove_cvref_t<decltype(result.raw_value())>;
  if constexpr (PPL_COEFFICIENT_BITS < 64) {
    if (value < std::numeric_limits<Native>::min()
        || value > std::numeric_limits<Native>::max())
      compatibility_requires_exact();
  }
  result.raw_value() = static_cast<Native>(value);
}

void
assign_compatibility_value(Coefficient& result,
                            const Implementation::Exact_Arithmetic& value) {
  if (value.is_small()) {
    assign_compatibility_value(result, value.small_value());
    return;
  }
  PPL_DIRTY_TEMP(mpz_class, integer);
  value.export_to(integer);
  const auto bits = mpz_sizeinbase(integer.get_mpz_t(), 2);
  bool fits = bits < PPL_COEFFICIENT_BITS;
  if (!fits && bits == PPL_COEFFICIENT_BITS && integer < 0) {
    mpz_abs(integer.get_mpz_t(), integer.get_mpz_t());
    fits = mpz_popcount(integer.get_mpz_t()) == 1;
  }
  if (!fits) compatibility_requires_exact();
  value.assign_to(result);
}

//! Take an admitted coefficient's magnitude without negating its minimum.
inline uint64_t
pivot_coefficient_magnitude(Coefficient_traits::const_reference value) {
  const int64_t n = value.raw_value();
  return n < 0 ? uint64_t(0) - uint64_t(n) : uint64_t(n);
}

//! Prove all pivot products fit, refreshing a conservative bound as needed.
bool
tableau_pivot_fits(const Matrix<PIP_Tree_Node::Row>& simplex,
                   const Matrix<PIP_Tree_Node::Row>& parameters,
                   const PIP_Tree_Node::Row& simplex_pivot,
                   const PIP_Tree_Node::Row& parameter_pivot,
                   Coefficient_traits::const_reference denominator,
                   dimension_type column, uint64_t& magnitude_bound,
                   bool& bound_valid) {
  uint64_t pivot_maximum = 0;
  const auto inspect = [](const auto& row, uint64_t& bound) {
    for (const auto& coefficient : row)
      bound = std::max(bound, pivot_coefficient_magnitude(coefficient));
  };
  const uint64_t pivot = pivot_coefficient_magnitude(simplex_pivot.get(column));
  const uint64_t d = pivot_coefficient_magnitude(denominator);
  inspect(simplex_pivot, pivot_maximum);
  inspect(parameter_pivot, pivot_maximum);
  const auto fits = [&](uint64_t maximum, uint64_t column_maximum) {
    // The cumulative legacy scale divides positive P. Bound raw products
    // by V*P*Q and V*P*D, differences by R*P+V*Q, and denominator by D*P.
    if constexpr (PPL_COEFFICIENT_BITS <= 16) {
      constexpr uint64_t limit
        = (uint64_t(1) << (PPL_COEFFICIENT_BITS - 1)) - 1;
      // At most three 16-bit magnitudes fit uint64. Exact bounds avoid
      // rounding a safe bound of 96 up to an unrepresentable 128.
      return column_maximum * pivot * pivot_maximum <= limit
        && column_maximum * pivot * d <= limit
        && maximum * pivot + column_maximum * pivot_maximum <= limit
        && d * pivot <= limit;
    }
    else {
      const auto bits = [](uint64_t n) -> unsigned {
        return n == 0 ? 0 : std::bit_width(n - 1);
      };
      const unsigned p = bits(pivot), q = bits(pivot_maximum);
      const unsigned r = bits(maximum), v = bits(column_maximum);
      const unsigned denominator_bits = bits(d);
      constexpr unsigned limit = PPL_COEFFICIENT_BITS - 2;
      return v + p + q <= limit && v + p + denominator_bits <= limit
        && std::max(r + p, v + q) + 1 <= limit
        && denominator_bits + p <= limit;
    }
  };
  if (bound_valid) {
    // The selected source row has just been replaced by an identity row.
    magnitude_bound = std::max(magnitude_bound, d);
    if (fits(magnitude_bound, magnitude_bound)) return true;
  }
  uint64_t maximum = 0, active_maximum = 0, column_maximum = 0;
  for (dimension_type i = simplex.num_rows(); i-- > 0; ) {
    const uint64_t entry = pivot_coefficient_magnitude(simplex[i].get(column));
    uint64_t row_maximum = 0;
    inspect(simplex[i], row_maximum);
    inspect(parameters[i], row_maximum);
    maximum = std::max(maximum, row_maximum);
    column_maximum = std::max(column_maximum, entry);
    if (pivot != 1 || entry != 0)
      active_maximum = std::max(active_maximum, row_maximum);
  }
  magnitude_bound = maximum;
  bound_valid = true;
  // A unit pivot never rescales: rows with a zero pivot entry stay unchanged.
  return fits(active_maximum, column_maximum);
}

//! Own one exact working row without borrowing a tableau coefficient.
template <typename Value>
struct Exact_Tableau_Row {
  std::vector<Value> values;
  std::vector<dimension_type> columns;
};

//! Collect a complete fraction-free row, including an implicit pivot column.
template <bool Simplex, typename Value>
void
collect_tableau_row(Exact_Tableau_Row<Value>& result,
                    const PIP_Tree_Node::Row& source,
                    const PIP_Tree_Node::Row& pivot,
                    Coefficient_traits::const_reference row_pivot,
                    Coefficient_traits::const_reference pivot_value,
                    Coefficient_traits::const_reference denominator,
                    dimension_type column) {
  result.values.clear();
  result.columns.clear();
  auto left = source.begin(), left_end = source.end();
  auto right = pivot.begin(), right_end = pivot.end();
  if (row_pivot == 0) right = right_end;
  while (left != left_end || right != right_end) {
    const dimension_type index = right == right_end ? left.index()
      : left == left_end ? right.index() : std::min(left.index(), right.index());
    const Coefficient a(left != left_end && left.index() == index
                          ? *left : Coefficient_zero());
    const Coefficient b(right != right_end && right.index() == index
                          ? *right : Coefficient_zero());
    result.values.emplace_back();
    auto& value = result.values.back();
    if constexpr (std::is_same_v<Value, int64_t>) {
      // With at most 32-bit inputs and a positive pivot, each complete
      // two-product difference fits signed int64, including native minima.
      const int64_t v = row_pivot.raw_value();
      value = Simplex && index == column
        ? v * denominator.raw_value()
        : int64_t(a.raw_value()) * pivot_value.raw_value()
            - v * b.raw_value();
    }
    else {
      if (Simplex && index == column) {
        value.add_product(row_pivot, denominator);
      }
      else {
        value.add_product(row_pivot, b);
        value.subtract_from(a, pivot_value);
      }
    }
    result.columns.push_back(index);
    if (left != left_end && left.index() == index) ++left;
    if (right != right_end && right.index() == index) ++right;
    WEIGHT_ADD(134);
  }
}

//! Check final storage even when the configured coefficient policy is native.
template <typename Value>
void
admit_tableau_value(Coefficient& target, const Value& source) {
  if constexpr (std::is_same_v<Value, int64_t>) {
    using Native = std::remove_cvref_t<decltype(target.raw_value())>;
    if (source >= std::numeric_limits<Native>::min()
        && source <= std::numeric_limits<Native>::max()) {
      target.raw_value() = static_cast<Native>(source);
    }
    else {
      const Checked_Number<Native, Bounded_Integer_Coefficient_Policy>
        checked(source);
      target.raw_value() = checked.raw_value();
    }
  }
  else source.assign_to(target);
}

//! Admit a reduced working row into its independently owned tableau storage.
template <typename Value>
void
store_tableau_row(PIP_Tree_Node::Row& target,
                   const Exact_Tableau_Row<Value>& source) {
  auto position = target.begin(), end = target.end();
  for (dimension_type k = 0; k < source.values.size(); ++k) {
    const dimension_type column = source.columns[k];
    PPL_ASSERT(position == end || position.index() >= column);
    if (position != end && position.index() == column) {
      admit_tableau_value(*position, source.values[k]);
      ++position;
    }
    else if (source.values[k] != 0) {
      Coefficient value;
      admit_tableau_value(value, source.values[k]);
      position = target.insert(position, column, value);
      ++position;
      end = target.end();
    }
  }
}

/*! \brief Compute a complete exact pivot with one shared denominator.

  Require equally many rows in the two matrices, matching independent pivot
  widths, a positive pivot entry and positive denominator. The identity row
  has already replaced the selected row. Own all working values, reduce the
  positive common factor of both matrices and their denominator together,
  then admit stored coefficients. Allocation or arithmetic failure leaves
  owned, destructible scratch/tableau storage without a rollback guarantee.

  @satisfies PPL-SPEC-001489
*/
template <typename Value>
void
pivot_tableau_exact(Matrix<PIP_Tree_Node::Row>& simplex,
                     Matrix<PIP_Tree_Node::Row>& parameters,
                     Coefficient& denominator,
                     const PIP_Tree_Node::Row& simplex_pivot,
                     const PIP_Tree_Node::Row& parameter_pivot,
                     dimension_type column) {
  PPL_ASSERT(simplex.num_rows() == parameters.num_rows());
  PPL_ASSERT(denominator > 0 && simplex_pivot.get(column) > 0);
  using Rows = std::vector<Exact_Tableau_Row<Value>>;
  PPL_DIRTY_TEMP(Rows, s);
  PPL_DIRTY_TEMP(Rows, t);
  s.resize(simplex.num_rows());
  t.resize(simplex.num_rows());
  const Coefficient p(simplex_pivot.get(column));
  Value new_denominator;
  if constexpr (std::is_same_v<Value, int64_t>)
    new_denominator = int64_t(denominator.raw_value()) * p.raw_value();
  else new_denominator.add_product(denominator, p);
  for (dimension_type i = 0; i < simplex.num_rows(); ++i) {
    const Coefficient v(simplex[i].get(column));
    collect_tableau_row<true>(s[i], simplex[i], simplex_pivot,
                              v, p, denominator, column);
    collect_tableau_row<false>(t[i], parameters[i], parameter_pivot,
                               v, p, denominator, column);
  }
  const auto visit_values = [&](auto action) {
    for (auto* matrix : {&s, &t})
      for (auto& row : *matrix)
        for (auto& value : row.values) action(value);
  };
  if constexpr (std::is_same_v<Value, int64_t>) {
    uint64_t common = static_cast<uint64_t>(new_denominator);
    visit_values([&](int64_t n) {
      if (common != 1)
        common = std::gcd(common,
                          n < 0 ? uint64_t(0) - uint64_t(n) : uint64_t(n));
    });
    if (common != 1) {
      const int64_t factor = static_cast<int64_t>(common);
      new_denominator /= factor;
      visit_values([&](auto& value) { value /= factor; });
    }
  }
  else {
    bool small = new_denominator.is_small();
    visit_values([&](const auto& value) { small = small && value.is_small(); });
    if (small) {
      uint64_t common = static_cast<uint64_t>(new_denominator.small_value());
      visit_values([&](const auto& value) {
        if (common != 1) {
          const int64_t n = value.small_value();
          common = std::gcd(common, n < 0 ? uint64_t(0)-uint64_t(n) : uint64_t(n));
        }
      });
      if (common != 1) {
        const int64_t factor = static_cast<int64_t>(common);
        new_denominator.divide_exact_integer(factor);
        visit_values([&](auto& value) { value.divide_exact_integer(factor); });
      }
    }
    else {
      PPL_DIRTY_TEMP(mpz_class, common);
      PPL_DIRTY_TEMP(mpz_class, integer);
      new_denominator.export_to(common);
      visit_values([&](const auto& value) {
        if (common != 1) {
          value.export_to(integer);
          mpz_gcd(common.get_mpz_t(), common.get_mpz_t(), integer.get_mpz_t());
        }
      });
      if (common != 1) {
        new_denominator.divide_exact_unbounded(common);
        visit_values([&](auto& value) { value.divide_exact_unbounded(common); });
      }
    }
  }
  Coefficient admitted_denominator;
  admit_tableau_value(admitted_denominator, new_denominator);
  for (dimension_type i = 0; i < simplex.num_rows(); ++i) {
    store_tableau_row(simplex[i], s[i]);
    store_tableau_row(parameters[i], t[i]);
  }
  denominator = admitted_denominator;
}
#endif


// A local deleter keeps this owner specialization out of the exported ABI.
/*!
  \brief Releases a partially built solution subtree exactly once during
    cloning or construction failure.
  @satisfies PPL-SPEC-001499
*/
using Subtree_Owner = std::unique_ptr<PIP_Tree_Node,
  decltype([](PIP_Tree_Node* node) { delete node; })>;

/*!
  @satisfies PPL-SPEC-001489 */
//! Assigns to \p x the positive remainder of the division of \p y by \p z.
inline void
pos_rem_assign(Coefficient& x,
               Coefficient_traits::const_reference y,
               Coefficient_traits::const_reference z) {
  rem_assign(x, y, z);
  if (x < 0) {
    x += z;
  }
}

/*!
  \brief Performs exact parametric tableau row updates, compatibility pivots
    and integral cuts without substituting rational feasibility for integer
    feasibility.
  @satisfies PPL-SPEC-001489
*/
class Add_Mul_Assign_Row_Helper1 {
public:
  /*!
    @satisfies PPL-SPEC-001489 */
  Add_Mul_Assign_Row_Helper1(Coefficient_traits::const_reference coeff)
    : c(coeff) {
  }

  /*! \brief Adds the saved multiplier times y to the current target coefficient.

    Require representable arithmetic and the row callback's alias conditions.
    @satisfies PPL-SPEC-001489
  */
  void
  operator()(Coefficient& x, Coefficient_traits::const_reference y) const {
    add_mul_assign(x, c, y);
  }

private:
  Coefficient c;
}; // class Add_Mul_Assign_Row_Helper1

/*! \brief
  Adds c times y to x through the selected row combiner.

  Snapshot c in the helper before any row mutation, so later coefficient
  changes cannot change the multiplier. Require the combiner's size/alias
  prerequisites and representability of each product and sum. Only
  coefficients supported by y need work.

  @satisfies PPL-SPEC-001489
*/
inline void
add_mul_assign_row(PIP_Tree_Node::Row& x,
                   Coefficient_traits::const_reference c,
                   const PIP_Tree_Node::Row& y) {
  WEIGHT_BEGIN();
  const Add_Mul_Assign_Row_Helper1 g(c);
  x.combine_needs_second(y, g, g);
  WEIGHT_ADD_MUL(108, x.size());
}

/*!
  \brief Performs exact parametric tableau row updates, compatibility pivots
    and integral cuts without substituting rational feasibility for integer
    feasibility.
  @satisfies PPL-SPEC-001489
*/
struct Sub_Assign_Helper1 {
  /*! \brief Subtracts the donor coefficient from the target coefficient.

    Require representable subtraction and the row callback's alias conditions.
    @satisfies PPL-SPEC-001489
  */
  void
  operator()(Coefficient& x, Coefficient_traits::const_reference y) const {
    x -= y;
  }
}; // struct Sub_Assign_Helper1

/*! \brief
  Subtracts y from x through the selected row combiner.

  Require the combiner's size/alias prerequisites and representable
  coefficient subtractions. Apply the same callback to shared entries and
  entries present only in the donor.

  @satisfies PPL-SPEC-001489
*/
inline void
sub_assign(PIP_Tree_Node::Row& x, const PIP_Tree_Node::Row& y) {
  WEIGHT_BEGIN();
  const Sub_Assign_Helper1 g;
  x.combine_needs_second(y, g, g);
  WEIGHT_ADD_MUL(10, x.size());
}

/*! \brief
  Appends nonstrict parameter guards to the matrix-form context.

  Require x to have one constant column plus one column per selected
  parameter, in increasing parameter-index order. Guards must depend only on
  those parameters and be nonstrict inequalities. Preserve existing rows and
  translate public variable identifiers to parameter ranks, retaining zero
  gaps. This conjoins guards; it is not a union of feasible contexts.

  @satisfies PPL-SPEC-001489
*/
void
merge_assign(Matrix<PIP_Tree_Node::Row>& x, const Constraint_System& y,
             const Variables_Set& parameters) {
  const dimension_type params_size = parameters.size();
  PPL_ASSERT(params_size == x.num_columns() - 1);
  const dimension_type new_rows = Implementation::num_constraints(y);
  if (new_rows == 0) {
    return;
  }
  const dimension_type old_num_rows = x.num_rows();
  x.add_zero_rows(new_rows);

  // Compute once for all.
  const dimension_type cs_space_dim = y.space_dimension();
  const Variables_Set::const_iterator param_begin = parameters.begin();
  const Variables_Set::const_iterator param_end = parameters.end();

  dimension_type i = old_num_rows;
  for (auto y_i = y.begin(),
         y_end = y.end(); y_i != y_end; ++y_i, ++i) {
    WEIGHT_BEGIN();
    PPL_ASSERT(y_i->is_nonstrict_inequality());
    PIP_Tree_Node::Row& x_i = x[i];
    Coefficient_traits::const_reference inhomogeneous_term
      = y_i->inhomogeneous_term();
    Variables_Set::const_iterator pj = param_begin;
    PIP_Tree_Node::Row::iterator itr = x_i.end();
    if (inhomogeneous_term != 0) {
      itr = x_i.insert(dimension_type{0}, inhomogeneous_term);
    }
    // Stop before the zero suffix while retaining parameter ranks.
    const dimension_type last_nonzero = (y_i->representation() == SPARSE)
      ? y_i->expression().last_nonzero() : cs_space_dim;
    // itr may still be end() but it can still be used as a hint.
    for (dimension_type j = 1; pj != param_end; ++pj, ++j) {
      const Variable vj(*pj);
      if (vj.id() >= last_nonzero) {
        break;
      }
      Coefficient_traits::const_reference c = y_i->coefficient(vj);
      if (c != 0) {
        itr = x_i.insert(itr, j, c);
      }
    }
    WEIGHT_ADD_MUL(102, params_size);
  }
}

#if PPL_USE_SPARSE_MATRIX

/*! \brief
  Copies the donor row and negates each stored coefficient.

  Preserve row extent and sparse support after admitted coefficient
  negation. The copy captures source storage before iteration; every
  evaluated negation must be representable.

  @satisfies PPL-SPEC-001489
*/

inline void
neg_assign_row(PIP_Tree_Node::Row& x, const PIP_Tree_Node::Row& y) {
  WEIGHT_BEGIN();
  x = y;
  for (auto& coefficient : x) {
    neg_assign(coefficient);
    WEIGHT_ADD(1);
  }
}

#else // !PPL_USE_SPARSE_MATRIX

/*!
  @satisfies PPL-SPEC-001489 */
inline void
neg_assign_row(PIP_Tree_Node::Row& x, const PIP_Tree_Node::Row& y) {
  WEIGHT_BEGIN();
  const dimension_type x_size = x.size();
  for (dimension_type i = x_size; i-- > 0; )
    neg_assign(x[i], y[i]);
  WEIGHT_ADD_MUL(14, x_size);
}

#endif // !PPL_USE_SPARSE_MATRIX

/*! \brief
  Negates a scaled integer-tableau guard and selects the next strict cutoff.

  Require a positive denominator independent of mutated x. Negate every
  homogeneous coefficient and replace the constant by the greatest multiple
  of denom strictly below the negative source constant. This gives the
  logical complement on assignments where the source row divided by denom is
  integral; it is not an exact complement for arbitrary fractional affine
  values. Source and destination rows may coincide under the row-negation
  protocol.

  @satisfies PPL-SPEC-001489
*/
inline void
complement_assign(PIP_Tree_Node::Row& x,
                  const PIP_Tree_Node::Row& y,
                  Coefficient_traits::const_reference denom) {
  PPL_ASSERT(denom > 0);
  neg_assign_row(x, y);
  PIP_Tree_Node::Row::iterator itr = x.insert(0);
  Coefficient& x_0 = *itr;
  if (denom == 1) {
    --x_0;
  }
  else {
    PPL_DIRTY_TEMP_COEFFICIENT(mod);
    pos_rem_assign(mod, x_0, denom);
    x_0 -= (mod == 0) ? denom : mod;
  }
  if (x_0 == 0) {
    (void) x.reset(itr);
  }
}

/*!
  @satisfies PPL-SPEC-001489 */
// Add to `context' the columns for new artificial parameters.
inline void
add_artificial_parameters(Matrix<PIP_Tree_Node::Row>& context,
                          const dimension_type num_art_params) {
  if (num_art_params > 0) {
    context.add_zero_columns(num_art_params);
  }
}

/*!
  @satisfies PPL-SPEC-001489 */
// Add to `params' the indices of new artificial parameters.
inline void
add_artificial_parameters(Variables_Set& params,
                          const dimension_type space_dim,
                          const dimension_type num_art_params) {
  for (dimension_type i = 0; i < num_art_params; ++i) {
    (void) params.insert(space_dim + i);
  }
}

/*!
  @satisfies PPL-SPEC-001489 */
// Update `context', `params' and `space_dim' to account for
// the addition of the new artificial parameters.
inline void
add_artificial_parameters(Matrix<PIP_Tree_Node::Row>& context,
                          Variables_Set& params,
                          dimension_type& space_dim,
                          const dimension_type num_art_params) {
  add_artificial_parameters(context, num_art_params);
  add_artificial_parameters(params, space_dim, num_art_params);
  space_dim += num_art_params;
}

/*! \brief
  Compares two scaled reconstructed revised-tableau columns
  lexicographically.

  Require compatible mapping/basis sequences covering the admitted tableau,
  lexicographically positive compared columns and positive selected pivot
  entries. Compare (-cst_a)*column(ja)/pivot_a[ja] with the corresponding b
  column by exact cross-products, without changing inputs. The final
  reconstructed component may be omitted only under the unit-entry/pivot
  invariants of PPL-SPEC-001646, which prove it cannot be the first
  difference.

  @satisfies PPL-SPEC-001646
*/
bool
column_lower(const Matrix<PIP_Tree_Node::Row>& tableau,
             const std::vector<dimension_type>& mapping,
             const std::vector<bool>& basis,
             const PIP_Tree_Node::Row& pivot_a, const dimension_type ja,
             const PIP_Tree_Node::Row& pivot_b, const dimension_type jb,
             Coefficient_traits::const_reference cst_a = -1,
             Coefficient_traits::const_reference cst_b = -1) {
  Coefficient_traits::const_reference sij_a = pivot_a.get(ja);
  Coefficient_traits::const_reference sij_b = pivot_b.get(jb);
  PPL_ASSERT(sij_a > 0);
  PPL_ASSERT(sij_b > 0);

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  const int lhs_coeff_sign = sgn(cst_a) * sgn(sij_b);
  const int rhs_coeff_sign = sgn(cst_b) * sgn(sij_a);
#else
  PPL_DIRTY_TEMP_COEFFICIENT(lhs_coeff);
  PPL_DIRTY_TEMP_COEFFICIENT(rhs_coeff);
  lhs_coeff = cst_a * sij_b;
  rhs_coeff = cst_b * sij_a;

  const int lhs_coeff_sign = sgn(lhs_coeff);
  const int rhs_coeff_sign = sgn(rhs_coeff);
#endif

  if (ja == jb) {
    // Same column: just compare the ratios.
    // This works since all columns are lexico-positive.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
    return compare_products(cst_a, sij_b, cst_b, sij_a) > 0;
#else
    return lhs_coeff > rhs_coeff;
#endif
  }

#if !defined(PPL_CHECKED_INTEGERS) && !defined(PPL_NATIVE_INTEGERS)
  PPL_DIRTY_TEMP_COEFFICIENT(lhs);
  PPL_DIRTY_TEMP_COEFFICIENT(rhs);
#endif
  const dimension_type num_vars = mapping.size();
  dimension_type k = 0;
  // While loop guard is: (k < num_rows && lhs == rhs).
  // Return value is false, if k >= num_rows; it is equivalent to
  // lhs < rhs, otherwise.
  // Try to optimize the computation of lhs and rhs.
  WEIGHT_BEGIN();
  while (true) {
    const dimension_type mk = mapping[k];
    const bool in_base = basis[k];
    // The mapped basic unit entries and positive pivot rows ensure that
    // unequal scaled columns differ before the final reconstructed component.
    // PPL-SPEC-001646 states the admitted invariants for this omission.
    if (++k >= num_vars) {
      return false;
    }
    if (in_base) {
      // Reconstitute the identity submatrix part of tableau.
      if (mk == ja) {
        // Optimizing for: lhs == lhs_coeff && rhs == 0;
        if (lhs_coeff_sign == 0) {
          continue;
        }
        else {
          return lhs_coeff_sign > 0;
        }
      }
      if (mk == jb) {
        // Optimizing for: lhs == 0 && rhs == rhs_coeff;
        if (rhs_coeff_sign == 0) {
          continue;
        }
        else {
          return 0 > rhs_coeff_sign;
        }
      }
      // Optimizing for: lhs == 0 && rhs == 0;
      continue;
    }
    else {
      // Not in base.
      const PIP_Tree_Node::Row& t_mk = tableau[mk];
      Coefficient_traits::const_reference t_mk_ja = t_mk.get(ja);
      Coefficient_traits::const_reference t_mk_jb = t_mk.get(jb);
      if (t_mk_ja == 0) {
        if (t_mk_jb == 0) {
          continue;
        }
        else {
          const int rhs_sign = rhs_coeff_sign * sgn(t_mk_jb);
          if (0 == rhs_sign) {
            continue;
          }
          else {
            return 0 > rhs_sign;
          }
        }
      }
      else {
        if (t_mk_jb == 0) {
          const int lhs_sign = lhs_coeff_sign * sgn(t_mk_ja);
          if (lhs_sign == 0) {
            continue;
          }
          else {
            return lhs_sign > 0;
          }
        }
        else {
          WEIGHT_ADD(2);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
          const int comparison = compare_products(cst_a, sij_b, t_mk_ja,
                                                   cst_b, sij_a, t_mk_jb);
          if (comparison != 0) {
            return comparison > 0;
          }
#else
          lhs = lhs_coeff * t_mk_ja;
          rhs = rhs_coeff * t_mk_jb;
          if (lhs == rhs) {
            continue;
          }
          else {
            return lhs > rhs;
          }
#endif
        }
      }
    }
  }
  // This point should be unreachable.
  PPL_UNREACHABLE;
}

/*! \brief
  Retains exactly the lexicographically minimal normalized column
  candidates.

  Require a sorted nonempty set of admitted columns with positive pivot-row
  entries and valid revised-tableau mappings. Reconstruct implicit unit
  entries in original variable order; use exact cross-products to discard
  larger normalized columns while retaining ties. Replace candidates,
  preserving its sorted order.

  @satisfies PPL-SPEC-001491
*/
void
find_lexico_minimal_column_in_set(std::vector<dimension_type>& candidates,
                                  const Matrix<PIP_Tree_Node::Row>& tableau,
                                  const std::vector<dimension_type>& mapping,
                                  const std::vector<bool>& basis,
                                  const PIP_Tree_Node::Row& pivot_row) {
  WEIGHT_BEGIN();
  const dimension_type num_vars = mapping.size();

  PPL_ASSERT(!candidates.empty());
  // This is used as a set, it is always sorted.
  std::vector<dimension_type> new_candidates;
  for (dimension_type var_index = 0; var_index < num_vars; ++var_index) {
    new_candidates.clear();
    std::vector<dimension_type>::const_iterator i = candidates.begin();
    const std::vector<dimension_type>::const_iterator i_end = candidates.end();
    PPL_ASSERT(!candidates.empty());
    new_candidates.push_back(*i);
    dimension_type min_column = *i;
    ++i;
    if (i == i_end) {
      // Only one candidate left, so it is the minimum.
      break;
    }
    PIP_Tree_Node::Row::const_iterator pivot_itr;
    pivot_itr = pivot_row.find(min_column);
    PPL_ASSERT(pivot_itr != pivot_row.end());
    Coefficient sij_b = *pivot_itr;
    ++pivot_itr;
    const dimension_type row_index = mapping[var_index];
    const bool in_base = basis[var_index];
    if (in_base) {
      for ( ; i != i_end; ++i) {
        pivot_itr = pivot_row.find(pivot_itr, *i);
        PPL_ASSERT(pivot_itr != pivot_row.end());
        Coefficient_traits::const_reference sij_a = *pivot_itr;
        ++pivot_itr;
        PPL_ASSERT(sij_a > 0);
        PPL_ASSERT(sij_b > 0);

        // Reconstitute the identity submatrix part of tableau.
        if (row_index != *i) {
          if (row_index == min_column) {
            // Optimizing for: lhs == 0 && rhs == rhs_coeff;
            new_candidates.clear();
            min_column = *i;
            sij_b = sij_a;
            new_candidates.push_back(min_column);
          }
          else {
            // Optimizing for: lhs == 0 && rhs == 0;
            new_candidates.push_back(*i);
          }
        }
      }
      WEIGHT_ADD_MUL(44, candidates.size());
    }
    else {
      // Not in base.
      const PIP_Tree_Node::Row& row = tableau[row_index];
      PIP_Tree_Node::Row::const_iterator row_itr = row.lower_bound(min_column);
      const PIP_Tree_Node::Row::const_iterator row_end = row.end();
      PPL_DIRTY_TEMP_COEFFICIENT(row_jb);
      if ((row_itr == row_end) || (row_itr.index() > min_column)) {
        row_jb = 0;
      }
      else {
        PPL_ASSERT(row_itr.index() == min_column);
        row_jb = *row_itr;
        ++row_itr;
      }
      for ( ; i != i_end; ++i) {
        pivot_itr = pivot_row.find(pivot_itr, *i);
        PPL_ASSERT(pivot_itr != pivot_row.end());
        Coefficient_traits::const_reference sij_a = *pivot_itr;
        PPL_ASSERT(sij_a > 0);
        PPL_ASSERT(sij_b > 0);

#if !defined(PPL_CHECKED_INTEGERS) && !defined(PPL_NATIVE_INTEGERS)
        PPL_DIRTY_TEMP_COEFFICIENT(lhs);
        PPL_DIRTY_TEMP_COEFFICIENT(rhs);
#endif
        if ((row_itr != row_end) && (row_itr.index() < *i)) {
          row_itr = row.lower_bound(row_itr, *i);
        }
        PPL_DIRTY_TEMP_COEFFICIENT(row_ja);
        if ((row_itr == row_end) || (row_itr.index() > *i)) {
          row_ja = 0;
        }
        else {
          PPL_ASSERT(row_itr.index() == *i);
          row_ja = *row_itr;
          ++row_itr;
        }

        // lhs is actually the left-hand side with toggled sign.
        // rhs is actually the right-hand side with toggled sign.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
        const int comparison = compare_products(sij_b, row_ja, sij_a, row_jb);
#else
        lhs = sij_b * row_ja;
        rhs = sij_a * row_jb;
        const int comparison = lhs == rhs ? 0 : lhs < rhs ? -1 : 1;
#endif
        if (comparison == 0) {
          new_candidates.push_back(*i);
        }
        else {
          if (comparison < 0) {
            new_candidates.clear();
            min_column = *i;
            row_jb = row_ja;
            sij_b = sij_a;
            new_candidates.push_back(min_column);
          }
        }
      }
      WEIGHT_ADD_MUL(68, candidates.size());
    }
    using std::swap;
    swap(candidates, new_candidates);
  }
}

/*! \brief
  Finds the least-index lexicographically minimal positive pivot candidate.

  Search stored pivot entries from start_j, retaining only positive values
  and comparing normalized reconstructed columns. Require start_j <=
  pivot_row.size() and valid revised-tableau mappings. On true assign j_out.
  False does not promise an unchanged or usable j_out: an exhausted initial
  range leaves it unchanged, while an empty candidate set assigns the
  column-count sentinel.

  @satisfies PPL-SPEC-001491
*/
bool
find_lexico_minimal_column(const Matrix<PIP_Tree_Node::Row>& tableau,
                           const std::vector<dimension_type>& mapping,
                           const std::vector<bool>& basis,
                           const PIP_Tree_Node::Row& pivot_row,
                           const dimension_type start_j,
                           dimension_type& j_out) {
  WEIGHT_BEGIN();
  const dimension_type num_columns = tableau.num_columns();

  PPL_ASSERT(start_j <= pivot_row.size());
  if (start_j == pivot_row.size()) {
    // There are no candidates, so there is no minimum.
    return false;
  }

  // This is used as a set, it is always sorted.
  std::vector<dimension_type> candidates;
  for (auto i = pivot_row.lower_bound(start_j),
         i_end = pivot_row.end(); i != i_end; ++i) {
    if (*i > 0) {
      candidates.push_back(i.index());
    }
  }
  WEIGHT_ADD_MUL(201, candidates.size());

  if (candidates.empty()) {
    j_out = num_columns;
    return false;
  }

  find_lexico_minimal_column_in_set(candidates, tableau,
                                    mapping, basis, pivot_row);
  PPL_ASSERT(!candidates.empty());
  j_out = *(candidates.begin());

  return true;
}

/*! \brief
  Accumulates the nonnegative gcd of its entry value and a coefficient
  range.

  Require a nonzero entry gcd and a valid half-open range, with every
  evaluated negation and gcd representable. Skip zero donor coefficients and
  stop once the common gcd reaches one.

  @satisfies PPL-SPEC-001489
*/
template <typename Iter>
void
gcd_assign_iter(Coefficient& gcd, Iter first, Iter last) {
  PPL_ASSERT(gcd != 0);
  if (gcd < 0) {
    neg_assign(gcd);
  }
  if (gcd == 1) {
    return;
  }
  WEIGHT_BEGIN();
  for ( ; first != last; ++first) {
    Coefficient_traits::const_reference coeff = *first;
    if (coeff != 0) {
      WEIGHT_ADD(24);
      gcd_assign(gcd, coeff, gcd);
      if (gcd == 1) {
        return;
      }
    }
  }
}

/*! \brief
  Tightens an integer inequality's constant modulo its homogeneous gcd.

  When the constant is nonzero, require at least one nonzero homogeneous
  coefficient. Replace the constant by the greatest multiple of the
  homogeneous gcd not above it, then normalize the complete row. Integer
  parameter valuations make this tightening equivalent; the argument is not
  an arbitrary real-coordinate inequality.

  @satisfies PPL-SPEC-001489
*/
void
integral_simplification(PIP_Tree_Node::Row& row) {
  if (row[0] != 0) {
    PIP_Tree_Node::Row::const_iterator j_begin = row.begin();
    const PIP_Tree_Node::Row::const_iterator j_end = row.end();
    PPL_ASSERT(j_begin != j_end && j_begin.index() == 0 && *j_begin != 0);
    /* Find next column with a non-zero value (there should be one). */
    ++j_begin;
    PPL_ASSERT(j_begin != j_end);
    for ( ; *j_begin == 0; ++j_begin) {
      PPL_ASSERT(j_begin != j_end);
    }
    /* Use it to initialize gcd. */
    PPL_DIRTY_TEMP_COEFFICIENT(gcd);
    gcd = *j_begin;
    ++j_begin;
    gcd_assign_iter(gcd, j_begin, j_end);
    if (gcd != 1) {
      PPL_DIRTY_TEMP_COEFFICIENT(mod);
      pos_rem_assign(mod, row[0], gcd);
      row[0] -= mod;
    }
  }
  /* Final normalization. */
  row.normalize();
}

/*! \brief
  Divides a numerator row and its positive denominator by their common gcd.

  Require an independent positive denominator and the row arithmetic
  prerequisites. A denominator of one is already reduced. Otherwise compute
  the gcd across every stored numerator entry and divide both numerator and
  denominator exactly, preserving their rational ratio.

  @satisfies PPL-SPEC-001489
*/
[[maybe_unused]] void
row_normalize(PIP_Tree_Node::Row& x, Coefficient& denom) {
  if (denom == 1) {
    return;
  }
  PPL_DIRTY_TEMP_COEFFICIENT(gcd);
  gcd = denom;
  gcd_assign_iter(gcd, x.begin(), x.end());

  // Divide the coefficients by the GCD.
  WEIGHT_BEGIN();
  for (auto& coefficient : x) {
    Coefficient& x_i = coefficient;
    exact_div_assign(x_i, x_i, gcd);
    WEIGHT_ADD(22);
  }
  // Divide the denominator by the GCD.
  exact_div_assign(denom, denom, gcd);
}

// This is here because it is used as a template argument in
// compatibility_check_find_pivot, so it must be a global declaration.
/*!
  \brief Stores the candidate state used by the configured parametric
    pivot-selection strategy.
  @satisfies PPL-SPEC-001491
*/
struct compatibility_check_find_pivot_in_set_data {
  dimension_type row_index;
  // We cache cost and value to avoid calling get() multiple times.
  Coefficient cost;
  Coefficient value;
};

/*! \brief
  Filters compatibility pivots to the minimum scaled reconstructed column.

  Require a nonempty sorted candidate collection, positive pivot values and
  valid revised-tableau mappings. Inspect original variable order,
  reconstruct implicit unit entries and compare exact scaled components.
  Preserve ties and candidate order; mutate only the candidate collection.

  @satisfies PPL-SPEC-001491
*/
void
compatibility_check_find_pivot_in_set(
    std::vector<std::pair<dimension_type,
                          compatibility_check_find_pivot_in_set_data> >&
        candidates,
    const Matrix<PIP_Tree_Node::Row>& s,
    const std::vector<dimension_type>& mapping,
    const std::vector<bool>& basis) {

  typedef compatibility_check_find_pivot_in_set_data data_struct;
  typedef std::vector<std::pair<dimension_type, data_struct> > candidates_t;
  // This is used as a set, it is always sorted.
  candidates_t new_candidates;
  const dimension_type num_vars = mapping.size();
  for (dimension_type var_index = 0; var_index < num_vars; ++var_index) {
    // A sole remaining candidate cannot be displaced by further refinement.
    if (candidates.size() == 1) {
      break;
    }
    const dimension_type row_index = mapping[var_index];
    const bool in_base = basis[var_index];
    candidates_t::const_iterator i = candidates.begin();
    const candidates_t::const_iterator i_end = candidates.end();
    PPL_ASSERT(i != i_end);
    dimension_type pj = i->first;
    Coefficient cost = i->second.cost;
    Coefficient value = i->second.value;
    new_candidates.clear();
    new_candidates.push_back(*i);
    if (in_base) {
      for (++i; i != i_end; ++i) {
        bool found_better_pivot = false;

        const dimension_type challenger_j = i->first;
        Coefficient_traits::const_reference challenger_cost = i->second.cost;
        PPL_ASSERT(value > 0);
        PPL_ASSERT(i->second.value > 0);
        PPL_ASSERT(pj < challenger_j);

        const int lhs_coeff_sgn = sgn(cost);
        const int rhs_coeff_sgn = sgn(challenger_cost);

        PPL_ASSERT(pj != challenger_j);

        // Reconstitute the identity submatrix part of tableau.
        if (row_index == pj) {
          // Optimizing for: lhs == lhs_coeff && rhs == 0;
          if (lhs_coeff_sgn == 0) {
            new_candidates.push_back(*i);
          }
          else {
            found_better_pivot = (lhs_coeff_sgn > 0);
          }
        }
        else {
          if (row_index == challenger_j) {
            // Optimizing for: lhs == 0 && rhs == rhs_coeff;
            if (rhs_coeff_sgn == 0) {
              new_candidates.push_back(*i);
            }
            else {
              found_better_pivot = (0 > rhs_coeff_sgn);
            }
          }
          else {
            // Optimizing for: lhs == 0 && rhs == 0;
            new_candidates.push_back(*i);
          }
        }
        if (found_better_pivot) {
          pj = challenger_j;
          cost = challenger_cost;
          value = i->second.value;
          new_candidates.clear();
          new_candidates.push_back(*i);
        }
      }
    }
    else {
      // Not in base.
      const PIP_Tree_Node::Row& row = s[row_index];
      PIP_Tree_Node::Row::const_iterator row_itr = row.lower_bound(pj);
      PIP_Tree_Node::Row::const_iterator new_row_itr;
      const PIP_Tree_Node::Row::const_iterator row_end = row.end();
      PPL_DIRTY_TEMP_COEFFICIENT(row_value);
      if ((row_itr != row_end) && (row_itr.index() == pj)) {
        row_value = *row_itr;
        ++row_itr;
      }
      else {
        row_value = 0;
      }
      PPL_DIRTY_TEMP_COEFFICIENT(row_challenger_value);
      for (++i; i != i_end; ++i) {
        const dimension_type challenger_j = i->first;
        Coefficient_traits::const_reference challenger_cost = i->second.cost;
        Coefficient_traits::const_reference challenger_value
          = i->second.value;
        PPL_ASSERT(value > 0);
        PPL_ASSERT(challenger_value > 0);
        PPL_ASSERT(pj < challenger_j);

        new_row_itr = row.find(row_itr, challenger_j);
        if (new_row_itr != row.end()) {
          row_challenger_value = *new_row_itr;
          // Use new_row_itr as a hint in next iterations
          row_itr = new_row_itr;
        }
        else {
          row_challenger_value = 0;
          // Using end() as a hint is not useful, keep the current hint.
        }
        PPL_ASSERT(row_challenger_value == row.get(challenger_j));

        // Before computing and comparing the actual values, the signs are
        // compared. This speeds up the code, because the values' computation
        // is a bit expensive.

        const int lhs_sign = sgn(cost) * sgn(row_value);
        const int rhs_sign = sgn(challenger_cost) * sgn(row_challenger_value);

        if (lhs_sign != rhs_sign) {
          if (lhs_sign > rhs_sign) {
#ifndef NDEBUG
            pj = challenger_j;
#endif
            cost = challenger_cost;
            value = challenger_value;
            row_value = row_challenger_value;
            new_candidates.clear();
            new_candidates.push_back(*i);
          }
        }
        else {

          // Sign comparison is not enough this time.
          // Do the full computation.

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
          const int comparison
            = compare_products(cost, challenger_value, row_value,
                                 challenger_cost, value, row_challenger_value);
#else
          PPL_DIRTY_TEMP_COEFFICIENT(lhs);
          lhs = cost;
          lhs *= challenger_value;
          PPL_DIRTY_TEMP_COEFFICIENT(rhs);
          rhs = challenger_cost;
          rhs *= value;

          lhs *= row_value;
          rhs *= row_challenger_value;

          const int comparison = lhs == rhs ? 0 : lhs < rhs ? -1 : 1;
#endif
          if (comparison == 0) {
            new_candidates.push_back(*i);
          }
          else {
            if (comparison > 0) {
#ifndef NDEBUG
              pj = challenger_j;
#endif
              cost = challenger_cost;
              value = challenger_value;
              row_value = row_challenger_value;
              new_candidates.clear();
              new_candidates.push_back(*i);
            }
          }
        }
      }
    }
    using std::swap;
    swap(candidates, new_candidates);
  }
}

/*! \brief
  Finds an admissible compatibility pivot or a feasibility stopping
  condition.

  Inspect rows with negative constants and select their positive
  lexicographic pivot candidates. False means one such row has no admissible
  positive column, proving incompatibility under the solver invariants. True
  with pi == s.num_rows() means no negative row remains; otherwise pi and pj
  identify the chosen pivot. Inputs and outputs follow valid tableau mapping
  and exact arithmetic prerequisites.

  @satisfies PPL-SPEC-001491
*/
bool
compatibility_check_find_pivot(const Matrix<PIP_Tree_Node::Row>& s,
                               const std::vector<dimension_type>& mapping,
                               const std::vector<bool>& basis,
                               dimension_type& pi, dimension_type& pj) {
  // Look for a negative RHS (i.e., constant term, stored in column 0),
  // maximizing pivot column.
  const dimension_type num_rows = s.num_rows();
  typedef compatibility_check_find_pivot_in_set_data data_struct;
  // This is used as a set, it is always sorted.
  typedef std::vector<std::pair<dimension_type, data_struct> > candidates_t;
  typedef std::map<dimension_type,data_struct> candidates_map_t;
  candidates_map_t candidates_map;
  for (dimension_type i = 0; i < num_rows; ++i) {
    const PIP_Tree_Node::Row& s_i = s[i];
    Coefficient_traits::const_reference s_i0 = s_i.get(0);
    if (s_i0 < 0) {
      dimension_type j{};
      if (!find_lexico_minimal_column(s, mapping, basis, s_i, dimension_type{1}, j)) {
        // No positive pivot candidate: unfeasible problem.
        return false;
      }
      Coefficient_traits::const_reference s_ij = s_i.get(j);
      const candidates_map_t::iterator itr = candidates_map.find(j);
      if (itr == candidates_map.end()) {
        data_struct& current_data = candidates_map[j];
        current_data.row_index = i;
        current_data.cost = s_i0;
        current_data.value = s_ij;
      }
      else {
        data_struct& current_data = itr->second;
        PPL_ASSERT(current_data.value > 0);

        // Before computing and comparing the actual values, the signs are
        // compared. This speeds up the code, because the values' computation
        // is a bit expensive.
        const int lhs_coeff_sgn = sgn(current_data.cost);
        const int rhs_coeff_sgn = sgn(s_i0);

        if (lhs_coeff_sgn != rhs_coeff_sgn) {
          // Same column: just compare the ratios.
          // This works since all columns are lexico-positive:
          // return cst_a * sij_b > cst_b * sij_a.
          if (lhs_coeff_sgn > rhs_coeff_sgn) {
            // Found better pivot
            current_data.row_index = i;
            current_data.cost = s_i0;
            current_data.value = s_ij;
          }
          // Otherwise, keep current pivot for this column.
        }
        else {
          // Sign comparison is not enough this time.
          // Do the full computation.
          PPL_ASSERT(s_ij > 0);

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
          const int comparison = compare_products(current_data.cost, s_ij,
                                                   s_i0, current_data.value);
#else
          PPL_DIRTY_TEMP_COEFFICIENT(lhs_coeff);
          lhs_coeff = current_data.cost;
          lhs_coeff *= s_ij;

          PPL_DIRTY_TEMP_COEFFICIENT(rhs_coeff);
          rhs_coeff = s_i0;
          rhs_coeff *= current_data.value;
          const int comparison
            = lhs_coeff == rhs_coeff ? 0 : lhs_coeff < rhs_coeff ? -1 : 1;
#endif

          // Same column: just compare the ratios.
          // This works since all columns are lexico-positive:
          // return cst_a * sij_b > cst_b * sij_a.
          if (comparison > 0) {
            // Found better pivot
            current_data.row_index = i;
            current_data.cost = s_i0;
            current_data.value = s_ij;
          }
          // Otherwise, keep current pivot for this column.
        }
      }
    }
  }
  // Refinement cannot displace a sole cached candidate.  Return it before
  // copying its coefficient-bearing record into a vector.
  if (candidates_map.size() == 1) {
    const candidates_map_t::const_iterator i = candidates_map.begin();
    pi = i->second.row_index;
    pj = i->first;
    return true;
  }

  candidates_t candidates;
  candidates.reserve(candidates_map.size());
  for (auto& candidate : candidates_map) {
    candidates.push_back(candidate);
  }
  if (!candidates.empty()) {
    compatibility_check_find_pivot_in_set(candidates, s, mapping, basis);
    PPL_ASSERT(!candidates.empty());
    pi = candidates.begin()->second.row_index;
    pj = candidates.begin()->first;
  }
  else {
    pi = s.num_rows();
    pj = 0;
  }

  return true;
}

} // namespace

namespace IO_Operators {

/*!
  @satisfies PPL-SPEC-001505 */
std::ostream&
operator<<(std::ostream& os, const PIP_Tree_Node& x) {
  x.print(os);
  return os;
}

/*!
  @satisfies PPL-SPEC-001501
*/
std::ostream&
operator<<(std::ostream& os, const PIP_Tree_Node::Artificial_Parameter& x) {
  const Linear_Expression& expr = static_cast<const Linear_Expression&>(x);
  os << "(" << expr << ") div " << x.denominator();
  return os;
}

} // namespace IO_Operators

PIP_Tree_Node::PIP_Tree_Node(const PIP_Problem* owner)
  : owner_(owner),
    parent_(nullptr),
    constraints_(),
    artificial_parameters() {
}

PIP_Tree_Node::PIP_Tree_Node(const PIP_Tree_Node& y)
  : owner_(y.owner_),
    parent_(nullptr), // NOTE: parent is not copied.
    constraints_(y.constraints_),
    artificial_parameters(y.artificial_parameters) {
}

PIP_Tree_Node::~PIP_Tree_Node() = default;

PIP_Tree_Node::Artificial_Parameter
::Artificial_Parameter(const Linear_Expression& expr,
                       Coefficient_traits::const_reference d)
  : Linear_Expression(expr), denom(d) {
  normalize_parameter();
}

/* @satisfies PPL-SPEC-001500 */
void
PIP_Tree_Node::Artificial_Parameter::normalize_parameter() {
  if (denom == 0) {
    throw std::invalid_argument("PIP_Tree_Node::Artificial_Parameter(e, d): "
                                "denominator d is zero.");
  }

  // Normalize the numerator and denominator together, preserving their ratio.
  Linear_Expression& param_expr = *this;
  if (denom < 0) {
    neg_assign(denom);
    neg_assign(param_expr);
  }

  // Compute GCD of parameter expression and denominator.

  Coefficient gcd = param_expr.gcd(dimension_type{0}, space_dimension() + 1);

  if (gcd == 1) {
    return;
  }

  if (gcd == 0) {
    gcd = denom;
  }
  else {
    gcd_assign(gcd, denom, gcd);
  }

  if (gcd == 1) {
    return;
  }

  // Divide coefficients and denominator by their (non-trivial) GCD.
  PPL_ASSERT(gcd > 1);
  param_expr.exact_div_assign(gcd, 0, space_dimension() + 1);
  Parma_Polyhedra_Library::exact_div_assign(denom, denom, gcd);

  PPL_ASSERT(OK());
}

bool
PIP_Tree_Node::Artificial_Parameter
::operator==(const PIP_Tree_Node::Artificial_Parameter& y) const {
  // Artificial parameters compare by numerator expression and denominator,
  // including their dimension; this comparison does not renormalize them.
  const Artificial_Parameter& x = *this;
  if (x.space_dimension() != y.space_dimension()) {
    return false;
  }
  if (x.denom != y.denom) {
    return false;
  }
  return x.is_equal_to(y);
}

bool
PIP_Tree_Node::Artificial_Parameter
::operator!=(const PIP_Tree_Node::Artificial_Parameter& y) const {
  return !operator==(y);
}

bool
PIP_Tree_Node::Artificial_Parameter::OK() const {
  if (denom <= 0) {
#ifndef NDEBUG
    std::cerr << "PIP_Tree_Node::Artificial_Parameter "
              << "has a non-positive denominator.\n";
#endif
    return false;
  }
  return true;
}

void
PIP_Tree_Node::Artificial_Parameter::ascii_dump(std::ostream& s) const {
  s << "artificial_parameter ";
  Linear_Expression::ascii_dump(s);
  s << " / " << denom << "\n";
}

bool
PIP_Tree_Node::Artificial_Parameter::ascii_load(std::istream& s) {
  std::string str;
  if (!(s >> str) || (str != "artificial_parameter")) {
    return false;
  }
  if (!Linear_Expression::ascii_load(s)) {
    return false;
  }
  if (!(s >> str) || (str != "/")) {
    return false;
  }
  if (!(s >> denom)) {
    return false;
  }
  // Preserve the serialized representation, including any common factor.
  // Constructor normalization is deliberately not applied when loading.
  return OK();
}

PPL_OUTPUT_DEFINITIONS(PIP_Tree_Node::Artificial_Parameter)

PIP_Solution_Node::PIP_Solution_Node(const PIP_Problem* owner)
  : PIP_Tree_Node(owner),
    tableau(),
    basis(),
    mapping(),
    var_row(),
    var_column(),
    special_equality_row(0),
    big_dimension(not_a_dimension()),
    sign(),
    solution(),
    solution_valid(false) {
}

PIP_Solution_Node::PIP_Solution_Node(const PIP_Solution_Node& y)
  : PIP_Tree_Node(y),
    tableau(y.tableau),
    basis(y.basis),
    mapping(y.mapping),
    var_row(y.var_row),
    var_column(y.var_column),
    special_equality_row(y.special_equality_row),
    big_dimension(y.big_dimension),
    sign(y.sign),
    solution(y.solution),
    solution_valid(y.solution_valid) {
}

PIP_Solution_Node::PIP_Solution_Node(const PIP_Solution_Node& y,
                                     No_Constraints)
  : PIP_Tree_Node(y.owner_), // NOTE: only copy owner.
    tableau(y.tableau),
    basis(y.basis),
    mapping(y.mapping),
    var_row(y.var_row),
    var_column(y.var_column),
    special_equality_row(y.special_equality_row),
    big_dimension(y.big_dimension),
    sign(y.sign),
    solution(y.solution),
    solution_valid(y.solution_valid) {
}

/* @satisfies PPL-SPEC-001499 */
PIP_Solution_Node::~PIP_Solution_Node() = default;

/* @satisfies PPL-SPEC-001499 */
PIP_Decision_Node::PIP_Decision_Node(const PIP_Problem* owner,
                                     PIP_Tree_Node* fcp,
                                     PIP_Tree_Node* tcp)
  : PIP_Tree_Node(owner),
    false_child(fcp),
    true_child(tcp) {
  if (false_child != nullptr) {
    false_child->set_parent(this);
  }
  if (true_child != nullptr) {
    true_child->set_parent(this);
  }
}

/* @satisfies PPL-SPEC-001499 */
PIP_Decision_Node::PIP_Decision_Node(const PIP_Decision_Node& y)
  : PIP_Tree_Node(y),
    false_child(nullptr),
    true_child(nullptr) {
  if (y.false_child != nullptr) {
    false_child = y.false_child->clone();
    false_child->set_parent(this);
  }
  // Protect false_child from exception safety issues.
  Subtree_Owner safe_node(false_child);
  if (y.true_child != nullptr) {
    true_child = y.true_child->clone();
    true_child->set_parent(this);
  }
  // It is now safe to release false_child.
  (void) safe_node.release();
}

/* @satisfies PPL-SPEC-001499 */
PIP_Decision_Node::~PIP_Decision_Node() {
  delete false_child;
  delete true_child;
}

void
PIP_Solution_Node::set_owner(const PIP_Problem* owner) {
  owner_ = owner;
}

void
PIP_Decision_Node::set_owner(const PIP_Problem* owner) {
  owner_ = owner;
  if (false_child != nullptr) {
    false_child->set_owner(owner);
  }
  if (true_child != nullptr) {
    true_child->set_owner(owner);
  }
}

bool
PIP_Solution_Node::check_ownership(const PIP_Problem* owner) const {
  return get_owner() == owner;
}

bool
PIP_Decision_Node::check_ownership(const PIP_Problem* owner) const {
  return (get_owner() == owner)
    && ((false_child == nullptr) || false_child->check_ownership(owner))
    && ((true_child == nullptr) || true_child->check_ownership(owner));
}

const PIP_Decision_Node*
PIP_Decision_Node::as_decision() const & {
  return this;
}

const PIP_Decision_Node*
PIP_Solution_Node::as_decision() const & {
  return nullptr;
}

const PIP_Solution_Node*
PIP_Decision_Node::as_solution() const & {
  return nullptr;
}

const PIP_Solution_Node*
PIP_Solution_Node::as_solution() const & {
  return this;
}

bool
PIP_Solution_Node::Tableau::OK() const {
  // Check shared tableau dimensions and the corresponding metadata
  // before using them as row or column indices.
  if (s.num_rows() != t.num_rows()) {
#ifndef NDEBUG
    std::cerr << "PIP_Solution_Node::Tableau matrices "
              << "have a different number of rows.\n";
#endif
    return false;
  }

  if (!s.OK() || !t.OK()) {
#ifndef NDEBUG
    std::cerr << "A PIP_Solution_Node::Tableau matrix is broken.\n";
#endif
    return false;
  }

  if (denom <= 0) {
#ifndef NDEBUG
    std::cerr << "PIP_Solution_Node::Tableau with non-positive "
              << "denominator.\n";
#endif
    return false;
  }

  // All tests passed.
  return true;
}

bool
PIP_Tree_Node::OK() const {
#ifndef NDEBUG
  using std::endl;
  using std::cerr;
#endif

  // Parameter constraint system should contain no strict inequalities.
  for (const Constraint& current_constraint : std::as_const(constraints_)) {
    if (current_constraint.is_strict_inequality()) {
#ifndef NDEBUG
      cerr << "The feasible region of the PIP_Problem parameter context"
           << "is defined by a constraint system containing strict "
           << "inequalities."
           << endl;
      ascii_dump(cerr);
#endif
      return false;
    }
  }
  return true;
}

/* @satisfies PPL-SPEC-001496
   @satisfies PPL-SPEC-001497 */
void
PIP_Tree_Node
::add_constraint(const Row& row, const Variables_Set& parameters) {
  // Compute the expression for the parameter constraint.
  Linear_Expression expr = Linear_Expression(row.get(0));
  Variables_Set::const_iterator j = parameters.begin();
  if (!parameters.empty()) {
    // Needed to avoid reallocations in expr when iterating upward.
    (void) add_mul_assign(expr, 0, Variable(*(parameters.rbegin())));
    // The number of increments of j plus one.
    dimension_type j_index = 1;
    Row::const_iterator i = row.begin();
    const Row::const_iterator i_end = row.end();
    if ((i != i_end) && (i.index() == 0)) {
      ++i;
    }
    // NOTE: iterating in [1..num_params].
    WEIGHT_BEGIN();
    for ( ; i != i_end; ++i) {
      PPL_ASSERT(i.index() <= parameters.size());
      std::advance(j, i.index() - j_index);
      j_index = i.index();
      WEIGHT_ADD(74);
      (void) add_mul_assign(expr, *i, Variable(*j));
    }
  }
  // Add the parameter constraint.
  constraints_.insert(expr >= 0);
}

/* @satisfies PPL-SPEC-001496
   @satisfies PPL-SPEC-001497 */
void
PIP_Tree_Node::parent_merge() {
  const PIP_Decision_Node& parent = *parent_;

  // Merge the parent's artificial parameters.
  (void) artificial_parameters.insert(artificial_parameters.begin(),
                               parent.art_parameter_begin(),
                               parent.art_parameter_end());

  PPL_ASSERT(OK());
}

bool
PIP_Solution_Node::OK() const {
#ifndef NDEBUG
  using std::cerr;
#endif
  if (!PIP_Tree_Node::OK()) {
    return false;
  }

  // Check that every member used is OK.

  if (!tableau.OK()) {
    return false;
  }

  return check_mapping_invariants();
}

/*! Checks local vector/tableau correspondence before indexed access.
    @satisfies PPL-SPEC-001502
    @satisfies PPL-SPEC-001505
*/
bool
PIP_Solution_Node::check_mapping_invariants() const {
// Check shared tableau dimensions and the corresponding metadata
// before using them as row or column indices.
#ifndef NDEBUG
  using std::cerr;
#endif
  // Check coherency of basis, mapping, var_row and var_column
  if (basis.size() != mapping.size()) {
#ifndef NDEBUG
    cerr << "The PIP_Solution_Node::basis and PIP_Solution_Node::mapping "
         << "vectors do not have the same number of elements.\n";
#endif
    return false;
  }
  if (basis.size() != (var_row.size() + var_column.size())) {
#ifndef NDEBUG
    cerr << "The sum of number of elements in the PIP_Solution_Node::var_row "
         << "and PIP_Solution_Node::var_column vectors is different from the "
         << "number of elements in the PIP_Solution_Node::basis vector.\n";
#endif
    return false;
  }
  if (var_column.size() != tableau.s.num_columns()) {
#ifndef NDEBUG
    cerr << "The number of elements in the PIP_Solution_Node::var_column "
         << "vector is different from the number of columns in the "
         << "PIP_Solution_Node::tableau.s matrix.\n";
#endif
    return false;
  }
  if (var_row.size() != tableau.s.num_rows()) {
#ifndef NDEBUG
    cerr << "The number of elements in the PIP_Solution_Node::var_row "
         << "vector is different from the number of rows in the "
         << "PIP_Solution_Node::tableau.s matrix.\n";
#endif
    return false;
  }
  for (dimension_type i = mapping.size(); i-- > 0; ) {
    const dimension_type row_column = mapping[i];
    if (basis[i] && ((row_column >= var_column.size())
                     || (var_column[row_column] != i))) {
#ifndef NDEBUG
      cerr << "Variable " << i << " is basic and corresponds to column "
           << row_column << " but PIP_Solution_Node::var_column["
           << row_column << "] does not correspond to variable " << i
           << ".\n";
#endif
      return false;
    }
    if (!basis[i] && ((row_column >= var_row.size())
                      || (var_row[row_column] != i))) {
#ifndef NDEBUG
      cerr << "Variable " << i << " is nonbasic and corresponds to row "
           << row_column << " but PIP_Solution_Node::var_row["
           << row_column << "] does not correspond to variable " << i
           << ".\n";
#endif
      return false;
    }
  }
  // All checks passed.
  return true;
}

bool
PIP_Decision_Node::OK() const {
  // Perform base class well-formedness check on this node.
  if (!PIP_Tree_Node::OK()) {
    return false;
  }

  // Recursively check if child nodes are well-formed.
  if ((false_child != nullptr) && !false_child->OK()) {
    return false;
  }
  if ((true_child != nullptr) && !true_child->OK()) {
    return false;
  }

  return check_decision_invariants();
}

/*! Checks the local branching shape without revisiting validated subtrees.
    @satisfies PPL-SPEC-001502
    @satisfies PPL-SPEC-001505
*/
bool
PIP_Decision_Node::check_decision_invariants() const {
  // Decision nodes should always have a true child.
  if (true_child == nullptr) {
#ifndef NDEBUG
    std::cerr << "PIP_Decision_Node with no 'true' child.\n";
#endif
    return false;
  }

  // Decision nodes with a false child must have exactly one constraint.
  if (false_child != nullptr) {
    const dimension_type dist = Implementation::num_constraints(constraints_);
    if (dist != 1) {
#ifndef NDEBUG
      std::cerr << "PIP_Decision_Node with a 'false' child has "
                << dist << " parametric constraints (should be 1).\n";
#endif
      return false;
    }
  }

  // All checks passed.
  return true;
}

// When space dimensions are added to an already
// solved problem, artificial parameters are renumbered; the expressions
// stored in the tree (artificial parameter definitions and node guards)
// must be shifted accordingly.
namespace {
template <typename Artificials>
void
shift_artificial_dimensions(Constraint_System& cs, Artificials& aps,
                            const dimension_type old_dim,
                            const dimension_type n) {
  for (auto& ap : aps) {
    if (ap.space_dimension() > old_dim) {
      ap.shift_space_dimensions(Variable(old_dim), n);
    }
  }
  if (cs.space_dimension() <= old_dim) {
    return;
  }
  Constraint_System shifted;
  for (const Constraint& c : std::as_const(cs)) {
    Linear_Expression e(c.expression());
    if (e.space_dimension() > old_dim) {
      e.shift_space_dimensions(Variable(old_dim), n);
    }
    shifted.insert(c.is_equality() ? Constraint(e == 0) : Constraint(e >= 0));
  }
  using std::swap;
  swap(cs, shifted);
}
} // namespace

/* @satisfies PPL-SPEC-001489 */
void
PIP_Decision_Node::update_tableau(
    const PIP_Problem& pip,
    const dimension_type external_space_dim,
    const dimension_type first_pending_constraint,
    const Constraint_Sequence& input_cs,
    const Variables_Set& parameters) {
  // Propagate the same pending problem update to both existing branches;
  // a missing false branch represents no subtree to update.
  if (external_space_dim > pip.internal_space_dim) {
    shift_artificial_dimensions(constraints_, artificial_parameters,
                                pip.internal_space_dim,
                                external_space_dim
                                - pip.internal_space_dim);
  }

  true_child->update_tableau(pip,
                             external_space_dim,
                             first_pending_constraint,
                             input_cs,
                             parameters);
  if (false_child != nullptr) {
    false_child->update_tableau(pip,
                                external_space_dim,
                                first_pending_constraint,
                                input_cs,
                                parameters);
  }
  PPL_ASSERT(OK());
}

/* @satisfies PPL-SPEC-001489 */
PIP_Tree_Node*
PIP_Decision_Node::solve(const PIP_Problem& pip,
                         const bool check_feasible_context,
                         const Matrix<Row>& context,
                         const Variables_Set& params,
                         dimension_type space_dim,
                         const int indent_level) & {
  PPL_ASSERT(indent_level >= 0);
#ifdef NOISY_PIP_TREE_STRUCTURE
  indent_and_print(std::cerr, indent_level, "=== SOLVING DECISION NODE\n");
#else
  PPL_USED(indent_level);
#endif
  PPL_ASSERT(true_child != nullptr);
  Matrix<Row> context_true(context);
  Variables_Set all_params(params);
  const dimension_type num_art_params = artificial_parameters.size();
  add_artificial_parameters(context_true, all_params, space_dim,
                            num_art_params);
  merge_assign(context_true, constraints_, all_params);
  const bool has_false_child = (false_child != nullptr);
  const bool has_true_child = (true_child != nullptr);
#ifdef NOISY_PIP_TREE_STRUCTURE
  indent_and_print(std::cerr, indent_level,
                   "=== DECISION: SOLVING THEN CHILD\n");
#endif
  true_child = true_child->solve(pip, check_feasible_context,
                                 context_true, all_params, space_dim,
                                 indent_level + 1);
  // The child's solve() may return a different
  // node (e.g., a freshly built decision node replacing a solution node);
  // that node must be re-parented or a later parent_merge() dereferences
  // a null/stale parent pointer.
  if (true_child != nullptr) {
    true_child->set_parent(this);
  }

  if (has_false_child) {
    // Decision nodes with false child must have exactly one constraint
    PPL_ASSERT(1 == Implementation::num_constraints(constraints_));
    // NOTE: modify context_true in place, complementing its last constraint.
    Matrix<Row>& context_false = context_true;
    Row& last = context_false[context_false.num_rows() - 1];
    complement_assign(last, last, 1);
#ifdef NOISY_PIP_TREE_STRUCTURE
    indent_and_print(std::cerr, indent_level,
                     "=== DECISION: SOLVING ELSE CHILD\n");
#endif
    false_child = false_child->solve(pip, check_feasible_context,
                                     context_false, all_params, space_dim,
                                     indent_level + 1);
    if (false_child != nullptr) {
      false_child->set_parent(this);
    }
  }

  if ((true_child == nullptr) && (false_child == nullptr)) {
    // No children: the whole subtree is unfeasible.
#ifdef NOISY_PIP_TREE_STRUCTURE
    indent_and_print(std::cerr, indent_level,
                     "=== DECISION: BOTH BRANCHES NOW UNFEASIBLE: _|_\n");
#endif
    delete this;
    return nullptr;
  }

  if (has_false_child && (false_child == nullptr)) {
    // The true child is valid only under this node's guard.  A failed
    // false child does not make the guard redundant with the context.
#ifdef NOISY_PIP_TREE_STRUCTURE
    indent_and_print(std::cerr, indent_level,
                     "=== DECISION: ELSE BRANCH NOW UNFEASIBLE\n");
    indent_and_print(std::cerr, indent_level,
                     "==> retain guard and then branch.\n");
#endif
    PPL_ASSERT(OK());
    return this;
  }
  else if (has_true_child && (true_child == nullptr)) {
    // Keep the surviving false branch under the complement of its guard.
    // Parameter values are integers, so !(e >= 0) is -e - 1 >= 0.
    PPL_ASSERT(1 == Implementation::num_constraints(constraints_));
    Constraint_System complemented;
    complemented.insert(-Linear_Expression(constraints_.begin()->expression())
                         >= 1);
    swap(constraints_, complemented);
    true_child = false_child;
    false_child = nullptr;
#ifdef NOISY_PIP_TREE_STRUCTURE
    indent_and_print(std::cerr, indent_level,
                     "=== DECISION: THEN BRANCH NOW UNFEASIBLE\n");
    indent_and_print(std::cerr, indent_level,
                     "==> retain complemented guard and else branch.\n");
#endif
    PPL_ASSERT(OK());
    return this;
  }
  else if (check_feasible_context) {
    // Test all constraints for redundancy with the context, and eliminate
    // them if not necessary.
    Constraint_System cs;
    swap(cs, constraints_);
    for (const Constraint& current_constraint : std::as_const(cs)) {
      Matrix<Row> ctx_copy(context);
      // Lift the parent context without adding the guard being tested.
      add_artificial_parameters(ctx_copy, num_art_params);
      merge_assign(ctx_copy, Constraint_System(current_constraint), all_params);
      Row& last = ctx_copy[ctx_copy.num_rows()-1];
      complement_assign(last, last, 1);
      if (compatibility_check(ctx_copy)) {
        // The constraint is not redundant with the context: keep it.
        constraints_.insert(current_constraint);
      }
    }
    // If the constraints set has become empty, only keep the true child.
    if (constraints_.empty()) {
#ifdef NOISY_PIP_TREE_STRUCTURE
      indent_and_print(std::cerr, indent_level,
                       "=== DECISION: NO BRANCHING CONSTRAINTS LEFT\n");
      indent_and_print(std::cerr, indent_level,
                       "==> merge then branch with parent.\n");
#endif
      PIP_Tree_Node* const node = true_child;
      node->parent_merge();
      node->set_parent(parent());
      true_child = nullptr;
      delete this;
      PPL_ASSERT(node->OK());
      return node;
    }
  }
  else {
    // No child needs replacement, and context-redundancy checking was not requested.
  }
  PPL_ASSERT(OK());
  return this;
}

void
PIP_Decision_Node::ascii_dump(std::ostream& s) const {
  // Dump base class info.
  PIP_Tree_Node::ascii_dump(s);

  // Dump true child (if any).
  s << "\ntrue_child: ";
  if (true_child == nullptr) {
    // Note: this branch should normally be unreachable code, since a
    // well-formed decision node always has a true child. We keep this code
    // for debugging purposes (since we want to dump broken nodes).
    s << "BOTTOM\n";
  }
  else if (const PIP_Decision_Node* const dec = true_child->as_decision()) {
    s << "DECISION\n";
    dec->ascii_dump(s);
  }
  else {
    const PIP_Solution_Node* const sol = true_child->as_solution();
    PPL_ASSERT(sol != nullptr);
    s << "SOLUTION\n";
    sol->ascii_dump(s);
  }

  // Dump false child (if any).
  s << "\nfalse_child: ";
  if (false_child == nullptr) {
    s << "BOTTOM\n";
  }
  else if (const PIP_Decision_Node* const dec = false_child->as_decision()) {
    // The false branch can require another parameter-dependent decision.
    // Such subtrees can be produced by solving or incrementally refining
    // a problem, and are part of the serialized solution.
    // Dump the subtree recursively rather than assuming a leaf.
    // The same shape must be accepted by ascii_load().
    s << "DECISION\n";
    dec->ascii_dump(s);
  }
  else {
    const PIP_Solution_Node* const sol = false_child->as_solution();
    PPL_ASSERT(sol != nullptr);
    s << "SOLUTION\n";
    sol->ascii_dump(s);
  }
}

bool
PIP_Decision_Node::ascii_load(std::istream& s) {
  std::string str;

  // Load base class info.
  if (!PIP_Tree_Node::ascii_load(s)) {
    return false;
  }

  // Release the "true" subtree (if any).
  delete true_child;
  true_child = nullptr;

  // Load true child (if any).
  if (!(s >> str) || (str != "true_child:")) {
    return false;
  }
  if (!(s >> str)) {
    return false;
  }
  if (str == "BOTTOM") {
    // Note: normally unreachable code (see comment on ascii_dump).
    true_child = nullptr;
  }
  else if (str == "DECISION") {
    PIP_Decision_Node* const dec = new PIP_Decision_Node(owner_, nullptr, nullptr);
    true_child = dec;
    if (!dec->ascii_load(s)) {
      return false;
    }
  }
  else if (str == "SOLUTION") {
    PIP_Solution_Node* const sol = new PIP_Solution_Node(owner_);
    true_child = sol;
    if (!sol->ascii_load(s)) {
      return false;
    }
  }
  else {
    // Unknown node kind.
    return false;
  }

  // Release the "false" subtree (if any).
  delete false_child;
  false_child = nullptr;

  // Load false child (if any).
  if (!(s >> str) || (str != "false_child:")) {
    return false;
  }
  if (!(s >> str)) {
    return false;
  }
  if (str == "BOTTOM") {
    false_child = nullptr;
  }
  else if (str == "DECISION") {
    // Restore the complete decision subtree on the false branch.
    PIP_Decision_Node* const dec = new PIP_Decision_Node(owner_, nullptr, nullptr);
    false_child = dec;
    if (!dec->ascii_load(s)) {
      return false;
    }
  }
  else if (str == "SOLUTION") {
    PIP_Solution_Node* const sol = new PIP_Solution_Node(owner_);
    false_child = sol;
    if (!sol->ascii_load(s)) {
      return false;
    }
  }
  else {
    // Unknown node kind.
    return false;
  }

  // Restore non-owning backlinks after loading both subtrees.
  if (true_child != nullptr) {
    true_child->set_parent(this);
  }
  if (false_child != nullptr) {
    false_child->set_parent(this);
  }

  // Loaded all info.
  return check_decision_invariants();
}

/*!
  @satisfies PPL-SPEC-001489 */
void
PIP_Solution_Node::Tableau::normalize() {
  // Cancel a positive common factor from both numerator matrices and
  // denom together, preserving every rational tableau coefficient.
  if (denom == 1) {
    return;
  }

  const dimension_type num_rows = s.num_rows();

  // A gcd of one cannot decrease further, so no remaining coefficient
  // can reveal a common factor to remove.
  PPL_DIRTY_TEMP_COEFFICIENT(gcd);
  gcd = denom;
  for (dimension_type i = num_rows; i-- > 0; ) {
    WEIGHT_BEGIN();
    const Row& s_i = s[i];
    for (const auto& coefficient : std::as_const(s_i)) {
      Coefficient_traits::const_reference s_ij = coefficient;
      if (s_ij != 0) {
        WEIGHT_ADD(30);
        gcd_assign(gcd, s_ij, gcd);
        if (gcd == 1) {
          return;
        }
      }
    }
    WEIGHT_BEGIN();
    const Row& t_i = t[i];
    for (const auto& coefficient : std::as_const(t_i)) {
      Coefficient_traits::const_reference t_ij = coefficient;
      if (t_ij != 0) {
        WEIGHT_ADD(14);
        gcd_assign(gcd, t_ij, gcd);
        if (gcd == 1) {
          return;
        }
      }
    }
  }
  PPL_ASSERT(gcd > 1);
  // Normalize all coefficients.
  WEIGHT_BEGIN();
  for (dimension_type i = num_rows; i-- > 0; ) {
    Row& s_i = s[i];
    for (auto& coefficient : s_i) {
      Coefficient& s_ij = coefficient;
      WEIGHT_ADD(19);
      exact_div_assign(s_ij, s_ij, gcd);
    }
    Row& t_i = t[i];
    for (auto& coefficient : t_i) {
      Coefficient& t_ij = coefficient;
      WEIGHT_ADD(27);
      exact_div_assign(t_ij, t_ij, gcd);
    }
  }
  // Normalize denominator.
  exact_div_assign(denom, denom, gcd);
}

/*!
  @satisfies PPL-SPEC-001489 */
void
PIP_Solution_Node::Tableau::scale(Coefficient_traits::const_reference ratio) {
  // Scale both numerator matrices and their shared denominator together,
  // preserving every represented rational tableau entry.
  WEIGHT_BEGIN();
  for (dimension_type i = s.num_rows(); i-- > 0; ) {
    Row& s_i = s[i];
    for (auto& coefficient : s_i) {
      WEIGHT_ADD(19);
      coefficient *= ratio;
    }
    Row& t_i = t[i];
    for (auto& coefficient : t_i) {
      WEIGHT_ADD(25);
      coefficient *= ratio;
    }
  }
  denom *= ratio;
}

/*!
  @satisfies PPL-SPEC-001491 */
bool
PIP_Solution_Node::Tableau
::is_better_pivot(const std::vector<dimension_type>& var_mapping,
                  const std::vector<bool>& var_basis,
                  const dimension_type row_0,
                  const dimension_type col_0,
                  const dimension_type row_1,
                  const dimension_type col_1) const {
  const dimension_type num_params = t.num_columns();
  const dimension_type num_rows = s.num_rows();
  const Row& s_0 = s[row_0];
  const Row& s_1 = s[row_1];
  Coefficient_traits::const_reference s_0_0 = s_0.get(col_0);
  Coefficient_traits::const_reference s_1_1 = s_1.get(col_1);
  const Row& t_0 = t[row_0];
  const Row& t_1 = t[row_1];
#if !defined(PPL_CHECKED_INTEGERS) && !defined(PPL_NATIVE_INTEGERS)
  PPL_DIRTY_TEMP_COEFFICIENT(product_0);
  PPL_DIRTY_TEMP_COEFFICIENT(product_1);
#endif
  WEIGHT_BEGIN();
  // On exit from the loop, if j_mismatch == num_params then
  // no column mismatch was found.
  dimension_type j_mismatch = num_params;
  Row::const_iterator j0 = t_0.end();
  const Row::const_iterator j0_end = t_0.end();
  Row::const_iterator j1 = t_1.end();
  const Row::const_iterator j1_end = t_1.end();
  for (dimension_type i = 0; i < num_rows; ++i) {
    const Row& s_i = s[i];
    Coefficient_traits::const_reference s_i_col_0 = s_i.get(col_0);
    Coefficient_traits::const_reference s_i_col_1 = s_i.get(col_1);
    j0 = t_0.begin();
    j1 = t_1.begin();
    while ((j0 != j0_end) && (j1 != j1_end)) {
      if (j0.index() == j1.index()) {
        WEIGHT_ADD(1361);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
        const bool different
          = compare_products(*j0, s_1_1, s_i_col_0,
                               *j1, s_0_0, s_i_col_1) != 0;
#else
        product_0 = (*j0) * s_1_1 * s_i_col_0;
        product_1 = (*j1) * s_0_0 * s_i_col_1;
        const bool different = product_0 != product_1;
#endif
        if (different) {
          // Mismatch found: exit from both loops.
          j_mismatch = j0.index();
          goto end_loop;
        }
        ++j0;
        ++j1;
      }
      else
        if (j0.index() < j1.index()) {
          if ((*j0 != 0) && (s_1_1 != 0) && (s_i_col_0 != 0)) {
            // Mismatch found: exit from both loops.
            j_mismatch = j0.index();
            goto end_loop;
          }
          ++j0;
        }
        else {
          PPL_ASSERT(j0.index() > j1.index());
          if ((*j1 != 0) && (s_0_0 != 0) && (s_i_col_1 != 0)) {
            // Mismatch found: exit from both loops.
            j_mismatch = j1.index();
            goto end_loop;
          }
          ++j1;
        }
    }
    while (j0 != j0_end) {
      if ((*j0 != 0) && (s_1_1 != 0) && (s_i_col_0 != 0)) {
        // Mismatch found: exit from both loops.
        j_mismatch = j0.index();
        goto end_loop;
      }
      ++j0;
    }
    while (j1 != j1_end) {
      if ((*j1 != 0) && (s_0_0 != 0) && (s_i_col_1 != 0)) {
        // Mismatch found: exit from both loops.
        j_mismatch = j1.index();
        goto end_loop;
      }
      ++j1;
    }
  }

 end_loop:
  if (j_mismatch == num_params) {
    return false;
  }
  // A sparse row may omit the mismatching column: its iterator is then
  // either at a later column or at end.  Use zero in both cases.
  Coefficient_traits::const_reference cst_0
    = ((j0 != j0_end) && (j0.index() == j_mismatch)) ? *j0 : Coefficient_zero();
  Coefficient_traits::const_reference cst_1
    = ((j1 != j1_end) && (j1.index() == j_mismatch)) ? *j1 : Coefficient_zero();
  return column_lower(s, var_mapping, var_basis,
                      s_0, col_0, s_1, col_1, cst_0, cst_1);
}

void
PIP_Tree_Node::ascii_dump(std::ostream& s) const {
  // Write common node data before the node-specific tableau and mapping
  // records, preserving the serialized solver state rather than just its
  // printed parametric solution.
  s << "constraints_\n";
  constraints_.ascii_dump(s);
  const dimension_type artificial_parameters_size
    = artificial_parameters.size();
  s << "\nartificial_parameters( " << artificial_parameters_size << " )\n";
  for (dimension_type i = 0; i < artificial_parameters_size; ++i) {
    artificial_parameters[i].ascii_dump(s);
  }
}

bool
PIP_Tree_Node::ascii_load(std::istream& s) {
  // Load the compatible record in field order and check its structural
  // invariants. Replacement is incremental; an extraction failure need not
  // restore the previous contents.
  std::string str;
  if (!(s >> str) || (str != "constraints_")) {
    return false;
  }
  if (!constraints_.ascii_load(s)) {
    return false;
  }

  if (!(s >> str) || (str != "artificial_parameters(")) {
    return false;
  }

  dimension_type artificial_parameters_size{};
  if (!Implementation::ascii_load_unsigned(s, artificial_parameters_size)
      || (artificial_parameters_size > artificial_parameters.max_size())) {
    return false;
  }

  if (!(s >> str) || (str != ")")) {
    return false;
  }
  artificial_parameters.clear();
  Artificial_Parameter ap;
  for (dimension_type i = 0; i < artificial_parameters_size; ++i) {
    if (!ap.ascii_load(s)) {
      return false;
    }
    artificial_parameters.push_back(ap);
  }

  return PIP_Tree_Node::OK();
}

PIP_Tree_Node*
PIP_Solution_Node::clone() const {
  return new PIP_Solution_Node(*this);
}

PIP_Tree_Node*
PIP_Decision_Node::clone() const {
  return new PIP_Decision_Node(*this);
}

void
PIP_Solution_Node::Tableau::ascii_dump(std::ostream& os) const {
  os << "denominator " << denom << "\n";
  os << "variables ";
  s.ascii_dump(os);
  os << "parameters ";
  t.ascii_dump(os);
}

bool
PIP_Solution_Node::Tableau::ascii_load(std::istream& is) {
  // Load the compatible record in field order and check its structural
  // invariants. Replacement is incremental; an extraction failure need not
  // restore the previous contents.
  std::string str;
  if (!(is >> str) || (str != "denominator")) {
    return false;
  }
  Coefficient d;
  if (!(is >> d) || d <= 0) {
    return false;
  }
  denom = d;
  if (!(is >> str) || (str != "variables")) {
    return false;
  }
  if (!s.ascii_load(is)) {
    return false;
  }
  if (!(is >> str) || (str != "parameters")) {
    return false;
  }
  if (!t.ascii_load(is, s.num_rows(), t.max_num_columns())) {
    return false;
  }
  return s.num_rows() == t.num_rows();
}

void
PIP_Solution_Node::ascii_dump(std::ostream& os) const {
  // Write common node data before the node-specific tableau and mapping
  // records, preserving the serialized solver state rather than just its
  // printed parametric solution.
  PIP_Tree_Node::ascii_dump(os);

  os << "\ntableau\n";
  tableau.ascii_dump(os);

  os << "\nbasis ";
  const dimension_type basis_size = basis.size();
  os << basis_size;
  for (dimension_type i = 0; i < basis_size; ++i) {
    os << (basis[i] ? " true" : " false");
  }

  os << "\nmapping ";
  const dimension_type mapping_size = mapping.size();
  os << mapping_size;
  for (dimension_type i = 0; i < mapping_size; ++i) {
    os << " " << mapping[i];
  }

  os << "\nvar_row ";
  const dimension_type var_row_size = var_row.size();
  os << var_row_size;
  for (dimension_type i = 0; i < var_row_size; ++i) {
    os << " " << var_row[i];
  }

  os << "\nvar_column ";
  const dimension_type var_column_size = var_column.size();
  os << var_column_size;
  for (dimension_type i = 0; i < var_column_size; ++i) {
    os << " " << var_column[i];
  }

  os << "\n";

  os << "special_equality_row " << special_equality_row << "\n";
  os << "big_dimension " << big_dimension << "\n";

  os << "sign ";
  const dimension_type sign_size = sign.size();
  os << sign_size;
  for (dimension_type i = 0; i < sign_size; ++i) {
    os << " ";
    switch (sign[i]) {
    case UNKNOWN:
      os << "UNKNOWN";
      break;
    case ZERO:
      os << "ZERO";
      break;
    case POSITIVE:
      os << "POSITIVE";
      break;
    case NEGATIVE:
      os << "NEGATIVE";
      break;
    case MIXED:
      os << "MIXED";
      break;
    }
  }
  os << "\n";

  const dimension_type solution_size = solution.size();
  os << "solution " << solution_size << "\n";
  for (dimension_type i = 0; i < solution_size; ++i) {
    solution[i].ascii_dump(os);
  }
  os << "\n";

  os << "solution_valid " << (solution_valid ? "true" : "false") << "\n";
}

bool
PIP_Solution_Node::ascii_load(std::istream& is) {
  // Load the serialized solver fields in their written order. The state
  // is replaced incrementally; token and structural checks reject malformed
  // records without promising restoration of the previous problem.
  if (!PIP_Tree_Node::ascii_load(is)) {
    return false;
  }

  std::string str;
  if (!(is >> str) || (str != "tableau")) {
    return false;
  }
  if (!tableau.ascii_load(is)) {
    return false;
  }
  const dimension_type rows = tableau.s.num_rows();
  const dimension_type columns = tableau.s.num_columns();
  if (rows > not_a_dimension() - columns) {
    return false;
  }
  if (!(is >> str) || (str != "basis")) {
    return false;
  }
  dimension_type basis_size{};
  if (!Implementation::ascii_load_unsigned(is, basis_size)
      || basis_size != rows + columns || basis_size > basis.max_size()) {
    return false;
  }
  basis.clear();
  for (dimension_type i = 0; i < basis_size; ++i) {
    if (!(is >> str)) {
      return false;
    }
    bool val = false;
    if (str == "true") {
      val = true;
    }
    else if (str != "false") {
      return false;
    }
    else {
      // The false token retains the initialized false value.
    }
    basis.push_back(val);
  }

  if (!(is >> str) || (str != "mapping")) {
    return false;
  }
  dimension_type mapping_size{};
  if (!Implementation::ascii_load_unsigned(is, mapping_size)
      || mapping_size != basis_size || mapping_size > mapping.max_size()) {
    return false;
  }
  mapping.clear();
  for (dimension_type i = 0; i < mapping_size; ++i) {
    dimension_type val{};
    if (!Implementation::ascii_load_unsigned(is, val)
        || val >= (basis[i] ? columns : rows)) {
      return false;
    }
    mapping.push_back(val);
  }

  if (!(is >> str) || (str != "var_row")) {
    return false;
  }
  dimension_type var_row_size{};
  if (!Implementation::ascii_load_unsigned(is, var_row_size)
      || var_row_size != rows || var_row_size > var_row.max_size()) {
    return false;
  }
  var_row.clear();
  for (dimension_type i = 0; i < var_row_size; ++i) {
    dimension_type val{};
    if (!Implementation::ascii_load_unsigned(is, val) || val >= basis_size) {
      return false;
    }
    var_row.push_back(val);
  }

  if (!(is >> str) || (str != "var_column")) {
    return false;
  }
  dimension_type var_column_size{};
  if (!Implementation::ascii_load_unsigned(is, var_column_size)
      || var_column_size != columns || var_column_size > var_column.max_size()) {
    return false;
  }
  var_column.clear();
  for (dimension_type i = 0; i < var_column_size; ++i) {
    dimension_type val{};
    if (!Implementation::ascii_load_unsigned(is, val) || val >= basis_size) {
      return false;
    }
    var_column.push_back(val);
  }

  if (!(is >> str) || (str != "special_equality_row")) {
    return false;
  }
  if (!Implementation::ascii_load_unsigned(is, special_equality_row)
      || (special_equality_row != 0 && special_equality_row >= mapping.size())) {
    return false;
  }

  if (!(is >> str) || (str != "big_dimension")) {
    return false;
  }
  if (!Implementation::ascii_load_unsigned(is, big_dimension)
      || big_dimension == 0
      || (big_dimension != not_a_dimension()
          && big_dimension >= tableau.t.num_columns())) {
    return false;
  }

  if (!(is >> str) || (str != "sign")) {
    return false;
  }
  dimension_type sign_size{};
  if (!Implementation::ascii_load_unsigned(is, sign_size)
      || sign_size != rows || sign_size > sign.max_size()) {
    return false;
  }

  sign.clear();
  for (dimension_type i = 0; i < sign_size; ++i) {
    if (!(is >> str)) {
      return false;
    }
    Row_Sign val{};
    if (str == "UNKNOWN") {
      val = UNKNOWN;
    }
    else if (str == "ZERO") {
      val = ZERO;
    }
    else if (str == "POSITIVE") {
      val = POSITIVE;
    }
    else if (str == "NEGATIVE") {
      val = NEGATIVE;
    }
    else if (str == "MIXED") {
      val = MIXED;
    }
    else {
      return false;
    }
    sign.push_back(val);
  }

  if (!(is >> str) || (str != "solution")) {
    return false;
  }
  dimension_type solution_size{};
  if (!Implementation::ascii_load_unsigned(is, solution_size)
      || solution_size > columns || solution_size > solution.max_size()) {
    return false;
  }
  solution.clear();
  for (dimension_type i = 0; i < solution_size; ++i) {
    Linear_Expression val;
    if (!val.ascii_load(is)) {
      return false;
    }
    solution.push_back(val);
  }

  if (!(is >> str) || (str != "solution_valid")) {
    return false;
  }
  if (!(is >> str)) {
    return false;
  }
  if (str == "true") {
    solution_valid = true;
  }
  else if (str == "false") {
    solution_valid = false;
  }
  else {
    return false;
  }

  if (solution_valid && solution.size() != columns) {
    return false;
  }
  return check_mapping_invariants();
}

/* @satisfies PPL-SPEC-001489
   @satisfies PPL-SPEC-001492 */
PIP_Solution_Node::Row_Sign
PIP_Solution_Node::row_sign(const Row& x,
                            const dimension_type big_parameter_dimension) {
  if (big_parameter_dimension != not_a_dimension()) {
    // If a big parameter has been set and its coefficient is not zero,
    // then return the sign of the coefficient.
    Coefficient_traits::const_reference x_big = x.get(big_parameter_dimension);
    if (x_big > 0) {
      return POSITIVE;
    }
    if (x_big < 0) {
      return NEGATIVE;
    }
    // Otherwise x_big == 0, then no big parameter involved.
  }

  PIP_Solution_Node::Row_Sign computed_sign = ZERO;
  for (const auto& i_value : std::as_const(x)) {
    Coefficient_traits::const_reference x_i = i_value;
    if (x_i > 0) {
      if (computed_sign == NEGATIVE) {
        return MIXED;
      }
      computed_sign = POSITIVE;
    }
    else if (x_i < 0) {
      if (computed_sign == POSITIVE) {
        return MIXED;
      }
      computed_sign = NEGATIVE;
    }
    else {
      // A zero coefficient does not change the accumulated row sign.
    }
  }
  return computed_sign;
}

namespace {

// Do not use Sparse_Row's ordinary assignment here: CO_Tree assignment
// destroys and reallocates all coefficient storage. Retaining stored zeroes
// is harmless to the simplex predicates, which inspect coefficient values.
// This also preserves admitted bounded-coefficient assignment semantics.
/*!
  \brief Restores one working row from the supplied source.
  \param target Destination row receiving the copied coefficients.
  \param source Source row or descriptor retained under the selected
    transfer/copy contract.
  @satisfies PPL-SPEC-001741
*/
void
copy_compatibility_row(PIP_Tree_Node::Row& target,
                       const PIP_Tree_Node::Row& source) {
  PPL_ASSERT(&target != &source);
  PPL_ASSERT(target.size() == source.size());
  for (auto& coefficient : target) {
    coefficient = 0;
  }
  for (auto i = source.begin(), end = source.end(); i != end; ++i) {
    target[i.index()] = *i;
  }
}

/*!
  \brief Resizes and clears one working row.
  \param row Row resized and cleared in place.
  \param columns Number of coefficients in the cleared row.
  @satisfies PPL-SPEC-001741
*/
void
zero_compatibility_row(PIP_Tree_Node::Row& row, dimension_type columns) {
  row.resize(columns);
  for (auto& coefficient : row) {
    coefficient = 0;
  }
}

} // namespace

/*! @satisfies PPL-SPEC-001741 */
void
PIP_Implementation::Compatibility_Workspace
::add_zero_row(Matrix<Row>& target) {
  if (recycled_rows.empty()) {
    target.add_zero_rows(1);
    return;
  }
  Row& row = recycled_rows.back();
  zero_compatibility_row(row, target.num_columns());
  target.add_recycled_row(row);
  recycled_rows.pop_back();
}

/*! @satisfies PPL-SPEC-001741 */
void
PIP_Implementation::Compatibility_Workspace
::load_context(const Matrix<Row>& context, const Row* extra) {
  PPL_ASSERT(&context != &tableau);
  const dimension_type source_rows = context.num_rows();
  if (extra != nullptr && source_rows == Matrix<Row>::max_num_rows()) {
    throw std::length_error("PIP compatibility context has too many rows");
  }
  const dimension_type requested_rows = source_rows + (extra != nullptr);
  // A failed Dense_Row growth may leave individually valid rows with
  // differing widths. Repair each before Matrix::resize checks its invariant.
  for (dimension_type i = 0; i != tableau.num_rows(); ++i) {
    tableau[i].resize(context.num_columns());
  }
  tableau.resize(tableau.num_rows(), context.num_columns());
  while (tableau.num_rows() > requested_rows) {
    if (recycled_rows.size() == Matrix<Row>::max_num_rows()) {
      throw std::length_error("PIP compatibility row pool is too large");
    }
    recycled_rows.resize(recycled_rows.size() + 1);
    swap(recycled_rows.back(), tableau[tableau.num_rows() - 1]);
    tableau.remove_trailing_rows(1);
  }
  while (tableau.num_rows() < requested_rows) {
    add_zero_row(tableau);
  }
  for (dimension_type i = 0; i != source_rows; ++i) {
    copy_compatibility_row(tableau[i], context[i]);
  }
  if (extra != nullptr) {
    copy_compatibility_row(tableau[source_rows], *extra);
  }
  PPL_ASSERT(tableau.OK());
}

/*! @satisfies PPL-SPEC-001741 */
bool
PIP_Implementation::compatibility_check(const Matrix<PIP_Tree_Node::Row>& context,
                                        const PIP_Tree_Node::Row& row,
                                        Compatibility_Workspace& workspace) {
  workspace.load_context(context, &row);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  try {
    return compatibility_check(workspace.tableau, workspace);
  }
  catch (const Compatibility_Needs_Exact&) {
    return exact_compatibility_check(context, &row);
  }
#else
  return compatibility_check(workspace.tableau, workspace);
#endif
}

/* @satisfies PPL-SPEC-001741 */
bool
PIP_Tree_Node::compatibility_check(const Matrix<Row>& context, const Row& row) {
  PIP_Implementation::Compatibility_Workspace workspace;
  return PIP_Implementation::compatibility_check(context, row, workspace);
}

/* @satisfies PPL-SPEC-001741 */
bool
PIP_Tree_Node::compatibility_check(Matrix<Row>& s) {
  PIP_Implementation::Compatibility_Workspace workspace;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  // Preserve the admitted system for replay after a partial native pivot.
  Matrix<Row> working(s);
  try {
    return PIP_Implementation::compatibility_check(working, workspace);
  }
  catch (const Compatibility_Needs_Exact&) {
    return PIP_Implementation::exact_compatibility_check(s);
  }
#else
  return PIP_Implementation::compatibility_check(s, workspace);
#endif
}

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
namespace {
#if PPL_COEFFICIENT_BITS > 32
// The direct pivot's cumulative row multiplier divides its positive pivot
// coefficient P. For original row maximum R, pivot-column magnitude V and
// pivot-row maximum Q, products are bounded by V*P*Q and differences by
// R*P+V*Q. Prove these and the denominator bounds before modifying any row.
bool
compatibility_small_pivot(const Matrix<PIP_Tree_Node::Row>& rows,
                           const std::vector<Coefficient>& scaling,
                           const PIP_Tree_Node::Row& pivot,
                           Coefficient_traits::const_reference denominator,
                           dimension_type column) {
  // An operand of ceil(log2(n)) bits is at most 2^bits. Keep one signed
  // magnitude bit in reserve so the two-term bound is also representable.
  constexpr unsigned limit = PPL_COEFFICIENT_BITS - 2;
  const auto magnitude = [](Coefficient_traits::const_reference c) {
    const int64_t n = c.raw_value();
    return n < 0 ? uint64_t(0)-uint64_t(n) : uint64_t(n);
  };
  const auto bits = [](uint64_t n) -> unsigned {
    return n == 0 ? 0 : std::bit_width(n-1);
  };
  const unsigned p = bits(magnitude(pivot.get(column)));
  uint64_t q_value = 0;
  for (const auto& coefficient : pivot)
    q_value = std::max(q_value, magnitude(coefficient));
  const unsigned q = bits(q_value), d = bits(magnitude(denominator));
  for (dimension_type i = rows.num_rows(); i-- > 0; ) {
    const uint64_t value = magnitude(rows[i].get(column));
    if (value == 0) continue;
    const unsigned v = bits(value);
    if (v+p+q > limit || v+p+d > limit
        || bits(magnitude(scaling[i]))+p > limit) return false;
    uint64_t r_value = 0;
    for (const auto& coefficient : rows[i])
      r_value = std::max(r_value, magnitude(coefficient));
    if (std::max(bits(r_value)+p, v+q)+1 > limit) return false;
  }
  return true;
}
#endif

void
compatibility_pivot_row(PIP_Tree_Node::Row& row, Coefficient& scaling,
                        const PIP_Tree_Node::Row& pivot,
                        Coefficient_traits::const_reference pivot_denom,
                        dimension_type pj,
                        Coefficient_traits::const_reference pivot_value,
                        PIP_Implementation::Compatibility_Workspace& workspace) {
  const Coefficient row_pivot(row.get(pj));
  // An integer row and integral pivot ratio have no denominator to cancel.
  // Preserve an in-place sparse update for this common case.
  if (scaling == 1 && coefficient_is_divisible(row_pivot, pivot_value)) {
    PPL_DIRTY_TEMP_COEFFICIENT(ratio);
    exact_div_assign(ratio, row_pivot, pivot_value);
    Implementation::Exact_Arithmetic value;
    for (auto j = pivot.begin(), j_end = pivot.end(); j != j_end; ++j) {
      if (j.index() == pj || *j == 0) {
        continue;
      }
      Coefficient& target = row[j.index()];
      if constexpr (PPL_COEFFICIENT_BITS <= 32) {
        // Two bounded factors and one bounded addend fit an int64_t carrier.
        const int64_t result = int64_t(target.raw_value())
          - int64_t(ratio.raw_value()) * (*j).raw_value();
        assign_compatibility_value(target, result);
      }
      else {
        value.reset();
        value.add_product(ratio, *j);
        value.subtract_from(target, Coefficient_one());
        assign_compatibility_value(target, value);
      }
      WEIGHT_ADD(134);
    }
    if (pivot_value != pivot_denom) {
      value.reset();
      value.add_product(ratio, pivot_denom);
      assign_compatibility_value(row[pj], value);
      WEIGHT_ADD(97);
    }
    return;
  }

#if PPL_COEFFICIENT_BITS <= 32
  // A positive at-most-32-bit pivot times a bounded coefficient, minus
  // a second two-coefficient product, fits an int64_t working value.
  std::array<int64_t, 8> short_integers;
  std::array<dimension_type, 8> short_columns;
  std::span<int64_t> integers(short_integers);
  std::span<dimension_type> indices(short_columns);
  if (row.size() > short_integers.size()) {
    workspace.pivot_integers.resize(row.size());
    workspace.pivot_columns.resize(row.size());
    integers = workspace.pivot_integers;
    indices = workspace.pivot_columns;
  }
  dimension_type count = 0;
  auto left = row.begin(), left_end = row.end();
  auto right = pivot.begin(), right_end = pivot.end();
  const int64_t p = pivot_value.raw_value(), v = row_pivot.raw_value();
  int64_t denominator = int64_t(scaling.raw_value()) * p;
  uint64_t common = static_cast<uint64_t>(denominator);
  while (left != left_end || right != right_end) {
    const dimension_type index = right == right_end ? left.index()
      : left == left_end ? right.index() : std::min(left.index(), right.index());
    const int64_t a = left != left_end && left.index() == index
      ? (*left).raw_value() : 0;
    const int64_t b = right != right_end && right.index() == index
      ? (*right).raw_value() : 0;
    const int64_t value = index == pj ? v * pivot_denom.raw_value() : a*p-v*b;
    integers[count] = value;
    indices[count++] = index;
    if (common != 1) {
      const uint64_t magnitude = value < 0 ? uint64_t(0)-uint64_t(value)
                                           : uint64_t(value);
      common = std::gcd(common, magnitude);
    }
    if (left != left_end && left.index() == index) ++left;
    if (right != right_end && right.index() == index) ++right;
    WEIGHT_ADD(134);
  }
  const int64_t divisor = static_cast<int64_t>(common);
  if (divisor != 1) {
    denominator /= divisor;
    for (dimension_type k = 0; k < count; ++k) integers[k] /= divisor;
  }
  Coefficient new_scaling;
  assign_compatibility_value(new_scaling, denominator);
  auto position = row.begin();
  auto end = row.end();
  for (dimension_type k = 0; k < count; ++k) {
    PPL_ASSERT(position == end || position.index() >= indices[k]);
    if (position != end && position.index() == indices[k]) {
      assign_compatibility_value(*position, integers[k]);
      ++position;
    }
    else if (integers[k] != 0) {
      Coefficient value;
      assign_compatibility_value(value, integers[k]);
      position = row.insert(position, indices[k], value);
      ++position;
      // A tree insertion may relocate every iterator, including its end.
      end = row.end();
    }
  }
  scaling.raw_value() = new_scaling.raw_value();
#else
  auto& values = workspace.pivot_values;
  auto& indices = workspace.pivot_columns;
  values.clear();
  indices.clear();
  auto left = row.begin(), left_end = row.end();
  auto right = pivot.begin(), right_end = pivot.end();
  while (left != left_end || right != right_end) {
    const dimension_type index = right == right_end
      ? left.index() : left == left_end
        ? right.index() : std::min(left.index(), right.index());
    const Coefficient a(left != left_end && left.index() == index
                          ? *left : Coefficient_zero());
    const Coefficient b(right != right_end && right.index() == index
                          ? *right : Coefficient_zero());
    values.emplace_back();
    auto& value = values.back();
    if (index == pj) {
      value.add_product(row_pivot, pivot_denom);
    }
    else {
      value.add_product(row_pivot, b);
      value.subtract_from(a, pivot_value);
    }
    indices.push_back(index);
    if (left != left_end && left.index() == index) {
      ++left;
    }
    if (right != right_end && right.index() == index) {
      ++right;
    }
    WEIGHT_ADD(134);
  }
  Implementation::Exact_Arithmetic denominator;
  denominator.add_product(scaling, pivot_value);
  const bool small = denominator.is_small()
    && std::all_of(values.begin(), values.end(),
                    [](const auto& value) { return value.is_small(); });
  if (small) {
    uint64_t common = static_cast<uint64_t>(denominator.small_value());
    for (const auto& value : values) {
      const int64_t v = value.small_value();
      const uint64_t magnitude = v < 0 ? uint64_t(0)-uint64_t(v) : uint64_t(v);
      common = std::gcd(common, magnitude);
      if (common == 1) {
        break;
      }
    }
    // common divides the positive, representable int64_t denominator.
    const int64_t divisor = static_cast<int64_t>(common);
    if (divisor != 1) {
      denominator.divide_exact_integer(divisor);
      for (auto& value : values) {
        value.divide_exact_integer(divisor);
      }
    }
  }
  else {
    PPL_DIRTY_TEMP(mpz_class, common);
    PPL_DIRTY_TEMP(mpz_class, value);
    denominator.export_to(common);
    for (const auto& entry : values) {
      entry.export_to(value);
      mpz_gcd(common.get_mpz_t(), common.get_mpz_t(), value.get_mpz_t());
      if (common == 1) {
        break;
      }
    }
    if (common != 1) {
      denominator.divide_exact_unbounded(common);
      for (auto& entry : values) {
        entry.divide_exact_unbounded(common);
      }
    }
  }
  Coefficient new_scaling;
  assign_compatibility_value(new_scaling, denominator);
  auto position = row.begin();
  auto end = row.end();
  for (dimension_type k = 0; k < values.size(); ++k) {
    PPL_ASSERT(position == end || position.index() >= indices[k]);
    if (position != end && position.index() == indices[k]) {
      assign_compatibility_value(*position, values[k]);
      ++position;
    }
    else if (values[k].sign() != 0) {
      Coefficient value;
      assign_compatibility_value(value, values[k]);
      position = row.insert(position, indices[k], value);
      ++position;
      end = row.end();
    }
  }
  scaling = new_scaling;
#endif
}
} // namespace
#endif

/*! @satisfies PPL-SPEC-001741 */
bool
PIP_Implementation::compatibility_check(Matrix<PIP_Tree_Node::Row>& s,
                                        Compatibility_Workspace& workspace) {
  typedef PIP_Tree_Node::Row Row;
  PPL_ASSERT(s.OK());
  // Note: num_rows may increase.
  dimension_type num_rows = s.num_rows();
  const dimension_type num_columns = s.num_columns();
  const dimension_type num_vars = num_columns - 1;

  auto& scaling = workspace.scaling;
  scaling.assign(num_rows, Coefficient(1));
  auto& basis = workspace.basis;
  basis.clear();
  basis.reserve(num_vars + num_rows);
  auto& mapping = workspace.mapping;
  mapping.clear();
  mapping.reserve(num_vars + num_rows);
  auto& var_row = workspace.var_row;
  var_row.clear();
  var_row.reserve(num_rows);
  auto& var_column = workspace.var_column;
  var_column.clear();
  var_column.reserve(num_columns);

  // Column 0 is the constant term, not a variable
  var_column.push_back(not_a_dimension());
  for (dimension_type j = 1; j <= num_vars; ++j) {
    basis.push_back(true);
    mapping.push_back(j);
    var_column.push_back(j - 1);
  }
  for (dimension_type i = 0; i < num_rows; ++i) {
    basis.push_back(false);
    mapping.push_back(i);
    var_row.push_back(i + num_vars);
  }

  // Scaling factor (i.e., denominator) for pivot coefficients.
  PPL_DIRTY_TEMP_COEFFICIENT(pivot_denom);
  // Allocate once and for all: short life temporaries.
#if (!defined(PPL_CHECKED_INTEGERS) && !defined(PPL_NATIVE_INTEGERS)) || PPL_COEFFICIENT_BITS > 32
  PPL_DIRTY_TEMP_COEFFICIENT(product);
  PPL_DIRTY_TEMP_COEFFICIENT(gcd);
  PPL_DIRTY_TEMP_COEFFICIENT(scale_factor);
#endif

  // Perform simplex pivots on the context
  // until we find an empty solution or an optimum.
  while (true) {
    // Check if the client has requested abandoning all expensive
    // computations. If so, the exception specified by the client
    // is thrown now.
    maybe_abandon();

    // pi is the pivot's row index.
    dimension_type pi = num_rows;
    // pj is the pivot's column index.
    dimension_type pj = 0;

    const bool found_positive_pivot_candidate
      = compatibility_check_find_pivot(s, mapping, basis, pi, pj);

    if (!found_positive_pivot_candidate) {
      return false;
    }

    if (pj == 0) {
      // No negative RHS: fractional optimum found.
      // If it is integer, then the test is successful.
      // Otherwise, generate a new cut.
      bool all_integer_vars = true;
      // NOTE: iterating downwards would be correct, but it would change
      // the ordering of cut generation.
      WEIGHT_BEGIN();
      for (dimension_type i = 0; i < num_vars; ++i) {
        if (basis[i]) {
          // Basic variable = 0, hence integer.
          continue;
        }
        // Not a basic variable.
        WEIGHT_ADD(70);
        const dimension_type mi = mapping[i];
        Coefficient_traits::const_reference denom = scaling[mi];
        if (coefficient_is_divisible(s[mi].get(dimension_type{0}), denom)) {
          continue;
        }
        // Here constant term is not integer.
        all_integer_vars = false;
        // Generate a new cut.
        var_row.push_back(mapping.size());
        basis.push_back(false);
        mapping.push_back(num_rows);
        workspace.add_zero_row(s);
        Row& cut = s[num_rows];
        ++num_rows;
        const Row& s_mi = s[mi];
        copy_compatibility_row(cut, s_mi);
        for (auto& coefficient : cut) {
          WEIGHT_ADD(32);
          pos_rem_assign(coefficient, coefficient, denom);
        }
        cut[0] -= denom;
        scaling.push_back(denom);
      }
      // Check if an integer solution was found.
      if (all_integer_vars) {
        return true;
      }
      else {
        continue;
      }
    }

    // Here we have a positive s[pi][pj] pivot.

    // Narrow working pivots already store primitive rational rows. Initial
    // denominators are one, and taking cut residues preserves the gcd with
    // the denominator, so that path needs no second normalization pass.
#if (!defined(PPL_CHECKED_INTEGERS) && !defined(PPL_NATIVE_INTEGERS)) || PPL_COEFFICIENT_BITS > 32
    for (dimension_type i = num_rows; i-- > 0; ) {
      row_normalize(s[i], scaling[i]);
    }
#endif

    // Update basis.
    {
      const dimension_type var_pi = var_row[pi];
      const dimension_type var_pj = var_column[pj];
      var_row[pi] = var_pj;
      var_column[pj] = var_pi;
      basis[var_pi] = true;
      basis[var_pj] = false;
      mapping[var_pi] = pj;
      mapping[var_pj] = pi;
    }

    // Reuse an owned identity-row slot instead of appending and destroying
    // a matrix row on every pivot. Its previous entries become stored zeroes.
    Row& pivot = workspace.pivot;
    zero_compatibility_row(pivot, num_columns);
    pivot[pj] = 1;

    // Swap identity row with the pivot row previously found.
    using std::swap;
    swap(pivot, s[pi]);
    // Save original pivot scaling factor in a temporary,
    // then reset scaling factor for identity row.
    pivot_denom = scaling[pi];
    scaling[pi] = 1;

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
    // Compute an entire rational row before normalization and admission:
    // N_j = r_j*p_pj-r_pj*p_j, N_pj = r_pj*pivot_denom,
    // D = old_denom*p_pj. Divide every numerator and D by their common gcd.
    // The committed row is primitive; no temporary row scale is stored.
#if PPL_COEFFICIENT_BITS > 32
    if (!compatibility_small_pivot(s, scaling, pivot, pivot_denom, pj))
#endif
    {
      Coefficient_traits::const_reference pivot_value = pivot.get(pj);
      for (dimension_type i = num_rows; i-- > 0; ) {
        if (s[i].get(pj) == 0) {
          continue;
        }
        compatibility_pivot_row(s[i], scaling[i], pivot, pivot_denom,
                                 pj, pivot_value, workspace);
      }
    }
#if PPL_COEFFICIENT_BITS > 32
    else
#endif
#endif
#if (!defined(PPL_CHECKED_INTEGERS) && !defined(PPL_NATIVE_INTEGERS)) || PPL_COEFFICIENT_BITS > 32
    {
      // Perform a pivot operation on the matrix.
      Coefficient_traits::const_reference pivot_pj = pivot.get(pj);
      {
        for (Row::const_iterator
               j = pivot.begin(), j_end = pivot.end(); j != j_end; ++j) {
          if (j.index() == pj) {
            continue;
          }
          Coefficient_traits::const_reference pivot_j = *j;
          // Do nothing if the j-th pivot element is zero.
          if (pivot_j == 0) {
            continue;
          }

          WEIGHT_BEGIN();
          for (dimension_type i = num_rows; i-- > 0; ) {
            Row& s_i = s[i];
            Coefficient_traits::const_reference s_i_pj = s_i.get(pj);
            if (s_i_pj == 0) {
              continue;
            }
            product = s_i_pj * pivot_j;
            if (!coefficient_is_divisible(product, pivot_pj)) {
              WEIGHT_ADD(103);
              // Must scale row s_i to stay in integer case.
              gcd_assign(gcd, product, pivot_pj);
              exact_div_assign(scale_factor, pivot_pj, gcd);
              for (auto& coefficient : s_i) {
                WEIGHT_ADD(30);
                coefficient *= scale_factor;
              }
              product *= scale_factor;
              scaling[i] *= scale_factor;
            }
            PPL_ASSERT(product % pivot_pj == 0);
            exact_div_assign(product, product, pivot_pj);
            s_i[j.index()] -= product;
            WEIGHT_ADD(134);
          }
        }
      }
      // Update column only if pivot coordinate != 1.
      if (pivot_pj != pivot_denom) {
        WEIGHT_BEGIN();
        for (dimension_type i = num_rows; i-- > 0; ) {
          Row& s_i = s[i];
          if (s_i.get(pj) == 0) {
            continue;
          }
          Coefficient& s_i_pj = s_i[pj];
          product = s_i_pj * pivot_denom;
          if (!coefficient_is_divisible(product, pivot_pj)) {
            WEIGHT_ADD(98);
            // As above, perform row scaling.
            gcd_assign(gcd, product, pivot_pj);
            exact_div_assign(scale_factor, pivot_pj, gcd);
            for (auto& coefficient : s_i) {
              WEIGHT_ADD(26);
              coefficient *= scale_factor;
            }
            product *= scale_factor;
            scaling[i] *= scale_factor;
          }
          PPL_ASSERT(product % pivot_pj == 0);
          exact_div_assign(s_i_pj, product, pivot_pj);
          WEIGHT_ADD(97);
        }
      }
    }
#endif
    // The old pivot row remains owned by workspace until the next pivot.
    // The working matrix has retained its logical size throughout.
  }

  // This point should be unreachable.
  PPL_UNREACHABLE;
}

/* @satisfies PPL-SPEC-001489 */
void
PIP_Solution_Node
::update_tableau(const PIP_Problem& pip,
                 const dimension_type external_space_dim,
                 const dimension_type first_pending_constraint,
                 const Constraint_Sequence& input_cs,
                 const Variables_Set& parameters) {

  // With a pristine tableau the original variables form the identity
  // basis and denom is one, including when ordinary parameters are present.
  // Transformed, incremental and big-parameter rows keep their existing path.
  const bool initial_identity_tableau
    = pip.big_parameter_dimension == not_a_dimension()
      && pip.internal_space_dim == 0 && first_pending_constraint == 0
      && tableau.s.num_rows() == 0 && tableau.t.num_rows() == 0
      && tableau.s.num_columns() == 0 && tableau.t.num_columns() <= 1
      && basis.empty() && mapping.empty()
      && var_row.empty() && var_column.empty()
      && big_dimension == not_a_dimension()
      && special_equality_row == 0 && artificial_parameters.empty()
      && tableau.denominator() == 1;
  const bool initial_ordinary_tableau
    = initial_identity_tableau && parameters.empty();

#ifdef PPL_GMP_INTEGERS
  // Borrow once, and only on the admitted fresh path. In particular, a new
  // cache allocation can fail before any tableau or mapping is changed here.
  std::optional<Dirty_Temp<Coefficient>> integer_row_temp;
  if (initial_identity_tableau) {
    integer_row_temp.emplace();
  }
  Coefficient* const integer_row_gcd
    = integer_row_temp ? &integer_row_temp->item() : nullptr;
#endif

  if (external_space_dim > pip.internal_space_dim) {
    shift_artificial_dimensions(constraints_, artificial_parameters,
                                pip.internal_space_dim,
                                external_space_dim
                                - pip.internal_space_dim);
  }

  // Make sure a parameter column exists, for the inhomogeneous term.
  if (tableau.t.num_columns() == 0) {
    tableau.t.add_zero_columns(1);
  }

  // NOTE: here 'params' stands for problem (i.e., non artificial) parameters.
  const dimension_type old_num_vars = tableau.s.num_columns();
  const dimension_type old_num_params
    = pip.internal_space_dim - old_num_vars;
  const dimension_type num_added_dims
    = pip.external_space_dim - pip.internal_space_dim;
  const dimension_type new_num_params = parameters.size();
  const dimension_type num_added_params = new_num_params - old_num_params;
  const dimension_type num_added_vars = num_added_dims - num_added_params;

  // Resize the two tableau matrices.
  if (num_added_vars > 0) {
    tableau.s.add_zero_columns(num_added_vars);
  }

  if (num_added_params > 0) {
    tableau.t.add_zero_columns(num_added_params, old_num_params + 1);
  }

  dimension_type new_var_column = old_num_vars;
  const dimension_type initial_space_dim = old_num_vars + old_num_params;
  for (dimension_type i = initial_space_dim; i < external_space_dim; ++i) {
    if (parameters.count(i) == 0) {
      // A new problem variable.
      if (tableau.s.num_rows() == 0) {
        // No rows have been added yet
        basis.push_back(true);
        mapping.push_back(new_var_column);
      }
      else {
        /*
          Need to insert the original variable id
          before the slack variable id's to respect variable ordering.
        */
        (void) basis.insert(nth_iter(basis, new_var_column), true);
        (void) mapping.insert(nth_iter(mapping, new_var_column), new_var_column);
        // Update variable id's of slack variables.
        for (dimension_type j = var_row.size(); j-- > 0; ) {
          if (var_row[j] >= new_var_column) {
            ++var_row[j];
          }
        }
        for (dimension_type j = var_column.size(); j-- > 0; ) {
          if (var_column[j] >= new_var_column) {
            ++var_column[j];
          }
        }
        if (special_equality_row > 0) {
          ++special_equality_row;
        }
      }
      var_column.push_back(new_var_column);
      ++new_var_column;
    }
  }

  if ((big_dimension == not_a_dimension())
      && (pip.big_parameter_dimension != not_a_dimension())) {
    // Compute the column number of big parameter in tableau.t matrix.
    const Variables_Set::const_iterator pos
      = parameters.find(pip.big_parameter_dimension);
    big_dimension = 1U
      + static_cast<dimension_type>(std::distance(parameters.begin(), pos));
  }

  Coefficient_traits::const_reference denom = tableau.denominator();

  for (const Constraint& constraint :
       std::ranges::subrange(nth_iter(input_cs, first_pending_constraint),
                             input_cs.end())) {
#ifdef PPL_GMP_INTEGERS
    if (integer_row_gcd != nullptr) {
      *integer_row_gcd = 0;
    }
#endif
    // (Tentatively) Add new rows to s and t matrices.
    // These will be removed at the end if they turn out to be useless.
    const dimension_type row_id = tableau.s.num_rows();
    tableau.s.add_zero_rows(1);
    tableau.t.add_zero_rows(1);
    Row& v_row = tableau.s[row_id];
    Row& p_row = tableau.t[row_id];

    {
      dimension_type p_index = 1;
      dimension_type v_index = 0;
      // Setting the inhomogeneous term.
      if (constraint.inhomogeneous_term() != 0) {
        Coefficient& p_row0 = p_row[0];
        p_row0 = constraint.inhomogeneous_term();
        if (constraint.is_strict_inequality()) {
          // Transform (expr > 0) into (expr - 1 >= 0).
          --p_row0;
        }
        p_row0 *= denom;
      }
      else {
        if (constraint.is_strict_inequality()) {
          // Transform (expr > 0) into (expr - 1 >= 0).
          neg_assign(p_row[0], denom);
        }
      }
      WEIGHT_BEGIN();
      dimension_type last_dim = 0;
      const Constraint::expr_type e = constraint.expression();
      if (initial_ordinary_tableau) {
        Row::iterator hint = v_row.end();
        for (auto i = e.begin(),
               i_end = e.end(); i != i_end; ++i) {
          // Each original variable occurs once in the expression. In a
          // fresh row assignment equals adding its coefficient times one.
          WEIGHT_ADD(140);
          hint = v_row.insert(hint, i.variable().id(), *i);
#ifdef PPL_GMP_INTEGERS
          if ((integer_row_gcd != nullptr) && (*integer_row_gcd != 1)) {
            gcd_assign(*integer_row_gcd, *integer_row_gcd, *i);
            WEIGHT_ADD(24);
          }
#endif
        }
      }
      else {
        Constraint::expr_type::const_iterator i = e.begin();
        for (const auto i_end = e.end();
             i != i_end; ++i) {
          const dimension_type dim = i.variable().space_dimension();
          if (dim != (last_dim + 1)) {
            // We have skipped some zero coefficients.
            // Update p_index and v_index accordingly.
            const dimension_type n
              = static_cast<dimension_type>(
                  std::distance(parameters.lower_bound(last_dim),
                                parameters.lower_bound(dim - 1)));
            const dimension_type num_skipped = dim - last_dim - 1;
            p_index += n;
            v_index += (num_skipped - n);
          }
          PPL_ASSERT(p_index + v_index == i.variable().id() + 1);
          const bool is_parameter = (1 == parameters.count(dim - 1));
          Coefficient_traits::const_reference coeff_i = *i;
#ifdef PPL_GMP_INTEGERS
          // All original unknown AND ordinary parameter coefficients are
          // integral. The constant is deliberately excluded from this gcd.
          if ((integer_row_gcd != nullptr) && (*integer_row_gcd != 1)) {
            gcd_assign(*integer_row_gcd, *integer_row_gcd, coeff_i);
            WEIGHT_ADD(24);
          }
#endif

          WEIGHT_ADD(140);
          if (is_parameter) {
            add_mul_assign(p_row[p_index], coeff_i, denom);
            ++p_index;
          }
          else {
            const dimension_type mv = mapping[v_index];
            if (basis[v_index]) {
              // Basic variable: add coeff_i * x_i
              add_mul_assign(v_row[mv], coeff_i, denom);
            }
            else {
              // Non-basic variable: add coeff_i * row_i
              add_mul_assign_row(v_row, coeff_i, tableau.s[mv]);
              add_mul_assign_row(p_row, coeff_i, tableau.t[mv]);
            }
            ++v_index;
          }

          last_dim = dim;
        }
      }
    }

    if (row_sign(v_row, not_a_dimension()) == ZERO) {
      // Parametric-only constraints have already been inserted in
      // initial context, so no need to insert them in the tableau.
      tableau.s.remove_trailing_rows(1);
      tableau.t.remove_trailing_rows(1);
    }
    else {
#ifdef PPL_GMP_INTEGERS
      if ((integer_row_gcd != nullptr) && (*integer_row_gcd > 1)
          && (!constraint.is_equality()
              || coefficient_is_divisible(p_row.get(dimension_type{0}),
                                          *integer_row_gcd))) {
        // For original integer coordinates, a*z+b >= 0 is equivalent to
        // (a/g)*z+floor(b/g) >= 0. Strict rows already have b replaced by
        // b-1 above. These are private copied rows, not real Constraints.
        // An equality reaches this block only when its constant is
        // divisible by g; otherwise it keeps the original solver path.
        WEIGHT_BEGIN();
        for (auto& coefficient : v_row) {
          exact_div_assign(coefficient, coefficient, *integer_row_gcd);
          WEIGHT_ADD(22);
        }
        for (auto i = p_row.begin(), end = p_row.end();
             i != end; ++i) {
          if (i.index() == 0) {
            // GMP floor division handles negative constants correctly.
            Coefficient& constant = *i;
            mpz_fdiv_q(constant.get_mpz_t(), constant.get_mpz_t(),
                       integer_row_gcd->get_mpz_t());
          }
          else {
            exact_div_assign(*i, *i, *integer_row_gcd);
          }
          WEIGHT_ADD(22);
        }
      }
#endif
      const dimension_type var_id = mapping.size();
      sign.push_back(row_sign(p_row, big_dimension));
      basis.push_back(false);
      mapping.push_back(row_id);
      var_row.push_back(var_id);
      if (constraint.is_equality()) {
        // Handle equality constraints.
        // After having added the f_i(x,p) >= 0 constraint,
        // we must add -f_i(x,p) to the special equality row.
        if ((special_equality_row == 0) || basis[special_equality_row]) {
          // Start a new aggregate if none exists or the old one is basic.
          // The old equalities remain in the tableau; adding -f_i >= 0
          // together with f_i >= 0 enforces the new equality exactly.
          // Reusing a basic aggregate would be an optional optimization.
          tableau.s.add_zero_rows(1);
          tableau.t.add_zero_rows(1);
          // NOTE: addition of rows invalidates references v_row and p_row
          // due to possible matrix reallocations: recompute them.
          neg_assign_row(tableau.s[1 + row_id], tableau.s[row_id]);
          neg_assign_row(tableau.t[1 + row_id], tableau.t[row_id]);
          sign.push_back(row_sign(tableau.t[1 + row_id], big_dimension));
          special_equality_row = mapping.size();
          basis.push_back(false);
          mapping.push_back(1 + row_id);
          var_row.push_back(1 + var_id);
        }
        else {
          // The special constraint already exists and is nonbasic.
          const dimension_type m_eq = mapping[special_equality_row];
          sub_assign(tableau.s[m_eq], v_row);
          sub_assign(tableau.t[m_eq], p_row);
          sign[m_eq] = row_sign(tableau.t[m_eq], big_dimension);
        }
      }
    }
  }
  PPL_ASSERT(OK());
}

PIP_Tree_Node*
PIP_Solution_Node::solve(const PIP_Problem& pip,
                         const bool check_feasible_context,
                         const Matrix<Row>& context,
                         const Variables_Set& params,
                         dimension_type space_dim,
                         const int indent_level) & {
  PPL_ASSERT(indent_level >= 0);
#ifdef NOISY_PIP_TREE_STRUCTURE
  indent_and_print(std::cerr, indent_level, "=== SOLVING NODE\n");
#else
  PPL_USED(indent_level);
#endif
  // Reset current solution as invalid.
  solution_valid = false;

  // Each recursive solve owns a distinct frame-local workspace. Repeated
  // compatibility queries here can reuse it without aliasing the live context.
  PIP_Implementation::Compatibility_Workspace compatibility_workspace;
  Matrix<Row> ctx(context);
  Variables_Set all_params(params);
  const dimension_type num_art_params = artificial_parameters.size();
  add_artificial_parameters(ctx, all_params, space_dim, num_art_params);
  merge_assign(ctx, constraints_, all_params);

  // If needed, (re-)check feasibility of context.
  if (check_feasible_context) {
    Matrix<Row> ctx_copy(ctx);
    if (!compatibility_check(ctx_copy)) {
      delete this;
      return nullptr;
    }
  }

  const dimension_type not_a_dim = not_a_dimension();

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  // A frame-local upper bound covers ordinary pivots and generated cuts.
  // Scale it with the matrices, divide it at common normalization, observe
  // modified entries, and admit cut residues bounded by the denominator.
  // Other iteration paths invalidate it.
  uint64_t magnitude_bound = 0;
  bool bound_valid = false;
  bool carry_bound = false;
  const auto observe_bound = [&](Coefficient_traits::const_reference value) {
    magnitude_bound = std::max(magnitude_bound,
                               pivot_coefficient_magnitude(value));
  };
  const auto scale_bound = [&](Coefficient_traits::const_reference factor) {
    constexpr uint64_t limit
      = uint64_t(1) << (PPL_COEFFICIENT_BITS - 1);
    uint64_t product;
    if constexpr (PPL_COEFFICIENT_BITS <= 32) {
      product = magnitude_bound * uint64_t(factor.raw_value());
      magnitude_bound = std::min(product, limit);
    }
    else {
      magnitude_bound = Checked::Integer_Overflow::mul(
        magnitude_bound, uint64_t(factor.raw_value()), product)
        ? limit : std::min(product, limit);
    }
  };
#endif

  // Main loop of the simplex algorithm.
 next_iteration:
  while (true) {
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
    if (!carry_bound) bound_valid = false;
    carry_bound = false;
#endif
    // Check if the client has requested abandoning all expensive
    // computations. If so, the exception specified by the client
    // is thrown now.
    maybe_abandon();

    PPL_ASSERT(OK());

    const dimension_type num_rows = tableau.t.num_rows();
    const dimension_type num_vars = tableau.s.num_columns();
    const dimension_type num_params = tableau.t.num_columns();
    Coefficient_traits::const_reference tableau_denom = tableau.denominator();

#ifdef VERY_NOISY_PIP
    tableau.ascii_dump(std::cerr);
    std::cerr << "context ";
    ctx.ascii_dump(std::cerr);
#endif // #ifdef VERY_NOISY_PIP

    // (Re-) Compute parameter row signs.
    // While at it, keep track of the first parameter rows
    // having negative and mixed sign.
    dimension_type first_negative = not_a_dim;
    dimension_type first_mixed = not_a_dim;
    for (dimension_type i = 0; i < num_rows; ++i) {
      Row_Sign& sign_i = sign[i];
      if ((sign_i == UNKNOWN) || (sign_i == MIXED)) {
        sign_i = row_sign(tableau.t[i], big_dimension);
      }

      if ((sign_i == NEGATIVE) && (first_negative == not_a_dim)) {
        first_negative = i;
      }
      else if ((sign_i == MIXED) && (first_mixed == not_a_dim)) {
        first_mixed = i;
      }
      else {
        // This row supplies no as-yet-unrecorded negative or mixed candidate.
      }
    }

    // If no negative parameter row was found, try to refine the sign of
    // mixed rows using compatibility checks with the current context.
    if ((first_negative == not_a_dim) && (first_mixed != not_a_dim)) {
      for (dimension_type i = first_mixed; i < num_rows; ++i) {
        // Consider mixed sign parameter rows only.
        if (sign[i] != MIXED) {
          continue;
        }
        const Row& t_i = tableau.t[i];
        Row_Sign new_sign = ZERO;
        // Check compatibility for constraint t_i(z) >= 0.
        if (PIP_Implementation::compatibility_check(ctx, t_i,
                                               compatibility_workspace)) {
          new_sign = POSITIVE;
        }
        // Check compatibility for constraint t_i(z) < 0,
        // i.e., -t_i(z) - 1 >= 0.
        Row t_i_complement(num_params);
        complement_assign(t_i_complement, t_i, tableau_denom);
        if (PIP_Implementation::compatibility_check(ctx, t_i_complement,
                                               compatibility_workspace)) {
          new_sign = (new_sign == POSITIVE) ? MIXED : NEGATIVE;
        }
        // Update sign for parameter row i.
        sign[i] = new_sign;
        // Maybe update first_negative and first_mixed.
        if ((new_sign == NEGATIVE) && (first_negative == not_a_dim)) {
          first_negative = i;
          if (i == first_mixed) {
            first_mixed = not_a_dim;
          }
          if (pip.control_parameters[PIP_Problem::PIVOT_ROW_STRATEGY]
              == PIP_Problem::PIVOT_ROW_STRATEGY_FIRST) {
            // Later rows cannot change the first eligible pivot row.
            // Leave their signs conservative until the next iteration.
            break;
          }
        }
        else if (new_sign == MIXED) {
          if (first_mixed == not_a_dim) {
            first_mixed = i;
          }
        }
        else if (i == first_mixed) {
          first_mixed = not_a_dim;
        }
        else {
          // The row is not the recorded mixed candidate, so its new sign needs no index update.
        }
      }
    }

    // If there still is no negative parameter row and a mixed sign
    // parameter row (first_mixed) such that:
    //  - it has at least one positive variable coefficient;
    //  - constraint t_i(z) > 0 is not compatible with the context;
    // then this parameter row can be considered negative.
    if ((first_negative == not_a_dim) && (first_mixed != not_a_dim)) {
      WEIGHT_BEGIN();
      for (dimension_type i = first_mixed; i < num_rows; ++i) {
        // Consider mixed sign parameter rows only.
        if (sign[i] != MIXED) {
          continue;
        }
        // Check for a positive variable coefficient.
        const Row& s_i = tableau.s[i];
        bool has_positive = false;
        {
          for (auto j = s_i.begin(), j_end = s_i.end();
               j != j_end; ++j) {
            if (*j > 0) {
              has_positive = true;
              break;
            }
          }
        }
        if (!has_positive) {
          continue;
        }
        // Check compatibility of constraint t_i(z) > 0.
        Row row(tableau.t[i]);
        PPL_DIRTY_TEMP_COEFFICIENT(mod);
        Coefficient& row0 = row[0];
        pos_rem_assign(mod, row0, tableau_denom);
        row0 -= (mod == 0) ? tableau_denom : mod;
        WEIGHT_ADD(210);
        const bool compatible = PIP_Implementation::compatibility_check(ctx, row,
                                               compatibility_workspace);
        // Maybe update sign (and first_* indices).
        if (compatible) {
          // Sign is still mixed.
          if (first_mixed == not_a_dim) {
            first_mixed = i;
          }
        }
        else {
          // Sign becomes negative (i.e., no longer mixed).
          sign[i] = NEGATIVE;
          if (first_negative == not_a_dim) {
            first_negative = i;
          }
          if (first_mixed == i) {
            first_mixed = not_a_dim;
          }
          if (pip.control_parameters[PIP_Problem::PIVOT_ROW_STRATEGY]
              == PIP_Problem::PIVOT_ROW_STRATEGY_FIRST) {
            // The nonpositive row has a positive pivot coefficient.
            // Its zero face is handled by the existing pivot path.
            break;
          }
        }
      }
    }

#ifdef VERY_NOISY_PIP
    std::cerr << "sign =";
    for (auto& row_sign : sign)
      std::cerr << " " << "?0+-*"[row_sign];
    std::cerr << std::endl;
#endif // #ifdef VERY_NOISY_PIP

    // If we have found a negative parameter row, then
    // either the problem is unfeasible, or a pivoting step is required.
    if (first_negative != not_a_dim) {

      // Search for the best pivot row.
      dimension_type pi = not_a_dim;
      dimension_type pj = not_a_dim;
      for (dimension_type i = first_negative; i < num_rows; ++i) {
        if (sign[i] != NEGATIVE) {
          continue;
        }
        dimension_type j{};
        if (!find_lexico_minimal_column(tableau.s, mapping, basis,
                                        tableau.s[i], dimension_type{0}, j)) {
          // A nonpositive parameter row can vanish on a zero face.
          // Preserve that face unless a big parameter fixes a strict sign.
          const Row& t_i = tableau.t[i];
          if (((big_dimension == not_a_dim) || (t_i.get(big_dimension) == 0))
              && PIP_Implementation::compatibility_check(ctx, t_i,
                                               compatibility_workspace)) {
            ctx.add_row(t_i);
            add_constraint(t_i, all_params);
            sign[i] = POSITIVE;
            goto next_iteration;
          }
          // No positive pivot and no feasible zero face.
#ifdef NOISY_PIP_TREE_STRUCTURE
          indent_and_print(std::cerr, indent_level,
                           "No positive pivot: Solution = _|_\n");
#endif // #ifdef NOISY_PIP_TREE_STRUCTURE
          delete this;
          return nullptr;
        }
        if ((pj == not_a_dim)
            || tableau.is_better_pivot(mapping, basis, i, j, pi, pj)) {
          // Update pivot indices.
          pi = i;
          pj = j;
          if (pip.control_parameters[PIP_Problem::PIVOT_ROW_STRATEGY]
              == PIP_Problem::PIVOT_ROW_STRATEGY_FIRST) {
            // Stop at first valid row.
            break;
          }
        }
      }

#ifdef VERY_NOISY_PIP
      std::cerr << "Pivot (pi, pj) = (" << pi << ", " << pj << ")\n";
#endif // #ifdef VERY_NOISY_PIP

      // Normalize the tableau before pivoting.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
      const Coefficient previous_denominator(tableau.denom);
#endif
      tableau.normalize();
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
      if (bound_valid && previous_denominator != tableau.denom) {
        const uint64_t factor = uint64_t(previous_denominator.raw_value())
                                  / uint64_t(tableau.denom.raw_value());
        // Every actual magnitude is an exact multiple of this factor.
        magnitude_bound /= factor;
      }
#endif

      // Perform pivot operation.

      // Update basis.
      {
        const dimension_type var_pi = var_row[pi];
        const dimension_type var_pj = var_column[pj];
        var_row[pi] = var_pj;
        var_column[pj] = var_pi;
        basis[var_pi] = true;
        basis[var_pj] = false;
        mapping[var_pi] = pj;
        mapping[var_pj] = pi;
      }

      PPL_DIRTY_TEMP_COEFFICIENT(product);
      PPL_DIRTY_TEMP_COEFFICIENT(gcd);
      PPL_DIRTY_TEMP_COEFFICIENT(scale_factor);

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
      // Own correctly sized empty pivot rows directly. Matrix growth and
      // removal are unnecessary for their allocation and shape invariants.
      Row s_pivot(tableau.s.num_columns());
      Row t_pivot(tableau.t.num_columns());
#else
      // Creating identity rows corresponding to basic variable pj:
      // 1. add them to tableau so as to have proper size and capacity;
      tableau.s.add_zero_rows(1);
      tableau.t.add_zero_rows(1);
      // 2. swap the rows just added with empty ones.
      Row s_pivot(dimension_type{0});
      Row t_pivot(dimension_type{0});
      swap(s_pivot, tableau.s[num_rows]);
      swap(t_pivot, tableau.t[num_rows]);
      // 3. drop rows previously added at end of tableau.
      tableau.s.remove_trailing_rows(1);
      tableau.t.remove_trailing_rows(1);

#endif

      // Save current pivot denominator.
      PPL_DIRTY_TEMP_COEFFICIENT(pivot_denom);
      pivot_denom = tableau.denominator();
      // Let the (scaled) pivot coordinate be 1.
      s_pivot[pj] = pivot_denom;

      // Swap identity row with the pivot row previously found.
      s_pivot.m_swap(tableau.s[pi]);
      t_pivot.m_swap(tableau.t[pi]);
      sign[pi] = ZERO;

      PPL_DIRTY_TEMP_COEFFICIENT(s_pivot_pj);
      s_pivot_pj = s_pivot.get(pj);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
      // A unit pivot needs neither divisibility tests nor exact quotients.
      const bool unit_pivot = s_pivot_pj == 1;
#endif

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
      if (!tableau_pivot_fits(tableau.s, tableau.t, s_pivot, t_pivot,
                              pivot_denom, pj, magnitude_bound,
                              bound_valid)) {
        using Value = std::conditional_t<(PPL_COEFFICIENT_BITS <= 32),
                                          int64_t,
                                          Implementation::Exact_Arithmetic>;
        pivot_tableau_exact<Value>(tableau.s, tableau.t, tableau.denom,
                              s_pivot, t_pivot, pj);
        bound_valid = false;
        // Positive common scaling does not change the sign of a pivot
        // product. Retain the same conservative contextual sign updates.
        for (dimension_type i = 0; i < num_rows; ++i) {
          const int v = sgn(tableau.s[i].get(pj));
          if (v == 0) continue;
          for (auto& coefficient : t_pivot) {
            const int product_sign = v * sgn(coefficient);
            if (product_sign == 0) continue;
            switch (sign[i]) {
            case ZERO:
              sign[i] = product_sign > 0 ? NEGATIVE : POSITIVE;
              break;
            case POSITIVE:
              if (product_sign > 0) sign[i] = MIXED;
              break;
            case NEGATIVE:
              if (product_sign < 0) sign[i] = MIXED;
              break;
            default:
              break;
            }
          }
        }
      }
      else
#endif
      {
        // Compute columns s[*][j]:
        //
        // <CODE>
        //   s[i][j] -= s[i][pj] * s_pivot[j] / s_pivot_pj;
        // </CODE>
        for (dimension_type i = num_rows; i-- > 0; ) {
          Row& s_i = tableau.s[i];
          PPL_DIRTY_TEMP_COEFFICIENT(s_i_pj);
          s_i_pj = s_i.get(pj);

          if (s_i_pj == 0) {
            continue;
          }

          WEIGHT_BEGIN();
          Row::iterator itr = s_i.end();
          for (Row::const_iterator
                 j = s_pivot.begin(), j_end = s_pivot.end(); j != j_end; ++j) {
            if (j.index() != pj) {
              Coefficient_traits::const_reference s_pivot_j = *j;
              // Do nothing if the j-th pivot element is zero.
              if (s_pivot_j != 0) {
                product = s_pivot_j * s_i_pj;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
                if (!unit_pivot) {
#endif
                  if (!coefficient_is_divisible(product, s_pivot_pj)) {
                    // Must scale matrix to stay in integer case.
                    gcd_assign(gcd, product, s_pivot_pj);
                    exact_div_assign(scale_factor, s_pivot_pj, gcd);
                    tableau.scale(scale_factor);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
                  scale_bound(scale_factor);
#endif
                    s_i_pj *= scale_factor;
                    product *= scale_factor;
                    WEIGHT_ADD(102);
                  }
                  PPL_ASSERT(product % s_pivot_pj == 0);
                  exact_div_assign(product, product, s_pivot_pj);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
                }
#endif
                WEIGHT_ADD(130);
                if (product != 0) {
                  itr = s_i.insert(itr, j.index());
                  *itr -= product;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
                  observe_bound(*itr);
#endif
                  WEIGHT_ADD(34);
                }
              }
            }
          }
        }

        // Compute columns t[*][j]:
        //
        // <CODE>
        //   t[i][j] -= s[i][pj] * t_pivot[j] / s_pivot_pj;
        // </CODE>
        for (dimension_type i = num_rows; i-- > 0; ) {
          Row& s_i = tableau.s[i];
          Row& t_i = tableau.t[i];

          Row::iterator s_i_pj_itr = s_i.find(pj);

          if (s_i_pj_itr == s_i.end()) {
            continue;
          }

          // Keep a const Coefficient& so that subsequent products observe
          // changes to this entry made by tableau.scale().  The traits'
          // const_reference is a value for some bounded coefficient types
          // and would instead retain the entry's value before scaling.
          const Coefficient& s_i_pj = *s_i_pj_itr;

          if (s_i_pj == 0) {
            continue;
          }

          WEIGHT_BEGIN();
          Row::iterator k = t_i.end();
          for (Row::const_iterator
                 j = t_pivot.begin(), j_end = t_pivot.end(); j != j_end; ++j) {
            Coefficient_traits::const_reference t_pivot_j = *j;
            // Do nothing if the j-th pivot element is zero.
            if (t_pivot_j != 0) {
              product = t_pivot_j * s_i_pj;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
              if (!unit_pivot) {
#endif
                if (!coefficient_is_divisible(product, s_pivot_pj)) {
                  // Must scale matrix to stay in integer case.
                  gcd_assign(gcd, product, s_pivot_pj);
                  exact_div_assign(scale_factor, s_pivot_pj, gcd);
                  tableau.scale(scale_factor);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
                  scale_bound(scale_factor);
#endif
                  product *= scale_factor;
                  WEIGHT_ADD(261);
                }
                PPL_ASSERT(product % s_pivot_pj == 0);
                exact_div_assign(product, product, s_pivot_pj);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
              }
#endif
              WEIGHT_ADD(115);
              if (product != 0) {
                k = t_i.insert(k, j.index());
                *k -= product;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
                observe_bound(*k);
#endif
                WEIGHT_ADD(41);
              }

              // Update row sign.
              Row_Sign& sign_i = sign[i];
              switch (sign_i) {
              case ZERO:
                if (product > 0) {
                  sign_i = NEGATIVE;
                }
                else if (product < 0) {
                  sign_i = POSITIVE;
                }
                else {
                  // A zero product leaves the row sign zero.
                }
                break;
              case POSITIVE:
                if (product > 0) {
                  sign_i = MIXED;
                }
                break;
              case NEGATIVE:
                if (product < 0) {
                  sign_i = MIXED;
                }
                break;
              default:
                break;
              }
            }
          }
        }

        // Compute column s[*][pj]: s[i][pj] /= s_pivot_pj;
        // Update column only if pivot coordinate != 1.
        if (s_pivot_pj != pivot_denom) {
          WEIGHT_BEGIN();
          Row::iterator itr;
          for (dimension_type i = num_rows; i-- > 0; ) {
            Row& s_i = tableau.s[i];
            itr = s_i.find(pj);
            if (itr == s_i.end()) {
              continue;
            }
            WEIGHT_ADD(43);
            product = *itr * pivot_denom;
            if (!coefficient_is_divisible(product, s_pivot_pj)) {
              // As above, perform matrix scaling.
              gcd_assign(gcd, product, s_pivot_pj);
              exact_div_assign(scale_factor, s_pivot_pj, gcd);
              tableau.scale(scale_factor);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
                    scale_bound(scale_factor);
#endif
              product *= scale_factor;
              WEIGHT_ADD(177);
            }
            PPL_ASSERT(product % s_pivot_pj == 0);
            if ((product != 0) || (*itr != 0)) {
              WEIGHT_ADD(106);
              exact_div_assign(*itr, product, s_pivot_pj);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
              observe_bound(*itr);
#endif
            }
          }
        }

      }

      // Pivoting process ended: jump to next iteration.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
      carry_bound = bound_valid;
#endif
      continue;
    } // if (first_negative != not_a_dim)

    PPL_ASSERT(first_negative == not_a_dim);
    // If no negative parameter row was found,
    // but a mixed parameter row was found ...
    if (first_mixed != not_a_dim) {
      // Look for a constraint (i_neg):
      //  - having mixed parameter sign;
      //  - having no positive variable coefficient;
      //  - minimizing the score (sum of parameter coefficients).
      dimension_type i_neg = not_a_dim;
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
      Implementation::Exact_Arithmetic best_score, score;
#else
      PPL_DIRTY_TEMP_COEFFICIENT(best_score);
      PPL_DIRTY_TEMP_COEFFICIENT(score);
#endif
      for (dimension_type i = first_mixed; i < num_rows; ++i) {
        // Mixed parameter sign.
        if (sign[i] != MIXED) {
          continue;
        }
        // No positive variable coefficient.
        bool has_positive = false;
        {
          const Row& s_i = tableau.s[i];
          for (auto j = s_i.begin(), j_end = s_i.end();
               j != j_end; ++j) {
            if (*j > 0) {
              has_positive = true;
              break;
            }
          }
        }
        if (has_positive) {
          continue;
        }
        // Minimize parameter coefficient score,
        // eliminating implicated tautologies (if any).
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
        score.reset();
#else
        score = 0;
#endif
        {
          WEIGHT_BEGIN();
          // Keep coefficient loads after watchdog accounting: sparse-row
          // const iterators return values in small-coefficient profiles.
          const Row& t_i = tableau.t[i];
          for (auto j = t_i.begin(), j_end = t_i.end();
               j != j_end; ++j) {
            WEIGHT_ADD(55);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
            score.add_product(*j, Coefficient_one());
#else
            score += *j;
#endif
          }
        }
        if ((i_neg == not_a_dim) || (
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
            score.compare(best_score) < 0
#else
            score < best_score
#endif
            )) {
          i_neg = i;
          best_score = score;
        }
      }

      if (i_neg != not_a_dim) {
        Row tautology = tableau.t[i_neg];
        /* Simplify tautology by exploiting integrality. */
        integral_simplification(tautology);
        ctx.add_row(tautology);
        add_constraint(tautology, all_params);
        sign[i_neg] = POSITIVE;
#ifdef NOISY_PIP
        {
          Linear_Expression expr = Linear_Expression(tautology.get(0));
          dimension_type j = 1;
          for (Variables_Set::const_iterator p = all_params.begin(),
                 p_end = all_params.end(); p != p_end; ++p, ++j)
            add_mul_assign(expr, tautology.get(j), Variable(*p));
          using namespace IO_Operators;
          std::cerr << std::setw(2 * indent_level) << ""
                    << "Row " << i_neg
                    << ": mixed param sign, negative var coeffs\n";
          std::cerr << std::setw(2 * indent_level) << ""
                    << "==> adding tautology: "
                    << Constraint(expr >= 0) << ".\n";
        }
#endif // #ifdef NOISY_PIP
        // Jump to next iteration.
        continue;
      }

      PPL_ASSERT(i_neg == not_a_dim);
      // Heuristically choose "best" (mixed) pivoting row.
      dimension_type best_i = not_a_dim;
      for (dimension_type i = first_mixed; i < num_rows; ++i) {
        if (sign[i] != MIXED) {
          continue;
        }
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
        score.reset();
#else
        score = 0;
#endif
        {
          WEIGHT_BEGIN();
          const Row& t_i = tableau.t[i];
          for (auto j = t_i.begin(), j_end = t_i.end();
               j != j_end; ++j) {
            WEIGHT_ADD(51);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
            score.add_product(*j, Coefficient_one());
#else
            score += *j;
#endif
          }
        }
        if ((best_i == not_a_dim) || (
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
            score.compare(best_score) < 0
#else
            score < best_score
#endif
            )) {
          best_score = score;
          best_i = i;
        }
      }

      Row t_test(tableau.t[best_i]);
      /* Simplify t_test by exploiting integrality. */
      integral_simplification(t_test);

#ifdef NOISY_PIP
      {
        Linear_Expression expr = Linear_Expression(t_test.get(0));
        dimension_type j = 1;
        for (Variables_Set::const_iterator p = all_params.begin(),
               p_end = all_params.end(); p != p_end; ++p, ++j)
          add_mul_assign(expr, t_test.get(j), Variable(*p));
        using namespace IO_Operators;
        std::cerr << std::setw(2 * indent_level) << ""
                  << "Row " << best_i << ": mixed param sign\n";
        std::cerr << std::setw(2 * indent_level) << ""
                  << "==> depends on sign of " << expr << ".\n";
      }
#endif // #ifdef NOISY_PIP

      // Create a solution node for the "true" version of current node.
      PIP_Tree_Node* t_node = new PIP_Solution_Node(*this, No_Constraints());
      // Protect it from exception safety issues.
      Subtree_Owner safe_node(t_node);

      // Add parametric constraint to context.
      ctx.add_row(t_test);
      // Recursively solve true node with respect to updated context.
#ifdef NOISY_PIP_TREE_STRUCTURE
      indent_and_print(std::cerr, indent_level, "=== SOLVING THEN CHILD\n");
#endif
      t_node = t_node->solve(pip, check_feasible_context,
                             ctx, all_params, space_dim,
                             indent_level + 1);
      // solve() has consumed or transferred the old subtree. Relinquish
      // that ownership before protecting the returned root.
      (void) safe_node.release();
      safe_node.reset(t_node);

      // Modify *this in place to become the "false" version of current node.
      PIP_Tree_Node* f_node = this;
      // Swap aside constraints and artificial parameters
      // (these will be later restored if needed).
      Constraint_System cs;
      Artificial_Parameter_Sequence aps;
      swap(cs, f_node->constraints_);
      swap(aps, f_node->artificial_parameters);
      // Compute the complement of the constraint used for the "true" node.
      Row& f_test = ctx[ctx.num_rows() - 1];
      complement_assign(f_test, t_test, 1);

      // Recursively solve false node with respect to updated context.
#ifdef NOISY_PIP_TREE_STRUCTURE
      indent_and_print(std::cerr, indent_level, "=== SOLVING ELSE CHILD\n");
#endif
      f_node = f_node->solve(pip, check_feasible_context,
                             ctx, all_params, space_dim,
                             indent_level + 1);

      // Case analysis on recursive resolution calls outcome.
      if (t_node == nullptr) {
        if (f_node == nullptr) {
          // Both t_node and f_node unfeasible.
#ifdef NOISY_PIP_TREE_STRUCTURE
          indent_and_print(std::cerr, indent_level,
                           "=== EXIT: BOTH BRANCHES UNFEASIBLE: _|_\n");
#endif
          return nullptr;
        }
        else {
          // t_node unfeasible, f_node feasible:
          // A recursive solve can replace this node or add local metadata.
          // Keep the returned context beneath the saved parent context.
          if ((f_node != this) || !f_node->constraints_.empty()
              || !f_node->artificial_parameters.empty()) {
            (void) safe_node.release();
            safe_node.reset(f_node);
            PIP_Tree_Node* const parent
              = new PIP_Decision_Node(f_node->get_owner(), nullptr, f_node);
            (void) safe_node.release();
            safe_node.reset(parent);
            swap(parent->constraints_, cs);
            swap(parent->artificial_parameters, aps);
            parent->add_constraint(f_test, all_params);
            return safe_node.release();
          }
          // Restore cs and aps into the unchanged solution node.
          PPL_ASSERT(f_node == this);
          swap(f_node->constraints_, cs);
          swap(f_node->artificial_parameters, aps);
          // Add f_test to constraints.
          f_node->add_constraint(f_test, all_params);
#ifdef NOISY_PIP_TREE_STRUCTURE
          indent_and_print(std::cerr, indent_level,
                           "=== EXIT: THEN BRANCH UNFEASIBLE: SWAP BRANCHES\n");
#endif
          return f_node;
        }
      }
      else if (f_node == nullptr) {
        // t_node feasible, f_node unfeasible.
#ifdef NOISY_PIP_TREE_STRUCTURE
        indent_and_print(std::cerr, indent_level,
                         "=== EXIT: THEN BRANCH FEASIBLE\n");
#endif
        // NOTE: in principle, we could merge t_node into its parent.
        // However, if t_node is a decision node having both children,
        // then we would obtain a node violating the PIP_Decision_Node
        // invariant saying that t_node should have a single constraint:
        // it will have, at least, the two splitting constraints.
        const PIP_Decision_Node* const decision_node_p
          = dynamic_cast<PIP_Decision_Node*>(t_node);
        if ((decision_node_p != nullptr) && (decision_node_p->false_child != nullptr)) {
          // Do NOT merge: create a new decision node.
          PIP_Tree_Node* const parent
            = new PIP_Decision_Node(t_node->get_owner(), nullptr, t_node);
          // Previously wrapped 't_node' is now safe: release it
          // and protect new 'parent' node from exception safety issues.
          (void) safe_node.release();
          safe_node.reset(parent);
          // Restore into parent `cs' and `aps'.
          swap(parent->constraints_, cs);
          swap(parent->artificial_parameters, aps);
          // Add t_test to parent's constraints.
          parent->add_constraint(t_test, all_params);
          // It is now safe to release previously wrapped parent pointer
          // and return it to caller.
          return safe_node.release();
        }
        else {
          // Merge t_node with its parent:
          // a) append into `cs' the constraints of t_node;
          for (auto i = t_node->constraints_.begin(),
                 i_end = t_node->constraints_.end();
               i != i_end; ++i) {
            cs.insert(*i);
          }
          // b) append into `aps' the parameters of t_node;
          (void) aps.insert(aps.end(),
                     t_node->artificial_parameters.begin(),
                     t_node->artificial_parameters.end());
          // c) swap the updated `cs' and `aps' into t_node.
          swap(cs, t_node->constraints_);
          swap(aps, t_node->artificial_parameters);
          // d) add t_test to t_nodes's constraints.
          t_node->add_constraint(t_test, all_params);
          // It is now safe to release previously wrapped t_node pointer
          // and return it to caller.
          return safe_node.release();
        }
      }
      else {
        // Both branches remain feasible; create their decision node below.
      }

      // Here both t_node and f_node are feasible:
      // create a new decision node.
#ifdef NOISY_PIP_TREE_STRUCTURE
      indent_and_print(std::cerr, indent_level,
                       "=== EXIT: BOTH BRANCHES FEASIBLE: NEW DECISION NODE\n");
#endif
      PIP_Tree_Node* parent
        = new PIP_Decision_Node(f_node->get_owner(), f_node, t_node);
      // Previously wrapped 't_node' is now safe: release it
      // and protect new 'parent' node from exception safety issues.
      (void) safe_node.release();
      safe_node.reset(parent);

      // Add t_test to the constraints of the new decision node.
      parent->add_constraint(t_test, all_params);

      if (!cs.empty()) {
#ifdef NOISY_PIP_TREE_STRUCTURE
        indent_and_print(std::cerr, indent_level,
                         "=== NODE HAS BOTH BRANCHES AND TAUTOLOGIES:\n");
        indent_and_print(std::cerr, indent_level,
                         "=== CREATE NEW PARENT FOR TAUTOLOGIES\n");
#endif
        // If node to be solved had tautologies,
        // store them in a new decision node.
        parent = new PIP_Decision_Node(parent->get_owner(), nullptr, parent);
        // Previously wrapped 'parent' node is now safe: release it
        // and protect new 'parent' node from exception safety issues.
        (void) safe_node.release();
        safe_node.reset(parent);
        swap(parent->constraints_, cs);
      }
      swap(parent->artificial_parameters, aps);
      // It is now safe to release previously wrapped decision node
      // and return it to the caller.
      return safe_node.release();
    } // if (first_mixed != not_a_dim)

    PPL_ASSERT(first_negative == not_a_dim);
    PPL_ASSERT(first_mixed == not_a_dim);
    // Here all parameters are positive: we have found a continuous
    // solution. If the solution happens to be integer, then it is the
    // solution of the  integer problem. Otherwise, we may need to generate
    // a new cut to try and get back into the integer case.
#ifdef NOISY_PIP
    indent_and_print(std::cerr, indent_level,
                     "All parameters are positive.\n");
#endif // #ifdef NOISY_PIP
    tableau.normalize();

    // Look for any row having non integer parameter coefficients.
    Coefficient_traits::const_reference denom = tableau.denominator();
    for (dimension_type k = 0; k < num_vars; ++k) {
      if (basis[k]) {
        // Basic variable = 0, hence integer.
        continue;
      }
      const dimension_type i = mapping[k];
      const Row& t_i = tableau.t[i];
      WEIGHT_BEGIN();
      for (auto j = t_i.begin(), j_end = t_i.end();
           j != j_end; ++j) {
        WEIGHT_ADD(27);
        if (!coefficient_is_divisible(*j, denom)) {
          goto non_integer;
        }
      }
    }
    // The goto was not taken, the solution is integer.
#ifdef NOISY_PIP_TREE_STRUCTURE
    indent_and_print(std::cerr, indent_level,
                     "EXIT: solution found.\n");
#endif // #ifdef NOISY_PIP
    return this;

  non_integer:
    // The solution is non-integer: generate a cut.
    PPL_DIRTY_TEMP_COEFFICIENT(mod);
    dimension_type best_i = not_a_dim;
    dimension_type best_pcount = not_a_dim;

    const PIP_Problem::Control_Parameter_Value cutting_strategy
      = pip.control_parameters[PIP_Problem::CUTTING_STRATEGY];

    if (cutting_strategy == PIP_Problem::CUTTING_STRATEGY_FIRST) {
      // Find the first row with simplest parametric part.
      for (dimension_type k = 0; k < num_vars; ++k) {
        if (basis[k]) {
          continue;
        }
        const dimension_type i = mapping[k];
        // Count the number of non-integer parameter coefficients.
        WEIGHT_BEGIN();
        dimension_type pcount = 0;
        const Row& t_i = tableau.t[i];
        for (auto j = t_i.begin(), j_end = t_i.end();
             j != j_end; ++j) {
          WEIGHT_ADD(18);
          pos_rem_assign(mod, *j, denom);
          if (mod != 0) {
            ++pcount;
          }
        }
        if ((pcount > 0) && ((best_i == not_a_dim) || (pcount < best_pcount))) {
          best_pcount = pcount;
          best_i = i;
        }
      }
      // Generate cut using 'best_i'.
      generate_cut(best_i, all_params, ctx, space_dim, indent_level);
    }
    else {
      PPL_ASSERT(cutting_strategy == PIP_Problem::CUTTING_STRATEGY_DEEPEST
                 || cutting_strategy == PIP_Problem::CUTTING_STRATEGY_ALL);
      // Find the row with simplest parametric part
      // which will generate the "deepest" cut.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
      Implementation::Exact_Arithmetic best_score, score, s_score;
#else
      PPL_DIRTY_TEMP_COEFFICIENT(best_score);
      best_score = 0;
      PPL_DIRTY_TEMP_COEFFICIENT(score);
      PPL_DIRTY_TEMP_COEFFICIENT(s_score);
#endif
      std::vector<dimension_type> all_best_is;

      for (dimension_type k = 0; k < num_vars; ++k) {
        if (basis[k]) {
          continue;
        }
        const dimension_type i = mapping[k];
        // Compute score and pcount.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
        score.reset();
#else
        score = 0;
#endif
        dimension_type pcount = 0;
        {
          WEIGHT_BEGIN();
          const Row& t_i = tableau.t[i];
          for (auto j = t_i.begin(), j_end = t_i.end();
               j != j_end; ++j) {
            WEIGHT_ADD(46);
            pos_rem_assign(mod, *j, denom);
            if (mod != 0) {
              WEIGHT_ADD(94);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
              const Coefficient distance(denom - mod);
              score.add_product(distance, Coefficient_one());
#else
              score += denom;
              score -= mod;
#endif
              ++pcount;
            }
          }
        }

        // Compute s_score.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
        s_score.reset();
#else
        s_score = 0;
#endif
        {
          WEIGHT_BEGIN();
          const Row& s_i = tableau.s[i];
          for (auto j = s_i.begin(), j_end = s_i.end();
               j != j_end; ++j) {
            WEIGHT_ADD(94);
            pos_rem_assign(mod, *j, denom);
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
            const Coefficient distance(denom - mod);
            s_score.add_product(distance, Coefficient_one());
#else
            s_score += denom;
            s_score -= mod;
#endif
          }
        }
        // Combine 'score' and 's_score'.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
        score.multiply(s_score);
        const bool better_score = score.compare(best_score) > 0;
#else
        score *= s_score;
        const bool better_score = score > best_score;
#endif
        /*
          Select row i if it is non integer AND
            - no row has been chosen yet; OR
            - it has fewer non-integer parameter coefficients; OR
            - it has the same number of non-integer parameter coefficients,
              but its score is greater.
        */
        if ((pcount != 0)
            && ((best_i == not_a_dim)
                || (pcount < best_pcount)
                || ((pcount == best_pcount) && better_score))) {
          if (pcount < best_pcount) {
            all_best_is.clear();
          }
          best_i = i;
          best_pcount = pcount;
          best_score = score;
        }
        if (pcount > 0) {
          all_best_is.push_back(i);
        }
      }
      if (cutting_strategy == PIP_Problem::CUTTING_STRATEGY_DEEPEST) {
        generate_cut(best_i, all_params, ctx, space_dim, indent_level);
      }
      else {
        PPL_ASSERT(cutting_strategy == PIP_Problem::CUTTING_STRATEGY_ALL);
        for (dimension_type k = all_best_is.size(); k-- > 0; ) {
          generate_cut(all_best_is[k], all_params, ctx,
                       space_dim, indent_level);
        }
      }
    } // End of processing for non-integer solutions.
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
    // generate_cut only appends rows and zero columns. New entries are
    // residues, residues minus D, or D itself; existing entries are intact.
    if (bound_valid) {
      magnitude_bound = std::max(magnitude_bound,
                                 pivot_coefficient_magnitude(tableau.denom));
      carry_bound = true;
    }
#endif


  } // Main loop of the simplex algorithm

  // This point should be unreachable.
  PPL_UNREACHABLE;
}

/* @satisfies PPL-SPEC-001489 */
void
PIP_Solution_Node::generate_cut(const dimension_type index,
                                Variables_Set& parameters,
                                Matrix<Row>& context,
                                dimension_type& space_dimension,
                                const int indent_level) {
  PPL_ASSERT(indent_level >= 0);
#ifdef NOISY_PIP
  std::cerr << std::setw(2 * indent_level) << ""
            << "Row " << index << " requires cut generation.\n";
#else
  PPL_USED(indent_level);
#endif // #ifdef NOISY_PIP

  const dimension_type num_rows = tableau.t.num_rows();
  PPL_ASSERT(index < num_rows);
  const dimension_type num_vars = tableau.s.num_columns();
  const dimension_type num_params = tableau.t.num_columns();
  PPL_ASSERT(num_params == 1 + parameters.size());
  Coefficient_traits::const_reference denom = tableau.denominator();

  PPL_DIRTY_TEMP_COEFFICIENT(mod);
  PPL_DIRTY_TEMP_COEFFICIENT(coeff);

  // Test if cut to be generated must be parametric or not.
  bool generate_parametric_cut = false;
  {
    // Limiting the scope of reference row_t (may be later invalidated).
    const Row& row_t = tableau.t[index];
    Row::const_iterator j = row_t.begin();
    const Row::const_iterator j_end = row_t.end();
    // Skip the element with index 0.
    if ((j != j_end) && (j.index() == 0)) {
      ++j;
    }
    WEIGHT_BEGIN();
    for ( ; j != j_end; ++j) {
      WEIGHT_ADD(7);
      if (!coefficient_is_divisible(*j, denom)) {
        generate_parametric_cut = true;
        break;
      }
    }
  }

  // Column index of already existing Artificial_Parameter.
  dimension_type ap_column = not_a_dimension();

  if (generate_parametric_cut) {
    // Fractional parameter coefficient found: generate parametric cut.
    bool reuse_ap = false;
    Linear_Expression expr;

    // Limiting the scope of reference row_t (may be later invalidated).
    {
      const Row& row_t = tableau.t[index];
      Row::const_iterator j = row_t.begin();
      const Row::const_iterator j_end = row_t.end();
      if ((j != j_end) && (j.index() == 0)) {
        pos_rem_assign(mod, *j, denom);
        ++j;
        if (mod != 0) {
          // Optimizing computation: expr += (denom - mod);
          expr += denom;
          expr -= mod;
        }
      }
      if (!parameters.empty()) {
        // To avoid reallocations of expr.
        (void) add_mul_assign(expr, 0, Variable(*(parameters.rbegin())));
        Variables_Set::const_iterator p_j = parameters.begin();
        dimension_type last_index = 1;
        WEIGHT_BEGIN();
        for ( ; j != j_end; ++j) {
          WEIGHT_ADD(69);
          pos_rem_assign(mod, *j, denom);
          if (mod != 0) {
            // Optimizing computation: expr += (denom - mod) * Variable(*p_j);
            WEIGHT_ADD(164);
            coeff = denom - mod;
            PPL_ASSERT(last_index <= j.index());
            std::advance(p_j, j.index() - last_index);
            last_index = j.index();
            (void) add_mul_assign(expr, coeff, Variable(*p_j));
          }
        }
      }
    }
    // Generate new artificial parameter.
    const Artificial_Parameter ap(expr, denom);

    // Search if the Artificial_Parameter has already been generated.
    ap_column = space_dimension;
    const PIP_Tree_Node* node = this;
    do {
      for (dimension_type j = node->artificial_parameters.size(); j-- > 0; ) {
        --ap_column;
        if (node->artificial_parameters[j] == ap) {
          reuse_ap = true;
          break;
        }
      }
      node = node->parent();
    } while (!reuse_ap && (node != nullptr));

    if (reuse_ap) {
      // We can re-use an existing Artificial_Parameter.
#ifdef NOISY_PIP
      using namespace IO_Operators;
      std::cerr << std::setw(2 * indent_level) << ""
                << "Re-using parameter " << Variable(ap_column)
                << " = " << ap << std::endl;
#endif // #ifdef NOISY_PIP
      ap_column = ap_column - num_vars + 1;
    }
    else {
      // Here reuse_ap == false: the Artificial_Parameter does not exist yet.
      // Beware: possible reallocation invalidates row references.
      tableau.t.add_zero_columns(1);
      context.add_zero_columns(1);
      artificial_parameters.push_back(ap);
      (void) parameters.insert(space_dimension);
#ifdef NOISY_PIP
      using namespace IO_Operators;
      std::cerr << std::setw(2 * indent_level) << ""
                << "New parameter " << Variable(space_dimension)
                << " = " << ap << std::endl;
#endif // #ifdef NOISY_PIP
      ++space_dimension;
      ap_column = num_params;

      // Update current context with constraints on the new parameter.
      const dimension_type ctx_num_rows = context.num_rows();
      context.add_zero_rows(2);
      Row& ctx1 = context[ctx_num_rows];
      Row& ctx2 = context[ctx_num_rows+1];
      // Recompute row reference after possible reallocation.
      const Row& row_t = tableau.t[index];
      {
        Row::const_iterator j = row_t.begin();
        const Row::const_iterator j_end = row_t.end();
        Row::iterator itr1 = ctx1.end();
        Row::iterator itr2 = ctx2.end();
        if ((j != j_end) && (j.index() == 0)) {
          pos_rem_assign(mod, *j, denom);
          if (mod != 0) {
            itr1 = ctx1.insert(dimension_type{0}, denom);
            *itr1 -= mod;
            itr2 = ctx2.insert(dimension_type{0}, *itr1);
            neg_assign(*itr2);
            // Compute <CODE> ctx2[0] += denom-1; </CODE>
            *itr2 += denom;
            --(*itr2);
          }
          else {
            // Compute <CODE> ctx2[0] += denom-1; </CODE>
            itr2 = ctx2.insert(dimension_type{0}, denom);
            --(*itr2);
          }
          ++j;
        }
        else {
          // Compute <CODE> ctx2[0] += denom-1; </CODE>
          itr2 = ctx2.insert(dimension_type{0}, denom);
          --(*itr2);
        }
        WEIGHT_BEGIN();
        for ( ; j != j_end; ++j) {
          pos_rem_assign(mod, *j, denom);
          if (mod != 0) {
            const dimension_type j_index = j.index();
            itr1 = ctx1.insert(itr1, j_index, denom);
            *itr1 -= mod;
            itr2 = ctx2.insert(itr2, j_index, *itr1);
            neg_assign(*itr2);
            WEIGHT_ADD(294);
          }
        }
        itr1 = ctx1.insert(itr1, num_params, denom);
        neg_assign(*itr1);
        itr2 = ctx2.insert(itr2, num_params, denom);
        WEIGHT_ADD(122);
      }

#ifdef NOISY_PIP
      {
        using namespace IO_Operators;
        Variables_Set::const_iterator p = parameters.begin();
        Linear_Expression expr1(ctx1.get(0));
        Linear_Expression expr2(ctx2.get(0));
        for (dimension_type j = 1; j <= num_params; ++j, ++p) {
          add_mul_assign(expr1, ctx1.get(j), Variable(*p));
          add_mul_assign(expr2, ctx2.get(j), Variable(*p));
        }
        std::cerr << std::setw(2 * indent_level) << ""
                  << "Adding to context: "
                  << Constraint(expr1 >= 0) << " ; "
                  << Constraint(expr2 >= 0) << std::endl;
      }
#endif // #ifdef NOISY_PIP
    }
  }

  // Generate new cut.
  tableau.s.add_zero_rows(1);
  tableau.t.add_zero_rows(1);
  Row& cut_s = tableau.s[num_rows];
  Row& cut_t = tableau.t[num_rows];
  // Recompute references after possible reallocation.
  const Row& row_s = tableau.s[index];
  const Row& row_t = tableau.t[index];
  WEIGHT_BEGIN();
  {
    Row::iterator itr = cut_s.end();
    for (auto j = row_s.begin(), j_end = row_s.end();
         j != j_end; ++j) {
      WEIGHT_ADD(55);
      itr = cut_s.insert(itr, j.index(), *j);
      pos_rem_assign(*itr, *itr, denom);
    }
  }
  {
    Row::iterator cut_t_itr = cut_t.end();
    for (auto j = row_t.begin(), j_end = row_t.end();
         j!=j_end; ++j) {
      WEIGHT_ADD(37);
      pos_rem_assign(mod, *j, denom);
      if (mod != 0) {
        WEIGHT_ADD(108);
        cut_t_itr = cut_t.insert(cut_t_itr, j.index(), mod);
        *cut_t_itr -= denom;
      }
    }
  }
  if (ap_column != not_a_dimension()) {
    // If we re-use an existing Artificial_Parameter
    cut_t[ap_column] = denom;
  }
#ifdef NOISY_PIP
  {
    using namespace IO_Operators;
    Linear_Expression expr;
    dimension_type ti = 1;
    dimension_type si = 0;
    for (dimension_type j = 0; j < space_dimension; ++j) {
      if (parameters.count(j) == 1) {
        add_mul_assign(expr, cut_t.get(ti), Variable(j));
        ++ti;
      }
      else {
        add_mul_assign(expr, cut_s.get(si), Variable(j));
        ++si;
      }
    }
    std::cerr << std::setw(2 * indent_level) << ""
              << "Adding cut: "
              << Constraint(expr + cut_t.get(0) >= 0)
              << std::endl;
  }
#endif // #ifdef NOISY_PIP
  var_row.push_back(num_rows + num_vars);
  basis.push_back(false);
  mapping.push_back(num_rows);
  sign.push_back(NEGATIVE);
}

memory_size_type
PIP_Tree_Node::Artificial_Parameter::external_memory_in_bytes() const {
  return Linear_Expression::external_memory_in_bytes()
    + Parma_Polyhedra_Library::external_memory_in_bytes(denom);
}

memory_size_type
PIP_Tree_Node::Artificial_Parameter::total_memory_in_bytes() const {
  return sizeof(*this) + external_memory_in_bytes();
}

memory_size_type
PIP_Tree_Node::external_memory_in_bytes() const {
  memory_size_type n = constraints_.external_memory_in_bytes();
  // Adding the external memory for `artificial_parameters'.
  n += artificial_parameters.capacity() * sizeof(Artificial_Parameter);
  for (const auto& parameter : artificial_parameters) {
    n += (parameter.external_memory_in_bytes());
  }

  return n;
}

memory_size_type
PIP_Decision_Node::external_memory_in_bytes() const {
  memory_size_type n = PIP_Tree_Node::external_memory_in_bytes();
  PPL_ASSERT(true_child != nullptr);
  n += true_child->total_memory_in_bytes();
  if (false_child != nullptr) {
    n += false_child->total_memory_in_bytes();
  }
  return n;
}

memory_size_type
PIP_Decision_Node::total_memory_in_bytes() const {
  return sizeof(*this) + external_memory_in_bytes();
}

memory_size_type
PIP_Solution_Node::Tableau::external_memory_in_bytes() const {
  return Parma_Polyhedra_Library::external_memory_in_bytes(denom)
    + s.external_memory_in_bytes()
    + t.external_memory_in_bytes();
}

memory_size_type
PIP_Solution_Node::external_memory_in_bytes() const {
  memory_size_type n = PIP_Tree_Node::external_memory_in_bytes();
  n += tableau.external_memory_in_bytes();
  // vector<bool> capacity counts packed bits, not bool-sized objects.
  // Round up to bytes without overflowing capacity + CHAR_BIT - 1.
  n += (basis.capacity() / CHAR_BIT)
    + (((basis.capacity() % CHAR_BIT) != 0)
       ? memory_size_type{1} : memory_size_type{0});
  n += sizeof(dimension_type)
    * (mapping.capacity() + var_row.capacity() + var_column.capacity());
  n += sign.capacity() * sizeof(Row_Sign);
  // Count both solution vector storage and each expression's allocations.
  n += solution.capacity() * sizeof(Linear_Expression);
  for (const auto& expression : std::as_const(solution)) {
    n += (expression.external_memory_in_bytes());
  }

  return n;
}

memory_size_type
PIP_Solution_Node::total_memory_in_bytes() const {
  return sizeof(*this) + external_memory_in_bytes();
}

/* @satisfies PPL-SPEC-001493 */
void
PIP_Tree_Node::indent_and_print(std::ostream& s,
                                const int indent,
                                const char* str) {
  PPL_ASSERT(indent >= 0);
  s << std::setw(2 * indent) << "" << str;
}

void
PIP_Tree_Node::print(std::ostream& s, const int indent) const {
  // Recover external parameter coordinates and number artificial
  // parameters after those introduced by every ancestor before printing
  // this subtree.
  const dimension_type pip_space_dim = get_owner()->space_dimension();
  const Variables_Set& pip_params = get_owner()->parameter_space_dimensions();

  std::vector<bool> pip_dim_is_param(pip_space_dim);
  for (const dimension_type variable_id : std::as_const(pip_params)) {
    pip_dim_is_param[variable_id] = true;
  }

  dimension_type first_art_dim = pip_space_dim;
  for (const PIP_Tree_Node* node = parent(); node != nullptr; node = node->parent()) {
    first_art_dim += node->art_parameter_count();
  }

  print_tree(s, indent, pip_dim_is_param, first_art_dim);
}

/* @satisfies PPL-SPEC-001505 */
void
PIP_Tree_Node::print_tree(std::ostream& s, const int indent,
                          const std::vector<bool>&,
                          dimension_type first_art_dim) const {
  using namespace IO_Operators;

  // Print artificial parameters.
  for (auto& parameter :
       std::ranges::subrange(art_parameter_begin(),
                             art_parameter_end())) {
    indent_and_print(s, indent, "Parameter ");
    s << Variable(first_art_dim) << " = " << parameter << "\n";
    ++first_art_dim;
  }

  // Print constraints, if any.
  if (!constraints_.empty()) {
    indent_and_print(s, indent, "if ");

    Constraint_System::const_iterator ci = constraints_.begin();
    const Constraint_System::const_iterator ci_end = constraints_.end();
    PPL_ASSERT(ci != ci_end);
    s << *ci;
    for (++ci; ci != ci_end; ++ci) {
      s << " and " << *ci;
    }

    s << " then\n";
  }
}

/* @satisfies PPL-SPEC-001505 */
void
PIP_Decision_Node::print_tree(std::ostream& s, const int indent,
                              const std::vector<bool>& pip_dim_is_param,
                              const dimension_type first_art_dim) const {
  // First print info common to decision and solution nodes.
  PIP_Tree_Node::print_tree(s, indent, pip_dim_is_param, first_art_dim);

  // Then print info specific of decision nodes.
  const dimension_type child_first_art_dim
    = first_art_dim + art_parameter_count();

  PPL_ASSERT(true_child != nullptr);
  true_child->print_tree(s, indent+1, pip_dim_is_param, child_first_art_dim);

  indent_and_print(s, indent, "else\n");

  if (false_child != nullptr) {
    false_child->print_tree(s, indent+1, pip_dim_is_param,
                            child_first_art_dim);
  }
  else {
    indent_and_print(s, indent+1, "_|_\n");
  }
}

/* @satisfies PPL-SPEC-001505 */
void
PIP_Solution_Node::print_tree(std::ostream& s, const int indent,
                              const std::vector<bool>& pip_dim_is_param,
                              const dimension_type first_art_dim) const {
  // Print info common to decision and solution nodes.
  PIP_Tree_Node::print_tree(s, indent, pip_dim_is_param, first_art_dim);

  // Print info specific of solution nodes:
  // first update solution if needed ...
  update_solution(pip_dim_is_param);
  // ... and then actually print it.
  const bool no_constraints = constraints_.empty();
  indent_and_print(s, indent + (no_constraints ? 0 : 1), "{");
  const dimension_type pip_space_dim = pip_dim_is_param.size();
  for (dimension_type i = 0, num_var = 0; i < pip_space_dim; ++i) {
    if (pip_dim_is_param[i]) {
      continue;
    }
    if (num_var > 0) {
      s << " ; ";
    }
    using namespace IO_Operators;
    s << solution[num_var];
    ++num_var;
  }
  s << "}\n";

  if (!no_constraints) {
    indent_and_print(s, indent, "else\n");
    indent_and_print(s, indent+1, "_|_\n");
  }
}

const Linear_Expression&
PIP_Solution_Node::parametric_values(const Variable var) const & {
  // Translate the requested original decision variable to the compressed
  // solution index by skipping earlier parameters. Parameters themselves
  // have no decision-variable solution entry.
  const PIP_Problem* const pip = get_owner();
  PPL_ASSERT(pip != nullptr);

  const dimension_type space_dim = pip->space_dimension();
  if (var.space_dimension() > space_dim) {
    std::ostringstream s;
    s << "PPL::PIP_Solution_Node::parametric_values(v):\n"
      << "v.space_dimension() == " << var.space_dimension()
      << " is incompatible with the owning PIP_Problem "
      << " (space dim == " << space_dim << ").";
    throw std::invalid_argument(s.str());
  }

  dimension_type solution_index = var.id();
  const Variables_Set& params = pip->parameter_space_dimensions();
  for (const dimension_type variable_id : std::as_const(params)) {
    const dimension_type param_index = variable_id;
    if (param_index < var.id()) {
      --solution_index;
    }
    else if (param_index == var.id()) {
      throw std::invalid_argument("PPL::PIP_Solution_Node"
                                  "::parametric_values(v):\n"
                                  "v is a problem parameter.");
    }
    else {
      break;
    }
  }

  update_solution();
  return solution[solution_index];
}

/* @satisfies PPL-SPEC-001503 */
void
PIP_Solution_Node::update_solution() const {
  // Build the original-parameter mask only when the cached parametric
  // solution is stale, then delegate reconstruction to the common path.
  // Avoid doing useless work.
  if (solution_valid) {
    return;
  }
  const PIP_Problem* const pip = get_owner();
  PPL_ASSERT(pip != nullptr);
  std::vector<bool> pip_dim_is_param(pip->space_dimension());
  const Variables_Set& params = pip->parameter_space_dimensions();
  for (const dimension_type variable_id : std::as_const(params)) {
    pip_dim_is_param[variable_id] = true;
  }

  update_solution(pip_dim_is_param);
}

/* @satisfies PPL-SPEC-001503 */
void
PIP_Solution_Node
::update_solution(const std::vector<bool>& pip_dim_is_param) const {
  // Avoid doing useless work.
  if (solution_valid) {
    return;
  }

  const dimension_type num_pip_dims = pip_dim_is_param.size();
  const dimension_type num_pip_vars = tableau.s.num_columns();
  const dimension_type num_pip_params = num_pip_dims - num_pip_vars;
  const dimension_type num_all_params = tableau.t.num_columns() - 1;
  const dimension_type num_art_params = num_all_params - num_pip_params;

  if (solution.size() != num_pip_vars) {
    solution.resize(num_pip_vars);
  }

  // Compute external "names" (i.e., indices) for all parameters.
  std::vector<dimension_type> all_param_names(num_all_params);

  // External indices for problem parameters.
  for (dimension_type i = 0, p_index = 0; i < num_pip_dims; ++i) {
    if (pip_dim_is_param[i]) {
      all_param_names[p_index] = i;
      ++p_index;
    }
  }
  // External indices for artificial parameters.
  for (dimension_type i = 0; i < num_art_params; ++i) {
    all_param_names[num_pip_params + i] = num_pip_dims + i;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(norm_coeff);
  Coefficient_traits::const_reference denom = tableau.denominator();
  for (dimension_type i = num_pip_vars; i-- > 0; ) {
    Linear_Expression& sol_i = solution[i];
    // Reuse the expression implementation instead of constructing and
    // copying a temporary zero for every decision variable. A stale cache
    // loaded with another representation still gets the historical default.
    if (sol_i.representation() == Linear_Expression::default_representation) {
      sol_i.set_space_dimension(0);
      sol_i.set_inhomogeneous_term(Coefficient_zero());
    }
    else {
      sol_i = Linear_Expression(0);
    }
    if (basis[i]) {
      continue;
    }
    const Row& row = tableau.t[mapping[i]];

    // Start from index 1 to skip the inhomogeneous term.
    Row::const_iterator j = row.begin();
    const Row::const_iterator j_end = row.end();
    // Skip the element with index 0.
    if ((j != j_end) && (j.index() == 0)) {
      ++j;
    }
    for ( ; j != j_end; ++j) {
      Coefficient_traits::const_reference coeff = *j;
      if (coeff == 0) {
        continue;
      }
      norm_coeff = coeff / denom;
      if (norm_coeff != 0) {
        (void) add_mul_assign(sol_i, norm_coeff,
                              Variable(all_param_names[j.index() - 1]));
      }
    }
    norm_coeff = row.get(0) / denom;
    sol_i += norm_coeff;
  }

  // Mark solution as valid.
  solution_valid = true;
}

} // namespace Parma_Polyhedra_Library

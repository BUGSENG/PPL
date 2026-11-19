/* Linear_Expression class implementation (non-inline functions).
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
#include "Linear_Expression_defs.hh"

#include "Linear_Expression_Impl_defs.hh"
#include "Dense_Row_defs.hh"
#include "Sparse_Row_defs.hh"
#include "Exact_Arithmetic.hh"
#include "Coefficient_Row_Products.hh"
#include <algorithm>
#include <vector>
#include <numeric>
#include <limits>

namespace PPL = Parma_Polyhedra_Library;

PPL::dimension_type
PPL::Linear_Expression::max_space_dimension() {
  return Dense_Row::max_size() - 1;
}

PPL_TLS const PPL::Linear_Expression* PPL::Linear_Expression::zero_p = nullptr;

/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033 */
void
PPL::Linear_Expression::initialize() {
  PPL_ASSERT(zero_p == nullptr);
  zero_p = new Linear_Expression(Coefficient_zero());
}

/* @satisfies PPL-SPEC-000031
   @satisfies PPL-SPEC-000033 */
void
PPL::Linear_Expression::finalize() {
  PPL_ASSERT(zero_p != nullptr);
  delete zero_p;
  zero_p = nullptr;
}

namespace {

//! Allocates the selected concrete representation with the constructor arguments.
/* @satisfies PPL-SPEC-001623 */
constexpr auto make_linear_expression_impl
  = []<typename... Args>(const PPL::Representation representation, const Args&... args)
      -> PPL::Linear_Expression_Interface* {
    switch (representation) {
    case PPL::DENSE:
      return new PPL::Linear_Expression_Impl<PPL::Dense_Row>(
        args...);
    case PPL::SPARSE:
      return new PPL::Linear_Expression_Impl<PPL::Sparse_Row>(
        args...);
    default:
      PPL_UNREACHABLE;
    }
  };

} // namespace

PPL::Linear_Expression::Linear_Expression(const Representation r)
  : impl(make_linear_expression_impl(r)) {
}

/* @satisfies PPL-SPEC-001623 */
PPL::Linear_Expression::Linear_Expression(const dimension_type space_dim,
                                          const bool x,
                                          const Representation r)
  : impl(make_linear_expression_impl(r, space_dim, x)) {
}

PPL::Linear_Expression::Linear_Expression(const Linear_Expression& e)
  : impl(make_linear_expression_impl(e.representation(), *e.impl)) {
}

PPL::Linear_Expression::Linear_Expression(const Linear_Expression& e,
                                          const Representation r)
  : impl(make_linear_expression_impl(r, *e.impl)) {
}

PPL::Linear_Expression::Linear_Expression(const Linear_Expression& e,
                                          const dimension_type space_dim)
  : impl(make_linear_expression_impl(e.representation(), *e.impl, space_dim)) {
}

PPL::Linear_Expression::Linear_Expression(const Linear_Expression& e,
                                          const dimension_type space_dim,
                                          const Representation r)
  : impl(make_linear_expression_impl(r, *e.impl, space_dim)) {
}

PPL::Linear_Expression::Linear_Expression(Coefficient_traits::const_reference n,
                                          const Representation r)
  : impl(make_linear_expression_impl(r, n)) {
}

PPL::Linear_Expression::Linear_Expression(const Variable v,
                                          const Representation r)
  : impl(make_linear_expression_impl(r, v)) {
}

void
PPL::Linear_Expression::set_representation(const Representation r) {
  if (representation() == r) {
    return;
  }
  Linear_Expression tmp(*this, r);
  swap(*this, tmp);
}

PPL_OUTPUT_DEFINITIONS(Linear_Expression)

bool
PPL::Linear_Expression::OK() const {
  return impl->OK();
}

#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
void
PPL::Linear_Expression::linear_combine_geometric(
    const Linear_Expression& other,
    const Implementation::Exact_Arithmetic& left_factor,
    const Implementation::Exact_Arithmetic& right_factor) {
  PPL_ASSERT(space_dimension() == other.space_dimension());
  // A conservative bound preserves the direct row operation for small data.
  // Normalize the pair of weights first, then prove that each individual
  // product and sum fits; no partially updated row is used on fallback.
  if (left_factor.is_small() && right_factor.is_small()) {
    const int64_t left = left_factor.small_value();
    const int64_t right = right_factor.small_value();
    const auto magnitude = [](int64_t n) {
      return n < 0 ? uint64_t(0) - uint64_t(n) : uint64_t(n);
    };
    const uint64_t common = std::gcd(magnitude(left), magnitude(right));
    using Native = std::remove_cvref_t<decltype(Coefficient().raw_value())>;
    const uint64_t maximum = std::numeric_limits<Native>::max();
    if (common != 0 && common <= uint64_t(std::numeric_limits<int64_t>::max())) {
      const int64_t a = left / static_cast<int64_t>(common);
      const int64_t b = right / static_cast<int64_t>(common);
      const uint64_t a_magnitude = magnitude(a), b_magnitude = magnitude(b);
      if (a_magnitude <= maximum && b_magnitude <= maximum
          && a_magnitude + b_magnitude <= maximum) {
        const uint64_t limit = maximum / (a_magnitude + b_magnitude);
        const auto bounded = [&](const auto& row) {
          for (const auto& coefficient : row)
            if (magnitude(coefficient.raw_value()) > limit) return false;
          return true;
        };
        const auto admitted = [&](const Linear_Expression& e) {
          if (e.representation() == DENSE)
            return bounded(static_cast<const Linear_Expression_Impl<Dense_Row>&>
                             (*e.impl).row_data());
          return bounded(static_cast<const Linear_Expression_Impl<Sparse_Row>&>
                           (*e.impl).row_data());
        };
        if (admitted(*this) && admitted(other)) {
          impl->linear_combine(*other.impl, Coefficient(a), Coefficient(b));
          return;
        }
      }
    }
  }
  PPL_DIRTY_TEMP(std::vector<Implementation::Exact_Arithmetic>, values);
  PPL_DIRTY_TEMP(std::vector<dimension_type>, indices);
  values.clear();
  indices.clear();
  const auto collect = [&]<typename Left, typename Right>
    (const Linear_Expression_Impl<Left>& x,
     const Linear_Expression_Impl<Right>& y) {
    const auto& a = x.row_data();
    const auto& b = y.row_data();
    auto i = a.begin(), i_end = a.end();
    auto j = b.begin(), j_end = b.end();
    while (i != i_end || j != j_end) {
      const dimension_type index = j == j_end ? i.index()
        : i == i_end ? j.index() : std::min(i.index(), j.index());
      const Coefficient first(i != i_end && i.index() == index
                                ? *i : Coefficient_zero());
      const Coefficient second(j != j_end && j.index() == index
                                 ? *j : Coefficient_zero());
      values.push_back(left_factor);
      values.back().multiply(first);
      Implementation::Exact_Arithmetic value(right_factor);
      value.multiply(second);
      value.negate();
      values.back().subtract(value);
      indices.push_back(index);
      if (i != i_end && i.index() == index) ++i;
      if (j != j_end && j.index() == index) ++j;
    }
  };
  if (representation() == DENSE) {
    const auto& x = static_cast<const Linear_Expression_Impl<Dense_Row>&>(*impl);
    if (other.representation() == DENSE)
      collect(x, static_cast<const Linear_Expression_Impl<Dense_Row>&>(*other.impl));
    else
      collect(x, static_cast<const Linear_Expression_Impl<Sparse_Row>&>(*other.impl));
  }
  else {
    const auto& x = static_cast<const Linear_Expression_Impl<Sparse_Row>&>(*impl);
    if (other.representation() == DENSE)
      collect(x, static_cast<const Linear_Expression_Impl<Dense_Row>&>(*other.impl));
    else
      collect(x, static_cast<const Linear_Expression_Impl<Sparse_Row>&>(*other.impl));
  }
  const bool small = std::all_of(values.begin(), values.end(),
                                  [](const auto& v) { return v.is_small(); });
  uint64_t common = 0;
  if (small) {
    for (const auto& value : values) {
      const int64_t v = value.small_value();
      const uint64_t magnitude = v < 0 ? uint64_t(0)-uint64_t(v) : uint64_t(v);
      common = std::gcd(common, magnitude);
      if (common == 1) break;
    }
  }
  if (small && common <= uint64_t(std::numeric_limits<int64_t>::max())) {
    if (common > 1) {
      for (auto& value : values)
        value.divide_exact_integer(static_cast<int64_t>(common));
    }
  }
  else {
    PPL_DIRTY_TEMP(mpz_class, divisor);
    PPL_DIRTY_TEMP(mpz_class, value);
    divisor = 0;
    for (const auto& entry : values) {
      entry.export_to(value);
      mpz_gcd(divisor.get_mpz_t(), divisor.get_mpz_t(), value.get_mpz_t());
      if (divisor == 1) break;
    }
    if (divisor > 1) {
      for (auto& entry : values) entry.divide_exact_unbounded(divisor);
    }
  }
  PPL_DIRTY_TEMP(Linear_Expression, result);
  result.set_representation(representation());
  result.set_space_dimension(0);
  result.set_inhomogeneous_term(Coefficient_zero());
  result.set_space_dimension(space_dimension());
  for (dimension_type k = 0; k < values.size(); ++k) {
    if (values[k].sign() != 0) {
      Coefficient value;
      values[k].assign_to(value);
      result.set(indices[k], value);
    }
  }
  swap(*this, result);
}

/*! @satisfies PPL-SPEC-001270
    @satisfies PPL-SPEC-001336 */
void
PPL::Linear_Expression::scalar_product_exact(
    Implementation::Exact_Arithmetic& result,
    const Linear_Expression& other,
    const dimension_type start, const dimension_type end) const {
  PPL_ASSERT(start <= end);
  PPL_ASSERT(end <= space_dimension() + 1);
  PPL_ASSERT(end <= other.space_dimension() + 1);
  result.reset();
  const auto collect = [&]<typename Left, typename Right>
    (const Linear_Expression_Impl<Left>& x,
     const Linear_Expression_Impl<Right>& y) {
    Implementation::visit_coefficient_products(x.row_data(), y.row_data(),
      start, end,
      [&](Coefficient_traits::const_reference a,
          Coefficient_traits::const_reference b) {
        result.add_product(a, b);
        return true;
      });
  };
  if (representation() == DENSE) {
    const auto& x
      = static_cast<const Linear_Expression_Impl<Dense_Row>&>(*impl);
    if (other.representation() == DENSE)
      collect(x, static_cast<const Linear_Expression_Impl<Dense_Row>&>
                   (*other.impl));
    else
      collect(x, static_cast<const Linear_Expression_Impl<Sparse_Row>&>
                   (*other.impl));
  }
  else {
    const auto& x
      = static_cast<const Linear_Expression_Impl<Sparse_Row>&>(*impl);
    if (other.representation() == DENSE)
      collect(x, static_cast<const Linear_Expression_Impl<Dense_Row>&>
                   (*other.impl));
    else
      collect(x, static_cast<const Linear_Expression_Impl<Sparse_Row>&>
                   (*other.impl));
  }
}

#endif

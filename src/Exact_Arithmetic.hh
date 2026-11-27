/* Exact working arithmetic for bounded coefficient operations.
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

#ifndef PPL_EXACT_ARITHMETIC_HH
#define PPL_EXACT_ARITHMETIC_HH 1

#include "Coefficient_defs.hh"
#include "Temp_defs.hh"
#include "Integer_Overflow.hh"
#include <cstdint>
#include <memory>
#include <utility>
#include <type_traits>

namespace Parma_Polyhedra_Library {
namespace Implementation {
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)

// Own an exact working value, promoting only when an int64_t carrier fails.
// Inputs are read immediately; no coefficient or row is borrowed afterwards.
// Only assign_to() applies the configured coefficient storage range.
class Exact_Arithmetic {
  using Native = std::remove_cvref_t<decltype(Coefficient().raw_value())>;
public:
  Exact_Arithmetic() = default;
  Exact_Arithmetic(Coefficient_traits::const_reference value)
    : small_(value.raw_value()) {}
  Exact_Arithmetic(const Exact_Arithmetic& other)
    : small_(other.small_),
      large_(other.large_ ? std::make_unique<mpz_class>(*other.large_) : nullptr) {}
  Exact_Arithmetic(Exact_Arithmetic&&) noexcept = default;
  Exact_Arithmetic& operator=(Exact_Arithmetic&&) noexcept = default;
  Exact_Arithmetic& operator=(const Exact_Arithmetic& other) {
    Exact_Arithmetic copy(other);
    swap(*this, copy);
    return *this;
  }
  Exact_Arithmetic& operator=(Coefficient_traits::const_reference value) {
    const auto native = value.raw_value();
    large_.reset();
    small_ = native;
    return *this;
  }
  friend void swap(Exact_Arithmetic& x, Exact_Arithmetic& y) noexcept {
    using std::swap;
    swap(x.small_, y.small_);
    swap(x.large_, y.large_);
  }
  friend int sgn(const Exact_Arithmetic& x) { return x.sign(); }
  friend void neg_assign(Exact_Arithmetic& x) { x.negate(); }
  bool operator==([[maybe_unused]] int zero) const {
    PPL_ASSERT(zero == 0);
    return sign() == 0;
  }
  bool operator!=(int zero) const { return !(*this == zero); }
  bool operator<([[maybe_unused]] int zero) const {
    PPL_ASSERT(zero == 0);
    return sign() < 0;
  }
  bool operator>([[maybe_unused]] int zero) const {
    PPL_ASSERT(zero == 0);
    return sign() > 0;
  }

  void negate() {
    if (!large_) {
      int64_t value;
      if (!Checked::Integer_Overflow::sub(int64_t(0), small_, value)) {
        small_ = value;
        return;
      }
      promote();
    }
    mpz_neg(large_->get_mpz_t(), large_->get_mpz_t());
  }

  void subtract(const Exact_Arithmetic& other) {
    if (!large_ && !other.large_) {
      int64_t value;
      if (!Checked::Integer_Overflow::sub(small_, other.small_, value)) {
        small_ = value;
        return;
      }
    }
    if (!large_) {
      promote();
    }
    if (other.large_) {
      mpz_sub(large_->get_mpz_t(), large_->get_mpz_t(), other.large_->get_mpz_t());
    }
    else {
      PPL_DIRTY_TEMP(mpz_class, value);
      assign_r(value, other.small_, ROUND_NOT_NEEDED);
      mpz_sub(large_->get_mpz_t(), large_->get_mpz_t(), value.get_mpz_t());
    }
  }
  void reset() { small_ = 0; large_.reset(); }

  void add_product(Coefficient_traits::const_reference x,
                    Coefficient_traits::const_reference y) {
    const Native a = x.raw_value(), b = y.raw_value();
    if (a == 0 || b == 0) {
      return;
    }
    if (!large_) {
      int64_t product, sum;
      bool fits;
      if constexpr (PPL_COEFFICIENT_BITS <= 32) {
        product = int64_t(a) * int64_t(b);
        fits = true;
      }
      else {
        fits = !Checked::Integer_Overflow::mul(int64_t(a), int64_t(b), product);
      }
      if (fits && !Checked::Integer_Overflow::add(small_, product, sum)) {
        small_ = sum;
        return;
      }
    }
    add_product_unbounded(a, b);
  }

  void multiply(Coefficient_traits::const_reference factor) {
    if (factor == 1) {
      return;
    }
    if (!large_) {
      int64_t product;
      if (!Checked::Integer_Overflow::mul(small_, int64_t(factor.raw_value()),
                                            product)) {
        small_ = product;
        return;
      }
      promote();
    }
    PPL_DIRTY_TEMP(mpz_class, value);
    assign_r(value, factor, ROUND_NOT_NEEDED);
    mpz_mul(large_->get_mpz_t(), large_->get_mpz_t(), value.get_mpz_t());
  }

  //! Multiply two owned working values without admitting a coefficient.
  void multiply(const Exact_Arithmetic& factor) {
    if (!large_ && !factor.large_) {
      int64_t product;
      if (!Checked::Integer_Overflow::mul(small_, factor.small_, product)) {
        small_ = product;
        return;
      }
    }
    if (!large_) promote();
    if (factor.large_) {
      mpz_mul(large_->get_mpz_t(), large_->get_mpz_t(),
               factor.large_->get_mpz_t());
    }
    else {
      PPL_DIRTY_TEMP(mpz_class, value);
      assign_r(value, factor.small_, ROUND_NOT_NEEDED);
      mpz_mul(large_->get_mpz_t(), large_->get_mpz_t(), value.get_mpz_t());
    }
  }

  // Replace the working value by factor*value minus its previous value.
  void subtract_from(Coefficient_traits::const_reference value,
                       Coefficient_traits::const_reference factor) {
    const Native a = value.raw_value(), b = factor.raw_value();
    if (!large_) {
      int64_t product, difference;
      bool fits;
      if constexpr (PPL_COEFFICIENT_BITS <= 32) {
        product = int64_t(a) * int64_t(b);
        fits = true;
      }
      else {
        fits = !Checked::Integer_Overflow::mul(int64_t(a), int64_t(b), product);
      }
      if (fits && !Checked::Integer_Overflow::sub(product, small_, difference)) {
        small_ = difference;
        return;
      }
      promote();
    }
    PPL_DIRTY_TEMP(mpz_class, left);
    PPL_DIRTY_TEMP(mpz_class, right);
    assign_r(left, a, ROUND_NOT_NEEDED);
    assign_r(right, b, ROUND_NOT_NEEDED);
    mpz_neg(large_->get_mpz_t(), large_->get_mpz_t());
    mpz_addmul(large_->get_mpz_t(), left.get_mpz_t(), right.get_mpz_t());
  }

  bool is_small() const { return !large_; }
  int64_t small_value() const { PPL_ASSERT(!large_); return small_; }

  void export_to(mpz_class& result) const {
    if (large_) {
      result = *large_;
    }
    else {
      assign_r(result, small_, ROUND_NOT_NEEDED);
    }
  }

  void divide_exact_integer(int64_t divisor) {
    PPL_ASSERT(divisor > 0);
    if (!large_) {
      PPL_ASSERT(small_ % divisor == 0);
      small_ /= divisor;
      return;
    }
    PPL_DIRTY_TEMP(mpz_class, value);
    assign_r(value, divisor, ROUND_NOT_NEEDED);
    mpz_divexact(large_->get_mpz_t(), large_->get_mpz_t(), value.get_mpz_t());
  }

  void divide_exact_unbounded(const mpz_class& divisor) {
    PPL_ASSERT(divisor > 0);
    if (!large_) {
      promote();
    }
    PPL_ASSERT(mpz_divisible_p(large_->get_mpz_t(), divisor.get_mpz_t()));
    mpz_divexact(large_->get_mpz_t(), large_->get_mpz_t(), divisor.get_mpz_t());
  }

  int compare(const Exact_Arithmetic& other) const {
    if (!large_ && !other.large_) {
      return (small_ > other.small_) - (small_ < other.small_);
    }
    if (large_ && other.large_) {
      return mpz_cmp(large_->get_mpz_t(), other.large_->get_mpz_t());
    }
    PPL_DIRTY_TEMP(mpz_class, value);
    if (large_) {
      assign_r(value, other.small_, ROUND_NOT_NEEDED);
      return mpz_cmp(large_->get_mpz_t(), value.get_mpz_t());
    }
    assign_r(value, small_, ROUND_NOT_NEEDED);
    return mpz_cmp(value.get_mpz_t(), other.large_->get_mpz_t());
  }

  int sign() const {
    return large_ ? mpz_sgn(large_->get_mpz_t())
                  : (small_ > 0) - (small_ < 0);
  }

  void assign_to(Coefficient& result) const {
    if (large_) {
      const Checked_Number<Native, Bounded_Integer_Coefficient_Policy>
        checked(*large_);
      result.raw_value() = checked.raw_value();
    }
    else {
      const Checked_Number<Native, Bounded_Integer_Coefficient_Policy>
        checked(small_);
      result.raw_value() = checked.raw_value();
    }
  }

private:
  // Keep allocation and GMP scratch setup out of the inlined native loop.
#if defined(__GNUC__) || defined(__clang__)
  __attribute__((noinline))
#endif
  void add_product_unbounded(Native a, Native b) {
    if (!large_) promote();
    PPL_DIRTY_TEMP(mpz_class, left);
    PPL_DIRTY_TEMP(mpz_class, right);
    assign_r(left, a, ROUND_NOT_NEEDED);
    assign_r(right, b, ROUND_NOT_NEEDED);
    mpz_addmul(large_->get_mpz_t(), left.get_mpz_t(), right.get_mpz_t());
  }

  void promote() {
    large_ = std::make_unique<mpz_class>();
    assign_r(*large_, small_, ROUND_NOT_NEEDED);
  }
  int64_t small_ = 0;
  std::unique_ptr<mpz_class> large_;
};
#endif
} // namespace Implementation
} // namespace Parma_Polyhedra_Library
#endif // !defined(PPL_EXACT_ARITHMETIC_HH)

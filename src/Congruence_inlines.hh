/* Congruence class implementation: inline functions.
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

#ifndef PPL_CONGRUENCE_INLINES_HH
#define PPL_CONGRUENCE_INLINES_HH 1

#include "Integer_Overflow.hh"
#include <sstream>

namespace Parma_Polyhedra_Library {

inline
Congruence::Congruence(Congruence& source,
                       const Container_Transfer_Tag& tag) noexcept
  : expr(source.expr, tag),
    modulus_(std::move(source.modulus_)) {
  static_assert(std::is_nothrow_move_constructible_v<Coefficient>);
}

inline
Congruence::Congruence(const Representation r)
  : expr(r) {
  PPL_ASSERT(OK());
}

inline
Congruence::Congruence(const Congruence& cg)
  : expr(cg.expr), modulus_(cg.modulus_) {
}

inline
Congruence::Congruence(const Congruence& cg, const Representation r)
  : expr(cg.expr, r), modulus_(cg.modulus_) {
}

inline
Congruence::Congruence(const Congruence& cg,
                       const dimension_type new_space_dimension)
  : expr(cg.expr, new_space_dimension), modulus_(cg.modulus_) {
  PPL_ASSERT(OK());
}

inline
Congruence::Congruence(const Congruence& cg,
                       const dimension_type new_space_dimension,
                       const Representation r)
  : expr(cg.expr, new_space_dimension, r), modulus_(cg.modulus_) {
  PPL_ASSERT(OK());
}

inline Representation
Congruence::representation() const {
  return expr.representation();
}

inline void
Congruence::set_representation(const Representation r) {
  expr.set_representation(r);
}

inline Congruence::expr_type
Congruence::expression() const & {
  return expr_type(expr);
}

inline void
Congruence::set_space_dimension(const dimension_type n) {
  expr.set_space_dimension(n);
  PPL_ASSERT(OK());
}

inline void
Congruence::shift_space_dimensions(const Variable v, const dimension_type n) {
  expr.shift_space_dimensions(v, n);
}

inline
Congruence::~Congruence() = default;

inline
Congruence::Congruence(Linear_Expression& le,
                       Coefficient_traits::const_reference m,
                       Recycle_Input)
  : modulus_(m) {
  PPL_ASSERT(m >= 0);
  swap(expr, le);

  PPL_ASSERT(OK());
}

inline Congruence
Congruence::create(const Linear_Expression& e,
                   Coefficient_traits::const_reference n,
                   const Representation r) {
  Linear_Expression diff(e, r);
  diff -= n;
  const Congruence cg(diff, 1, Recycle_Input());
  return cg;
}

inline Congruence
Congruence::create(Coefficient_traits::const_reference n,
                   const Linear_Expression& e,
                   const Representation r) {
  // Form the difference first, then use modulus one to encode that difference
  // as an integral congruence without borrowing the input expression's storage.
  Linear_Expression diff(e, r);
  diff -= n;
  const Congruence cg(diff, 1, Recycle_Input());
  return cg;
}

/*! \relates Parma_Polyhedra_Library::Congruence

  \param e1
  The linear expression operand.
  \param e2
  The linear expression operand.
  \return
  A reference to \p *this after the update.
*/
inline Congruence
operator%=(const Linear_Expression& e1, const Linear_Expression& e2) {
  return Congruence::create(e1, e2);
}

/*! \relates Parma_Polyhedra_Library::Congruence

  \param e
  The linear expression operand.
  \param n
  The scalar coefficient used by the operation.
  \return
  A reference to \p *this after the update.
*/
inline Congruence
operator%=(const Linear_Expression& e, Coefficient_traits::const_reference n) {
  return Congruence::create(e, n);
}

/*! \relates Parma_Polyhedra_Library::Congruence

  \param cg
  The congruence operand.
  \param k
  The index of the selected element or space dimension.
  \return
  The quotient.
*/
inline Congruence
operator/(const Congruence& cg, Coefficient_traits::const_reference k) {
  Congruence ret = cg;
  ret /= k;
  return ret;
}

inline const Congruence&
Congruence::zero_dim_integrality() {
  return *zero_dim_integrality_p;
}

inline const Congruence&
Congruence::zero_dim_false() {
  return *zero_dim_false_p;
}

inline Congruence&
Congruence::operator=(const Congruence& y) & {
  Congruence tmp = y;
  swap(*this, tmp);
  return *this;
}

/*! \relates Congruence
    \brief Creates a congruence with the equality expression and supplied modulus.
    The supplied modulus is nonnegative.

  \param c
  The constraint operand.
  \param m
  The modulus defining the congruence.
  \return
  The quotient.
*/
inline Congruence
operator/(const Constraint& c, Coefficient_traits::const_reference m) {
  Congruence ret(c);
  ret.set_modulus(m);
  return ret;
}

inline Congruence&
Congruence::operator/=(Coefficient_traits::const_reference k) & {
  if (k >= 0) {
    modulus_ *= k;
  }
  else {
    modulus_ *= -k;
  }
  return *this;
}

/*! \brief Tests equality of the admitted rational solution sets.

  Different public dimensions compare unequal. Compare constant relations by
  truth before considering normalized rows, so distinct constant tautologies
  or inconsistencies can compare equal despite differing syntax. Otherwise
  compare strongly normalized copies; preserve both original descriptors.

  \relates Congruence

  \param x
  The congruence operand.
  \param y
  The congruence operand.
  \return
  \c true if the operands compare equal; \c false otherwise.
*/
inline bool
operator==(const Congruence& x, const Congruence& y) {
  if (x.space_dimension() != y.space_dimension()) {
    return false;
  }
  if (x.expr.all_homogeneous_terms_are_zero()) {
    return y.expr.all_homogeneous_terms_are_zero()
      && (x.is_tautological() == y.is_tautological());
  }
  Congruence x_temp(x);
  Congruence y_temp(y);
  x_temp.strong_normalize();
  y_temp.strong_normalize();
  return x_temp.expr.is_equal_to(y_temp.expr)
    && (x_temp.modulus() == y_temp.modulus());
}

/*! \relates Congruence

  \param x
  The congruence operand.
  \param y
  The congruence operand.
  \return
  \c true if the operands compare unequal; \c false otherwise.
*/
inline bool
operator!=(const Congruence& x, const Congruence& y) {
  return !(x == y);
}

inline dimension_type
Congruence::max_space_dimension() {
  return Linear_Expression::max_space_dimension();
}

inline dimension_type
Congruence::space_dimension() const {
  return expr.space_dimension();
}

inline Coefficient_traits::const_reference
Congruence::coefficient(const Variable v) const & {
  if (v.space_dimension() > space_dimension()) {
    throw_dimension_incompatible("coefficient(v)", "v", v);
  }
  return expr.coefficient(v);
}

inline void
Congruence::permute_space_dimensions(const std::vector<Variable>& cycles) {
  expr.permute_space_dimensions(cycles);
}

inline Coefficient_traits::const_reference
Congruence::inhomogeneous_term() const & {
  return expr.inhomogeneous_term();
}

inline Coefficient_traits::const_reference
Congruence::modulus() const & {
  return modulus_;
}

inline void
Congruence::set_modulus(Coefficient_traits::const_reference m) {
  modulus_ = m;
  PPL_ASSERT(OK());
}

inline bool
Congruence::is_proper_congruence() const {
  return modulus() > 0;
}

inline bool
Congruence::is_equality() const {
  return modulus() == 0;
}

inline bool
Congruence::is_equal_at_dimension(const Variable v,
                                  const Congruence& cg) const {
#if defined(PPL_CHECKED_INTEGERS) || defined(PPL_NATIVE_INTEGERS)
  if constexpr (PPL_COEFFICIENT_BITS <= 32) {
    using Integer = std::conditional_t<(PPL_COEFFICIENT_BITS <= 16),
                                       int32_t, int64_t>;
    const Integer left = Integer(coefficient(v).raw_value())
      * Integer(cg.modulus().raw_value());
    const Integer right = Integer(cg.coefficient(v).raw_value())
      * Integer(modulus().raw_value());
    return left == right;
  }
  else {
    int64_t left_native, right_native;
    if (!Checked::Integer_Overflow::mul(int64_t(coefficient(v).raw_value()),
                                        int64_t(cg.modulus().raw_value()),
                                        left_native)
        && !Checked::Integer_Overflow::mul(int64_t(cg.coefficient(v).raw_value()),
                                           int64_t(modulus().raw_value()),
                                           right_native)) {
      return left_native == right_native;
    }
    PPL_DIRTY_TEMP(mpz_class, left);
    PPL_DIRTY_TEMP(mpz_class, right);
    PPL_DIRTY_TEMP(mpz_class, factor);
    assign_r(left, coefficient(v), ROUND_NOT_NEEDED);
    assign_r(factor, cg.modulus(), ROUND_NOT_NEEDED);
    left *= factor;
    assign_r(right, cg.coefficient(v), ROUND_NOT_NEEDED);
    assign_r(factor, modulus(), ROUND_NOT_NEEDED);
    right *= factor;
    return left == right;
  }
#else
  return coefficient(v) * cg.modulus() == cg.coefficient(v) * modulus();
#endif
}

inline memory_size_type
Congruence::external_memory_in_bytes() const {
  return expr.external_memory_in_bytes()
         + Parma_Polyhedra_Library::external_memory_in_bytes(modulus_);
}

inline memory_size_type
Congruence::total_memory_in_bytes() const {
  return external_memory_in_bytes() + sizeof(*this);
}

inline void
Congruence::m_swap(Congruence& y) noexcept {
  using std::swap;
  swap(expr, y.expr);
  swap(modulus_, y.modulus_);
}

inline void
Congruence::swap_space_dimensions(const Variable v1, const Variable v2) {
  expr.swap_space_dimensions(v1, v2);
}

/*! \relates Congruence

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
inline void
swap(Congruence& x, Congruence& y) noexcept {
  x.m_swap(y);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CONGRUENCE_INLINES_HH)

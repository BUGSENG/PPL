/* Grid Generator class implementation: inline functions.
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

#ifndef PPL_GRID_GENERATOR_INLINES_HH
#define PPL_GRID_GENERATOR_INLINES_HH 1

namespace Parma_Polyhedra_Library {

inline
Grid_Generator::Grid_Generator(Grid_Generator& source,
                               const Container_Transfer_Tag& tag) noexcept
  : expr(source.expr, tag),
    kind_(source.kind_) {
}

inline bool
Grid_Generator::is_necessarily_closed() const {
  return true;
}

inline bool
Grid_Generator::is_line_or_equality() const {
  return (kind_ == LINE_OR_EQUALITY);
}

inline bool
Grid_Generator::is_ray_or_point_or_inequality() const {
  return (kind_ == RAY_OR_POINT_OR_INEQUALITY);
}

inline Topology
Grid_Generator::topology() const {
  return NECESSARILY_CLOSED;
}

inline void
Grid_Generator::set_is_line_or_equality() {
  kind_ = LINE_OR_EQUALITY;
}

inline void
Grid_Generator::set_is_ray_or_point_or_inequality() {
  kind_ = RAY_OR_POINT_OR_INEQUALITY;
}

inline void
Grid_Generator::set_topology(const Topology x) {
  PPL_USED(x);
  PPL_ASSERT(x == NECESSARILY_CLOSED);
}

inline
Grid_Generator::Grid_Generator(Linear_Expression& e, const Type generator_type)
  : kind_((generator_type == LINE) ? LINE_OR_EQUALITY : RAY_OR_POINT_OR_INEQUALITY) {
  swap(expr, e);
  PPL_ASSERT(OK());
}

inline
Grid_Generator::Grid_Generator(const Representation r)
  : expr(Coefficient_one(), r),
    kind_(RAY_OR_POINT_OR_INEQUALITY) {
  expr.set_space_dimension(1);
  PPL_ASSERT(OK());
}

inline
Grid_Generator::Grid_Generator(const Grid_Generator& g)
  : expr(g.expr),
    kind_(g.kind_) {
}

inline
Grid_Generator::Grid_Generator(const Grid_Generator& g, const Representation r)
  : expr(g.expr, r),
    kind_(g.kind_) {
}

inline
Grid_Generator::Grid_Generator(const dimension_type space_dim, const Kind kind,
                               const Topology topology, const Representation r)
  : expr(r),
    kind_(kind) {
  PPL_USED(topology);
  PPL_ASSERT(topology == NECESSARILY_CLOSED);
  expr.set_space_dimension(space_dim + 1);
  PPL_ASSERT(space_dimension() == space_dim);
}

inline
Grid_Generator::Grid_Generator(const Grid_Generator& g,
                               const dimension_type space_dim)
  : expr(g.expr, space_dim + 1),
    kind_(g.kind_) {
  const dimension_type old_space_dim = g.space_dimension();
  if (space_dim > old_space_dim) {
    expr.swap_space_dimensions(Variable(space_dim), Variable(old_space_dim));
  }
  else if (space_dim < old_space_dim) {
    expr.set_coefficient(Variable(space_dim),
                         g.expr.coefficient(Variable(old_space_dim)));
  }
  else {
    // The unchanged dimension leaves the parameter divisor in its correct column.
  }
  PPL_ASSERT(OK());
  PPL_ASSERT(space_dimension() == space_dim);
}

inline
Grid_Generator::Grid_Generator(const Grid_Generator& g,
                               const dimension_type space_dim,
                               const Representation r)
  : expr(g.expr, space_dim + 1, r),
    kind_(g.kind_) {
  const dimension_type old_space_dim = g.space_dimension();
  if (space_dim > old_space_dim) {
    expr.swap_space_dimensions(Variable(space_dim), Variable(old_space_dim));
  }
  else if (space_dim < old_space_dim) {
    expr.set_coefficient(Variable(space_dim),
                         g.expr.coefficient(Variable(old_space_dim)));
  }
  else {
    // The unchanged dimension leaves the parameter divisor in its correct column.
  }
  PPL_ASSERT(OK());
  PPL_ASSERT(space_dimension() == space_dim);
}

inline
Grid_Generator::~Grid_Generator() = default;

inline Grid_Generator::expr_type
Grid_Generator::expression() const & {
  return expr_type(expr, true);
}

inline Representation
Grid_Generator::representation() const {
  return expr.representation();
}

inline void
Grid_Generator::set_representation(const Representation r) {
  expr.set_representation(r);
}

inline dimension_type
Grid_Generator::max_space_dimension() {
  return Linear_Expression::max_space_dimension() - 1;
}

inline dimension_type
Grid_Generator::space_dimension() const {
  return expression().space_dimension();
}

inline void
Grid_Generator::set_space_dimension(const dimension_type space_dim) {
  // Keep the trailing auxiliary coordinate after the ordinary dimensions.
  // Move it before truncating storage and after making room when growing.
  const dimension_type old_space_dim = space_dimension();
  if (space_dim > old_space_dim) {
    expr.set_space_dimension(space_dim + 1);
    expr.swap_space_dimensions(Variable(space_dim), Variable(old_space_dim));
  }
  else {
    expr.swap_space_dimensions(Variable(space_dim), Variable(old_space_dim));
    expr.set_space_dimension(space_dim + 1);
  }
  PPL_ASSERT(space_dimension() == space_dim);
}

inline void
Grid_Generator::set_space_dimension_no_ok(const dimension_type space_dim) {
  set_space_dimension(space_dim);
}

inline void
Grid_Generator::shift_space_dimensions(const Variable v,
                                       const dimension_type n) {
  expr.shift_space_dimensions(v, n);
}

inline Grid_Generator::Type
Grid_Generator::type() const {
  if (is_line()) {
    return LINE;
  }
  return is_point() ? POINT : PARAMETER;
}

inline bool
Grid_Generator::is_line() const {
  return is_line_or_equality();
}

inline bool
Grid_Generator::is_parameter() const {
  return is_parameter_or_point() && is_line_or_parameter();
}

inline bool
Grid_Generator::is_line_or_parameter() const {
  return expr.inhomogeneous_term() == 0;
}

inline bool
Grid_Generator::is_point() const {
  return !is_line_or_parameter();
}

inline bool
Grid_Generator::is_parameter_or_point() const {
  return is_ray_or_point_or_inequality();
}

/*! \brief Replaces a point or parameter divisor, rejecting lines.
    @satisfies PPL-SPEC-000230

  \param d
  The divisor interpreting the expression coefficients as rational
  coordinates.
*/
inline void
Grid_Generator::set_divisor(Coefficient_traits::const_reference d) {
  // Select the divisor's representation-specific slot: a parameter uses its
  // trailing coordinate and a point its constant slot. A line has no divisor.
  if (is_line()) {
    throw_invalid_argument("set_divisor(d)", "*this is a line");
  }
  if (is_line_or_parameter()) {
    expr.set_coefficient(Variable(space_dimension()), d);
  }
  else {
    expr.set_inhomogeneous_term(d);
  }
}

inline Coefficient_traits::const_reference
Grid_Generator::divisor() const & {
  if (is_line()) {
    throw_invalid_argument("divisor()", "*this is a line");
  }
  if (is_line_or_parameter()) {
    return expr.coefficient(Variable(space_dimension()));
  }
  else {
    return expr.inhomogeneous_term();
  }
}

inline bool
Grid_Generator::is_equal_at_dimension(const dimension_type dim,
                                      const Grid_Generator& gg) const {
  const Grid_Generator& x = *this;
  return x.expr.get(dim) * gg.divisor() == gg.expr.get(dim) * x.divisor();
}

inline void
Grid_Generator::set_is_line() {
  set_is_line_or_equality();
}

inline void
Grid_Generator::set_is_parameter_or_point() {
  set_is_ray_or_point_or_inequality();
}

inline Grid_Generator&
Grid_Generator::operator=(const Grid_Generator& g) & {
  Grid_Generator tmp = g;
  swap(*this, tmp);

  return *this;
}

inline Coefficient_traits::const_reference
Grid_Generator::coefficient(const Variable v) const & {
  if (v.space_dimension() > space_dimension()) {
    throw_dimension_incompatible("coefficient(v)", "v", v);
  }
  return expr.coefficient(v);
}

inline memory_size_type
Grid_Generator::total_memory_in_bytes() const {
  return sizeof(*this) + external_memory_in_bytes();
}

inline memory_size_type
Grid_Generator::external_memory_in_bytes() const {
  return expr.external_memory_in_bytes();
}

inline const Grid_Generator&
Grid_Generator::zero_dim_point() {
  PPL_ASSERT(zero_dim_point_p != nullptr);
  return *zero_dim_point_p;
}

inline void
Grid_Generator::strong_normalize() {
  PPL_ASSERT(!is_parameter());
  expr.normalize();
  sign_normalize();
}

inline void
Grid_Generator::m_swap(Grid_Generator& y) noexcept {
  using std::swap;
  swap(expr, y.expr);
  swap(kind_, y.kind_);
}

/*! \relates Grid_Generator

  \param x
  The grid generator operand.
  \param y
  The grid generator operand.
  \return
  \c true if the operands compare equal; \c false otherwise.
*/
inline bool
operator==(const Grid_Generator& x, const Grid_Generator& y) {
  return x.is_equivalent_to(y);
}

/*! \relates Grid_Generator

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The grid line described by the supplied expression and, where applicable,
  divisor.
*/
inline Grid_Generator
grid_line(const Linear_Expression& e, const Representation r) {
  return Grid_Generator::grid_line(e, r);
}

/*! \relates Grid_Generator

  \param e
  The linear expression operand.
  \param d
  The divisor interpreting the expression coefficients as rational
  coordinates.
  \param r
  The sparse or dense storage representation to use.
  \return
  The parameter described by the supplied expression and, where applicable,
  divisor.
*/
inline Grid_Generator
parameter(const Linear_Expression& e,
          Coefficient_traits::const_reference d, const Representation r) {
  return Grid_Generator::parameter(e, d, r);
}

/*! \relates Grid_Generator

  \param r
  The sparse or dense storage representation to use.
  \return
  The parameter described by the supplied expression and, where applicable,
  divisor.
*/
inline Grid_Generator
parameter(const Representation r) {
  return Grid_Generator::parameter(r);
}

/*! \relates Grid_Generator

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The parameter described by the supplied expression and, where applicable,
  divisor.
*/
inline Grid_Generator
parameter(const Linear_Expression& e, const Representation r) {
  return Grid_Generator::parameter(e, r);
}

/*! \relates Grid_Generator

  \param e
  The linear expression operand.
  \param d
  The divisor interpreting the expression coefficients as rational
  coordinates.
  \param r
  The sparse or dense storage representation to use.
  \return
  The grid point described by the supplied expression and, where applicable,
  divisor.
*/
inline Grid_Generator
grid_point(const Linear_Expression& e,
           Coefficient_traits::const_reference d, const Representation r) {
  return Grid_Generator::grid_point(e, d, r);
}

/*! \relates Grid_Generator

  \param r
  The sparse or dense storage representation to use.
  \return
  The grid point described by the supplied expression and, where applicable,
  divisor.
*/
inline Grid_Generator
grid_point(const Representation r) {
  return Grid_Generator::grid_point(r);
}

/*! \relates Grid_Generator

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The grid point described by the supplied expression and, where applicable,
  divisor.
*/
inline Grid_Generator
grid_point(const Linear_Expression& e, const Representation r) {
  return Grid_Generator::grid_point(e, r);
}

/*! \relates Grid_Generator

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
inline void
swap(Grid_Generator& x, Grid_Generator& y) noexcept {
  x.m_swap(y);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_GRID_GENERATOR_INLINES_HH)

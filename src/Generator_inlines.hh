/* Generator class implementation: inline functions.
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

#ifndef PPL_GENERATOR_INLINES_HH
#define PPL_GENERATOR_INLINES_HH 1

namespace Parma_Polyhedra_Library {

inline
Generator::Generator(Generator& source,
                     const Container_Transfer_Tag& tag) noexcept
  : expr(source.expr, tag),
    kind_(source.kind_),
    topology_(source.topology_) {
}

inline bool
Generator::is_necessarily_closed() const {
  return (topology() == NECESSARILY_CLOSED);
}

inline bool
Generator::is_not_necessarily_closed() const {
  return (topology() == NOT_NECESSARILY_CLOSED);
}

inline Generator::expr_type
Generator::expression() const & {
  return expr_type(expr, is_not_necessarily_closed());
}

inline dimension_type
Generator::space_dimension() const {
  return expression().space_dimension();
}

inline bool
Generator::is_line_or_equality() const {
  return (kind_ == LINE_OR_EQUALITY);
}

inline bool
Generator::is_ray_or_point_or_inequality() const {
  return (kind_ == RAY_OR_POINT_OR_INEQUALITY);
}

inline Topology
Generator::topology() const {
  return topology_;
}

inline void
Generator::set_is_line_or_equality() {
  kind_ = LINE_OR_EQUALITY;
}

inline void
Generator::set_is_ray_or_point_or_inequality() {
  kind_ = RAY_OR_POINT_OR_INEQUALITY;
}

inline void
Generator::set_topology(const Topology x) {
  // Change the stored layout and topology tag together; the extra trailing
  // coordinate in an NNC generator is reserved for epsilon.
  if (topology() == x) {
    return;
  }
  if (topology() == NECESSARILY_CLOSED) {
    // Add a column for the epsilon dimension.
    expr.set_space_dimension(expr.space_dimension() + 1);
  }
  else {
    PPL_ASSERT(expr.space_dimension() > 0);
    expr.set_space_dimension(expr.space_dimension() - 1);
  }
  topology_ = x;
}

inline void
Generator::mark_as_necessarily_closed() {
  PPL_ASSERT(is_not_necessarily_closed());
  topology_ = NECESSARILY_CLOSED;
}

inline void
Generator::mark_as_not_necessarily_closed() {
  PPL_ASSERT(is_necessarily_closed());
  topology_ = NOT_NECESSARILY_CLOSED;
}

inline void
Generator::set_not_necessarily_closed() {
  set_topology(NOT_NECESSARILY_CLOSED);
}

inline
Generator::Generator(const Representation r)
  : expr(r),
    kind_(RAY_OR_POINT_OR_INEQUALITY),
    topology_(NECESSARILY_CLOSED) {
  expr.set_inhomogeneous_term(Coefficient_one());
  PPL_ASSERT(space_dimension() == 0);
  PPL_ASSERT(OK());
}

inline
Generator::Generator(const dimension_type space_dim, const Kind kind,
                     const Topology topology, const Representation r)
  : expr(r),
    kind_(kind),
    topology_(topology) {
  if (is_necessarily_closed()) {
    expr.set_space_dimension(space_dim);
  }
  else {
    expr.set_space_dimension(space_dim + 1);
  }
  PPL_ASSERT(space_dimension() == space_dim);
  PPL_ASSERT(OK());
}

inline
Generator::Generator(Linear_Expression& e,
                     const Type type, const Topology topology)
  : kind_((type == LINE) ? LINE_OR_EQUALITY : RAY_OR_POINT_OR_INEQUALITY),
    topology_(topology) {
  PPL_ASSERT(type != CLOSURE_POINT || topology == NOT_NECESSARILY_CLOSED);
  swap(expr, e);
  if (topology == NOT_NECESSARILY_CLOSED) {
    expr.set_space_dimension(expr.space_dimension() + 1);
  }
  strong_normalize();
}

inline
Generator::Generator(Linear_Expression& e,
                     const Kind kind, const Topology topology)
  : kind_(kind),
    topology_(topology) {
  swap(expr, e);
  if (topology == NOT_NECESSARILY_CLOSED) {
    expr.set_space_dimension(expr.space_dimension() + 1);
  }
  strong_normalize();
}

inline
Generator::Generator(const Generator& g)
  : expr(g.expr),
    kind_(g.kind_),
    topology_(g.topology_) {
}

inline
Generator::Generator(const Generator& g, const Representation r)
  : expr(g.expr, r),
    kind_(g.kind_),
    topology_(g.topology_) {
  // This does not assert OK() because it's called by OK().
  PPL_ASSERT(OK());
}

inline
Generator::Generator(const Generator& g, const dimension_type space_dim)
  : expr(g.expr, g.is_necessarily_closed() ? space_dim : (space_dim + 1)),
    kind_(g.kind_),
    topology_(g.topology_) {
  const dimension_type old_space_dim = g.space_dimension();
  if (is_not_necessarily_closed()) {
    if (space_dim > old_space_dim) {
      expr.swap_space_dimensions(Variable(space_dim), Variable(old_space_dim));
    }
    else if (space_dim < old_space_dim) {
      expr.set_coefficient(Variable(space_dim),
                           g.expr.coefficient(Variable(old_space_dim)));
    }
    else {
      // The unchanged dimension leaves the epsilon coefficient in its correct column.
    }
  }
  if (space_dim < old_space_dim) {
    strong_normalize();
  }
  PPL_ASSERT(OK());
  PPL_ASSERT(space_dimension() == space_dim);
}

inline
Generator::Generator(const Generator& g,
                     const dimension_type space_dim, const Representation r)
  : expr(g.expr, g.is_necessarily_closed() ? space_dim : (space_dim + 1), r),
    kind_(g.kind_),
    topology_(g.topology_) {
  const dimension_type old_space_dim = g.space_dimension();
  if (is_not_necessarily_closed()) {
    if (space_dim > old_space_dim) {
      expr.swap_space_dimensions(Variable(space_dim), Variable(old_space_dim));
    }
    else if (space_dim < old_space_dim) {
      expr.set_coefficient(Variable(space_dim),
                           g.expr.coefficient(Variable(old_space_dim)));
    }
    else {
      // The unchanged dimension leaves the epsilon coefficient in its correct column.
    }
  }
  if (space_dim < old_space_dim) {
    strong_normalize();
  }
  PPL_ASSERT(OK());
  PPL_ASSERT(space_dimension() == space_dim);
}

inline
Generator::~Generator() = default;

inline Generator&
Generator::operator=(const Generator& g) & {
  // Construct an independent replacement before exchanging owners, so a failed
  // copy leaves the assignment target's preceding value intact.
  Generator tmp = g;
  swap(*this, tmp);

  return *this;
}

inline Representation
Generator::representation() const {
  return expr.representation();
}

inline void
Generator::set_representation(const Representation r) {
  expr.set_representation(r);
}

inline dimension_type
Generator::max_space_dimension() {
  return Linear_Expression::max_space_dimension();
}

inline void
Generator::set_space_dimension_no_ok(const dimension_type space_dim) {
  // Preserve epsilon as the trailing NNC coordinate while changing the ordinary
  // dimension. Move it before shrinking storage and after growing storage;
  // renormalize whenever coefficient removal can change the common factor.
  const dimension_type old_expr_space_dim = expr.space_dimension();
  if (topology() == NECESSARILY_CLOSED) {
    expr.set_space_dimension(space_dim);
  }
  else {
    const dimension_type old_space_dim = space_dimension();
    if (space_dim > old_space_dim) {
      expr.set_space_dimension(space_dim + 1);
      expr.swap_space_dimensions(Variable(space_dim), Variable(old_space_dim));
    }
    else {
      expr.swap_space_dimensions(Variable(space_dim), Variable(old_space_dim));
      expr.set_space_dimension(space_dim + 1);
    }
  }
  PPL_ASSERT(space_dimension() == space_dim);
  if (expr.space_dimension() < old_expr_space_dim) {
    strong_normalize();
  }
}

inline void
Generator::set_space_dimension(const dimension_type space_dim) {
  set_space_dimension_no_ok(space_dim);
  PPL_ASSERT(OK());
}

inline void
Generator::shift_space_dimensions(const Variable v, const dimension_type n) {
  expr.shift_space_dimensions(v, n);
}

inline bool
Generator::is_line() const {
  return is_line_or_equality();
}

inline bool
Generator::is_ray_or_point() const {
  return is_ray_or_point_or_inequality();
}

inline bool
Generator::is_line_or_ray() const {
  return expr.inhomogeneous_term() == 0;
}

inline bool
Generator::is_ray() const {
  return is_ray_or_point() && is_line_or_ray();
}

inline Generator::Type
Generator::type() const {
  // Decode the line/ray flags before interpreting the NNC epsilon coordinate,
  // which distinguishes an included point from a closure point.
  if (is_line()) {
    return LINE;
  }
  if (is_line_or_ray()) {
    return RAY;
  }
  if (is_necessarily_closed()) {
    return POINT;
  }
  else {
    // Checking the value of the epsilon coefficient.
    if (epsilon_coefficient() == 0) {
      return CLOSURE_POINT;
    }
    else {
      return POINT;
    }
  }
}

inline bool
Generator::is_point() const {
  return type() == POINT;
}

inline bool
Generator::is_closure_point() const {
  return type() == CLOSURE_POINT;
}

inline void
Generator::set_is_line() {
  set_is_line_or_equality();
}

inline void
Generator::set_is_ray_or_point() {
  set_is_ray_or_point_or_inequality();
}

inline Coefficient_traits::const_reference
Generator::coefficient(const Variable v) const & {
  if (v.space_dimension() > space_dimension()) {
    throw_dimension_incompatible("coefficient(v)", "v", v);
  }
  return expr.coefficient(v);
}

inline Coefficient_traits::const_reference
Generator::divisor() const & {
  Coefficient_traits::const_reference d = expr.inhomogeneous_term();
  if (!is_ray_or_point() || (d == 0)) {
    throw_invalid_argument("divisor()",
                           "*this is neither a point nor a closure point");
  }
  return d;
}

inline Coefficient_traits::const_reference
Generator::epsilon_coefficient() const {
  PPL_ASSERT(is_not_necessarily_closed());
  return expr.coefficient(Variable(expr.space_dimension() - 1));
}

inline void
Generator::set_epsilon_coefficient(Coefficient_traits::const_reference n) {
  PPL_ASSERT(is_not_necessarily_closed());
  expr.set_coefficient(Variable(expr.space_dimension() - 1), n);
}


inline memory_size_type
Generator::external_memory_in_bytes() const {
  return expr.external_memory_in_bytes();
}

inline memory_size_type
Generator::total_memory_in_bytes() const {
  return sizeof(*this) + external_memory_in_bytes();
}

inline void
Generator::strong_normalize() {
  expr.normalize();
  sign_normalize();
}

inline const Generator&
Generator::zero_dim_point() {
  PPL_ASSERT(zero_dim_point_p != nullptr);
  return *zero_dim_point_p;
}

inline const Generator&
Generator::zero_dim_closure_point() {
  PPL_ASSERT(zero_dim_closure_point_p != nullptr);
  return *zero_dim_closure_point_p;
}

/*! \relates Generator

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The line described by the supplied expression and, where applicable,
  divisor.
*/
inline Generator
line(const Linear_Expression& e, const Representation r) {
  return Generator::line(e, r);
}

/*! \relates Generator

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The ray described by the supplied expression and, where applicable,
  divisor.
*/
inline Generator
ray(const Linear_Expression& e, const Representation r) {
  return Generator::ray(e, r);
}

/*! \relates Generator

  \param e
  The linear expression operand.
  \param d
  The divisor interpreting the expression coefficients as rational
  coordinates.
  \param r
  The sparse or dense storage representation to use.
  \return
  The point described by the supplied expression and, where applicable,
  divisor.
*/
inline Generator
point(const Linear_Expression& e, Coefficient_traits::const_reference d,
      const Representation r) {
  return Generator::point(e, d, r);
}

/*! \relates Generator

  \param r
  The sparse or dense storage representation to use.
  \return
  The point described by the supplied expression and, where applicable,
  divisor.
*/
inline Generator
point(const Representation r) {
  return Generator::point(r);
}

/*! \relates Generator

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The point described by the supplied expression and, where applicable,
  divisor.
*/
inline Generator
point(const Linear_Expression& e, const Representation r) {
  return Generator::point(e, r);
}

/*! \relates Generator

  \param e
  The linear expression operand.
  \param d
  The divisor interpreting the expression coefficients as rational
  coordinates.
  \param r
  The sparse or dense storage representation to use.
  \return
  The closure point described by the supplied expression and, where
  applicable, divisor.
*/
inline Generator
closure_point(const Linear_Expression& e,
              Coefficient_traits::const_reference d,
              const Representation r) {
  return Generator::closure_point(e, d, r);
}

/*! \relates Generator

  \param r
  The sparse or dense storage representation to use.
  \return
  The closure point described by the supplied expression and, where
  applicable, divisor.
*/
inline Generator
closure_point(const Representation r) {
  return Generator::closure_point(r);
}

/*! \relates Generator

  \param e
  The linear expression operand.
  \param r
  The sparse or dense storage representation to use.
  \return
  The closure point described by the supplied expression and, where
  applicable, divisor.
*/
inline Generator
closure_point(const Linear_Expression& e,
              const Representation r) {
  return Generator::closure_point(e, r);
}

/*! \relates Generator

  \param x
  The generator operand.
  \param y
  The generator operand.
  \return
  \c true if the operands compare equal; \c false otherwise.
*/
inline bool
operator==(const Generator& x, const Generator& y) {
  return x.is_equivalent_to(y);
}

inline void
Generator::ascii_dump(std::ostream& s) const {
  // Export the complete expression before the generator-kind and topology
  // tags, preserving distinctions such as a point versus its closure point.

  expr.ascii_dump(s);

  s << " ";

  switch (type()) {
  case Generator::LINE:
    s << "L ";
    break;
  case Generator::RAY:
    s << "R ";
    break;
  case Generator::POINT:
    s << "P ";
    break;
  case Generator::CLOSURE_POINT:
    s << "C ";
    break;
  }
  if (is_necessarily_closed()) {
    s << "(C)";
  }
  else {
    s << "(NNC)";
  }
  s << "\n";
}

inline bool
Generator::ascii_load(std::istream& s) {
  // Read the raw expression before decoding kind and topology. Reinterpret its
  // existing epsilon slot without resizing, then reject kind/divisor combinations
  // that cannot represent a valid generator.
  std::string str;

  if (!expr.ascii_load(s)) {
    return false;
  }

  if (!(s >> str)) {
    return false;
  }
  if (str == "L") {
    set_is_line();
  }
  else if ((str == "R") || (str == "P") || (str == "C")) {
    set_is_ray_or_point();
  }
  else {
    return false;
  }

  std::string str2;

  if (!(s >> str2)) {
    return false;
  }
  // The serialized expression already has its complete coefficient storage.
  // Reinterpret the epsilon column without adding or removing coefficients.
  if (str2 == "(C)") {
    if (is_not_necessarily_closed()) {
      mark_as_necessarily_closed();
    }
  }
  else {
    if (str2 == "(NNC)") {
      if (is_necessarily_closed()) {
        mark_as_not_necessarily_closed();
      }
    }
    else {
      return false;
    }
  }

  const bool nnc = is_not_necessarily_closed();
  if (nnc && expr.space_dimension() == 0) {
    return false;
  }
  const Coefficient& divisor = expr.inhomogeneous_term();
  if (str == "L" || str == "R") {
    if (divisor != 0 || (nnc && epsilon_coefficient() != 0)
        || expr.all_homogeneous_terms_are_zero()) {
      return false;
    }
  }
  else {
    if (divisor <= 0) {
      return false;
    }
    if (nnc) {
      if (str == "P" ? epsilon_coefficient() <= 0
                     : epsilon_coefficient() != 0) {
        return false;
      }
    }
    else if (str == "C") {
      return false;
    }
    else {
      // A necessarily closed point needs no epsilon-coordinate check.
    }
  }

  return OK();
}

inline void
Generator::m_swap(Generator& y) noexcept {
  using std::swap;
  swap(expr, y.expr);
  swap(kind_, y.kind_);
  swap(topology_, y.topology_);
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \relates Generator */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! \brief Evaluates a prevalidated positive-dimensional generator distance.

  Public admission, output/scratch separation and numerical prerequisites must
  already hold. Traverse coordinates in descending order using each divisor.
  Only standard norms on sparse rows may collapse common-zero runs to one
  ordinary zero step, preserving arithmetic order elsewhere, signed zero,
  final workspaces and floating-point exception flags. Other specializations
  receive every coordinate callback.

  @satisfies PPL-SPEC-001653

  \param r
  Receives the computed distance approximation.
  \param x
  The generator operand.
  \param y
  The generator operand.
  \param dir
  The rounding direction and associated checking flags.
  \param tmp0
  Scratch storage for intermediate arithmetic.
  \param tmp1
  Scratch storage for intermediate arithmetic.
  \param tmp2
  Scratch storage for intermediate arithmetic.
  \return
  \c true if the distance is defined for the admitted operands and was
  computed; \c false otherwise.
*/
template <bool Skip_Common_Zero_Runs, typename Specialization,
          typename Temp, typename To>
inline bool
l_m_distance_assign_impl(Checked_Number<To, Extended_Number_Policy>& r,
                         const Generator& x, const Generator& y,
                         const Rounding_Dir dir, Temp& tmp0,
                         Temp& tmp1, Temp& tmp2) {
  // Accumulate the selected norm from exact rational coordinates, using directed
  // rounding for each nonnegative difference and for the final result.
  const dimension_type x_space_dim = x.space_dimension();
  PPL_DIRTY_TEMP(mpq_class, x_coord);
  PPL_DIRTY_TEMP(mpq_class, y_coord);
  PPL_DIRTY_TEMP(mpq_class, x_div);
  PPL_DIRTY_TEMP(mpq_class, y_div);
  assign_r(x_div, x.divisor(), ROUND_NOT_NEEDED);
  assign_r(y_div, y.divisor(), ROUND_NOT_NEEDED);

  assign_r(tmp0, 0, ROUND_NOT_NEEDED);
  // Normalize each coordinate by its divisor before taking the absolute
  // difference; the specialization combines those differences into the norm.
  for (dimension_type i = x_space_dim; i-- > 0; ) {
    if constexpr (Skip_Common_Zero_Runs) {
      Coefficient_traits::const_reference x_coefficient = x.coefficient(Variable(i));
      Coefficient_traits::const_reference y_coefficient = y.coefficient(Variable(i));
      // The support search returns raw coefficient slots, one above variable
      // indices. Set the loop counter so its next decrement reaches the next
      // possibly nonzero variable; the cached zero pair contributes nothing now.
      if ((x_coefficient == 0) && (y_coefficient == 0) && (i != 0)) {
        const dimension_type end = i + 1;
        const dimension_type x_last = x.expression().last_nonzero(1, end);
        const dimension_type y_last = y.expression().last_nonzero(1, end);
        i = std::max((x_last == end) ? dimension_type(0) : x_last,
                     (y_last == end) ? dimension_type(0) : y_last);
      }
      assign_r(x_coord, x_coefficient, ROUND_NOT_NEEDED);
      div_assign_r(x_coord, x_coord, x_div, ROUND_NOT_NEEDED);
      assign_r(y_coord, y_coefficient, ROUND_NOT_NEEDED);
      div_assign_r(y_coord, y_coord, y_div, ROUND_NOT_NEEDED);
    }
    else {
      assign_r(x_coord, x.coefficient(Variable(i)), ROUND_NOT_NEEDED);
      div_assign_r(x_coord, x_coord, x_div, ROUND_NOT_NEEDED);
      assign_r(y_coord, y.coefficient(Variable(i)), ROUND_NOT_NEEDED);
      div_assign_r(y_coord, y_coord, y_div, ROUND_NOT_NEEDED);
    }
    const Temp* tmp1p;
    const Temp* tmp2p;

    // Round the larger coordinate in the requested direction and the smaller
    // one oppositely, retaining a bound on their nonnegative difference.
    if (x_coord > y_coord) {
      maybe_assign(tmp1p, tmp1, x_coord, dir);
      maybe_assign(tmp2p, tmp2, y_coord, inverse(dir));
    }
    else {
      maybe_assign(tmp1p, tmp1, y_coord, dir);
      maybe_assign(tmp2p, tmp2, x_coord, inverse(dir));
    }
    sub_assign_r(tmp1, *tmp1p, *tmp2p, dir);
    if constexpr (Distance_Difference_Needs_Clamp<mpq_class, Temp>::value) {
      // An outward lower approximation can cross zero during conversion.
      // Clamping it to zero preserves a lower bound on a nonnegative distance.
      if (round_down(dir) && (sgn(tmp1) < 0)) {
        assign_r(tmp1, 0, ROUND_NOT_NEEDED);
      }
    }
    PPL_ASSERT(sgn(tmp1) >= 0);
    Specialization::combine(tmp0, tmp1, dir);
  }
  Specialization::finalize(tmp0, dir);
  assign_r(r, tmp0, dir);
  return true;
}

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \relates Generator */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! \brief Dispatches an admitted point distance to its numerical kernel.

    Reject lines, rays and differing dimensions without output/scratch writes.
    Workspaces follow the public separation prerequisites; this dispatcher
    does not dynamically validate their aliases. A zero-dimensional pair
    assigns zero; standard sparse norms may use the zero-run kernel.
    @satisfies PPL-SPEC-001582

  \param r
  Receives the computed distance approximation.
  \param x
  The generator operand.
  \param y
  The generator operand.
  \param dir
  The rounding direction and associated checking flags.
  \param tmp0
  Scratch storage for intermediate arithmetic.
  \param tmp1
  Scratch storage for intermediate arithmetic.
  \param tmp2
  Scratch storage for intermediate arithmetic.
  \return
  \c true if the distance is defined for the admitted operands and was
  computed; \c false otherwise.
*/
template <typename Specialization, typename Temp, typename To>
inline bool
l_m_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                    const Generator& x,
                    const Generator& y,
                    const Rounding_Dir dir,
                    Temp& tmp0,
                    Temp& tmp1,
                    Temp& tmp2) {
  // Generator kind compatibility check: we only compute distances
  // between (closure) points.
  if (x.is_line_or_ray() || y.is_line_or_ray()) {
    return false;
  }
  const dimension_type x_space_dim = x.space_dimension();
  // Dimension-compatibility check.
  if (x_space_dim != y.space_dimension()) {
    return false;
  }

  // All zero-dim generators have distance zero.
  if (x_space_dim == 0) {
    assign_r(r, 0, ROUND_NOT_NEEDED);
    return true;
  }

  if constexpr ((std::is_same_v<Specialization, Rectilinear_Distance_Specialization<Temp>>)
                || (std::is_same_v<Specialization, Euclidean_Distance_Specialization<Temp>>)
                || (std::is_same_v<Specialization, L_Infinity_Distance_Specialization<Temp>>)) {
    // Use the sparse path for sufficiently large, sparsely populated vectors.
    // These are performance-policy thresholds for selecting that algorithm.
    // First dimension considered by the sparse-distance heuristic.
    constexpr dimension_type minimum_sparse_distance_dimension = 64;
    // Denominator limiting the permitted nonzero coordinate fraction.
    constexpr dimension_type sparse_distance_density_denominator = 8;
    if ((x_space_dim >= minimum_sparse_distance_dimension)
        && (x.representation() == SPARSE)
        && (y.representation() == SPARSE)) {
      const dimension_type maximum_nonzero
        = x_space_dim / sparse_distance_density_denominator;
      if ((x.expression().num_zeroes(1, x_space_dim + 1)
             >= (x_space_dim - maximum_nonzero))
          && (y.expression().num_zeroes(1, x_space_dim + 1)
              >= (x_space_dim - maximum_nonzero))) {
        return l_m_distance_assign_impl<true, Specialization>(r, x, y, dir,
                                                               tmp0, tmp1, tmp2);
      }
    }
  }
  return l_m_distance_assign_impl<false, Specialization>(r, x, y, dir,
                                                         tmp0, tmp1, tmp2);
}

/*! \relates Generator
    @satisfies PPL-SPEC-001579
    @satisfies PPL-SPEC-001582 */
template <typename Temp, typename To>
inline bool
rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                            const Generator& x,
                            const Generator& y,
                            const Rounding_Dir dir,
                            Temp& tmp0,
                            Temp& tmp1,
                            Temp& tmp2) {
  // Delegate to the common point-distance traversal with the rectilinear
  // accumulator, retaining its dimension, topology and rounding checks.
  return l_m_distance_assign<Rectilinear_Distance_Specialization<Temp> >
    (r, x, y, dir, tmp0, tmp1, tmp2);
}

/*! \relates Generator
    @satisfies PPL-SPEC-001579
    @satisfies PPL-SPEC-001582 */
template <typename Temp, typename To>
inline bool
rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                            const Generator& x,
                            const Generator& y,
                            const Rounding_Dir dir) {
  // Obtain pooled checked temporaries in the selected accumulator type, then
  // delegate to the overload that shares dimension and rounding checks.
  typedef Checked_Number<Temp, Extended_Number_Policy> Checked_Temp;
  PPL_DIRTY_TEMP(Checked_Temp, tmp0);
  PPL_DIRTY_TEMP(Checked_Temp, tmp1);
  PPL_DIRTY_TEMP(Checked_Temp, tmp2);
  return rectilinear_distance_assign(r, x, y, dir, tmp0, tmp1, tmp2);
}

/*! \relates Generator
    @satisfies PPL-SPEC-001579
    @satisfies PPL-SPEC-001582 */
template <typename To>
inline bool
rectilinear_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                            const Generator& x,
                            const Generator& y,
                            const Rounding_Dir dir) {
  return rectilinear_distance_assign<To, To>(r, x, y, dir);
}

/*! \relates Generator
    @satisfies PPL-SPEC-001580
    @satisfies PPL-SPEC-001582 */
template <typename Temp, typename To>
inline bool
euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                          const Generator& x,
                          const Generator& y,
                          const Rounding_Dir dir,
                          Temp& tmp0,
                          Temp& tmp1,
                          Temp& tmp2) {
  // Select the Euclidean norm accumulator while retaining the common
  // generator-distance traversal, geometry checks and directed rounding.
  return l_m_distance_assign<Euclidean_Distance_Specialization<Temp> >
    (r, x, y, dir, tmp0, tmp1, tmp2);
}

/*! \relates Generator
    @satisfies PPL-SPEC-001580
    @satisfies PPL-SPEC-001582 */
template <typename Temp, typename To>
inline bool
euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                          const Generator& x,
                          const Generator& y,
                          const Rounding_Dir dir) {
  // Obtain pooled checked temporaries, then delegate to the Euclidean-distance
  // overload that accepts reusable accumulator storage.
  typedef Checked_Number<Temp, Extended_Number_Policy> Checked_Temp;
  PPL_DIRTY_TEMP(Checked_Temp, tmp0);
  PPL_DIRTY_TEMP(Checked_Temp, tmp1);
  PPL_DIRTY_TEMP(Checked_Temp, tmp2);
  return euclidean_distance_assign(r, x, y, dir, tmp0, tmp1, tmp2);
}

/*! \relates Generator
    @satisfies PPL-SPEC-001580
    @satisfies PPL-SPEC-001582 */
template <typename To>
inline bool
euclidean_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                          const Generator& x,
                          const Generator& y,
                          const Rounding_Dir dir) {
  return euclidean_distance_assign<To, To>(r, x, y, dir);
}

/*! \relates Generator
    @satisfies PPL-SPEC-001581
    @satisfies PPL-SPEC-001582 */
template <typename Temp, typename To>
inline bool
l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                           const Generator& x,
                           const Generator& y,
                           const Rounding_Dir dir,
                           Temp& tmp0,
                           Temp& tmp1,
                           Temp& tmp2) {
  // Select the maximum-coordinate norm accumulator while retaining the shared
  // geometry validation and directed-rounding traversal.
  return l_m_distance_assign<L_Infinity_Distance_Specialization<Temp> >
    (r, x, y, dir, tmp0, tmp1, tmp2);
}

/*! \relates Generator
    @satisfies PPL-SPEC-001581
    @satisfies PPL-SPEC-001582 */
template <typename Temp, typename To>
inline bool
l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                           const Generator& x,
                           const Generator& y,
                           const Rounding_Dir dir) {
  // Obtain pooled checked temporaries, then delegate to the maximum-distance
  // overload that accepts reusable accumulator storage.
  typedef Checked_Number<Temp, Extended_Number_Policy> Checked_Temp;
  PPL_DIRTY_TEMP(Checked_Temp, tmp0);
  PPL_DIRTY_TEMP(Checked_Temp, tmp1);
  PPL_DIRTY_TEMP(Checked_Temp, tmp2);
  return l_infinity_distance_assign(r, x, y, dir, tmp0, tmp1, tmp2);
}

/*! \relates Generator
    @satisfies PPL-SPEC-001581
    @satisfies PPL-SPEC-001582 */
template <typename To>
inline bool
l_infinity_distance_assign(Checked_Number<To, Extended_Number_Policy>& r,
                           const Generator& x,
                           const Generator& y,
                           const Rounding_Dir dir) {
  return l_infinity_distance_assign<To, To>(r, x, y, dir);
}

/*! \relates Generator

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
inline void
swap(Generator& x, Generator& y) noexcept {
  x.m_swap(y);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_GENERATOR_INLINES_HH)

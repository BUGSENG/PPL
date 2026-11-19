/* Partially_Reduced_Product class implementation:
   non-inline template functions.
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

#ifndef PPL_PARTIALLY_REDUCED_PRODUCT_TEMPLATES_HH
#define PPL_PARTIALLY_REDUCED_PRODUCT_TEMPLATES_HH 1

#include "Grid_Generator_defs.hh"
#include "Grid_Generator_System_defs.hh"
#include "Grid_Generator_System_inlines.hh"
#include "Integer_Overflow.hh"
#include <algorithm>
#include <deque>
#include <cstdint>
#include <limits>
#include <type_traits>

namespace Parma_Polyhedra_Library {

namespace Implementation {
namespace Partially_Reduced_Products {

//! Compares finite integer fractions with positive denominators exactly.
/*! @satisfies PPL-SPEC-001446
  Component bounds must fit their coefficient type; comparison products
  need not. Small native integers use an exact wider carrier. Full-width
  native integers try nonthrowing products before an unbounded fallback.
  Unbounded coefficients retain their ordinary cross-product comparison.

  \param numerator1
  The numerator of the first rational bound.
  \param denominator1
  The denominator of the first rational bound.
  \param numerator2
  The numerator of the second rational bound.
  \param denominator2
  The denominator of the second rational bound.
  \return
  A negative value, zero or a positive value when the first operand compares
  less than, equal to or greater than the second.
*/
template <typename Integer>
inline int
compare_bounds(const Integer& numerator1, const Integer& denominator1,
               const Integer& numerator2, const Integer& denominator2) {
  PPL_ASSERT(denominator1 > 0 && denominator2 > 0);
  using Wrapper = Native_Checked_From_Wrapper<Integer>;
  using Raw = std::remove_cvref_t<decltype(Wrapper::raw_value(numerator1))>;
  if constexpr (std::is_integral_v<Raw>) {
    if constexpr (2 * std::numeric_limits<Raw>::digits
                  <= std::numeric_limits<std::int64_t>::digits) {
      using Carrier = std::conditional_t<
        (2 * std::numeric_limits<Raw>::digits
          <= std::numeric_limits<std::int32_t>::digits),
        std::int32_t, std::int64_t>;
      const Carrier left = Carrier(Wrapper::raw_value(numerator1))
        * Carrier(Wrapper::raw_value(denominator2));
      const Carrier right = Carrier(Wrapper::raw_value(numerator2))
        * Carrier(Wrapper::raw_value(denominator1));
      return (left > right) - (left < right);
    }
    else {
      Raw left, right;
      if (!Checked::Integer_Overflow::mul(Wrapper::raw_value(numerator1),
                                         Wrapper::raw_value(denominator2),
                                         left)
          && !Checked::Integer_Overflow::mul(Wrapper::raw_value(numerator2),
                                            Wrapper::raw_value(denominator1),
                                            right)) {
        return (left > right) - (left < right);
      }
      // Convert the original operands, never an overflowed product.
      PPL_DIRTY_TEMP(mpz_class, left_exact);
      PPL_DIRTY_TEMP(mpz_class, right_exact);
      PPL_DIRTY_TEMP(mpz_class, factor);
      assign_r(left_exact, numerator1, ROUND_NOT_NEEDED);
      assign_r(factor, denominator2, ROUND_NOT_NEEDED);
      left_exact *= factor;
      assign_r(right_exact, numerator2, ROUND_NOT_NEEDED);
      assign_r(factor, denominator1, ROUND_NOT_NEEDED);
      right_exact *= factor;
      return cmp(left_exact, right_exact);
    }
  }
  else {
    const Integer left = numerator1 * denominator2;
    const Integer right = numerator2 * denominator1;
    return cmp(left, right);
  }
}

} // namespace Partially_Reduced_Products
} // namespace Implementation

template <typename D1, typename D2, typename R>
void
Partially_Reduced_Product<D1, D2, R>
::throw_space_dimension_overflow(const char* method,
                                 const char* reason) {
  // Build the product-qualified diagnostic before throwing the dimension
  // overflow as a length error.
  std::ostringstream s;
  s << "PPL::Partially_Reduced_Product::" << method << ":" << std::endl
    << reason << ".";
  throw std::length_error(s.str());
}

template <typename D1, typename D2, typename R>
Constraint_System
Partially_Reduced_Product<D1, D2, R>::constraints() const {
  // Collect constraints from both reduced components to describe their
  // combined constraint approximation.
  reduce();
  Constraint_System cs = d2.constraints();
  const Constraint_System& cs1 = d1.constraints();
  for (const Constraint& current_constraint : std::as_const(cs1)) {
    cs.insert(current_constraint);
  }
  return cs;
}

template <typename D1, typename D2, typename R>
Constraint_System
Partially_Reduced_Product<D1, D2, R>::minimized_constraints() const {
  // Collect constraints from both reduced components. The minimized form
  // uses a polyhedron of the appropriate topology to remove redundancy
  // from the combined approximation.
  reduce();
  Constraint_System cs = d2.constraints();
  const Constraint_System& cs1 = d1.constraints();
  for (const Constraint& current_constraint : std::as_const(cs1)) {
    cs.insert(current_constraint);
  }
  if (cs.has_strict_inequalities()) {
    NNC_Polyhedron ph(cs);
    return ph.minimized_constraints();
  }
  else {
    C_Polyhedron ph(cs);
    return ph.minimized_constraints();
  }
}

template <typename D1, typename D2, typename R>
Congruence_System
Partially_Reduced_Product<D1, D2, R>::congruences() const {
  // Collect congruences from both reduced components to describe their
  // combined congruence approximation.
  reduce();
  Congruence_System cgs = d2.congruences();
  const Congruence_System& cgs1 = d1.congruences();
  for (const Congruence& current_congruence : std::as_const(cgs1)) {
    cgs.insert(current_congruence);
  }
  return cgs;
}

template <typename D1, typename D2, typename R>
Congruence_System
Partially_Reduced_Product<D1, D2, R>::minimized_congruences() const {
  // Collect congruences from both reduced components. A grid can minimize
  // the resulting common congruence approximation.
  reduce();
  Congruence_System cgs = d2.congruences();
  const Congruence_System& cgs1 = d1.congruences();
  for (const Congruence& current_congruence : std::as_const(cgs1)) {
    cgs.insert(current_congruence);
  }
  Grid gr(cgs);
  return gr.minimized_congruences();
}

template <typename D1, typename D2, typename R>
void
Partially_Reduced_Product<D1, D2, R>
::add_recycled_constraints(Constraint_System& cs) {
  // Let the non-recycling component inspect the donor first; only then
  // may the other component steal its contents. If neither can recycle,
  // both receive ordinary copies.
  if (d1.can_recycle_constraint_systems()) {
    d2.refine_with_constraints(cs);
    d1.add_recycled_constraints(cs);
  }
  else {
    if (d2.can_recycle_constraint_systems()) {
      d1.refine_with_constraints(cs);
      d2.add_recycled_constraints(cs);
    }
    else {
      d1.add_constraints(cs);
      d2.add_constraints(cs);
    }
  }
  clear_reduced_flag();
}

template <typename D1, typename D2, typename R>
void
Partially_Reduced_Product<D1, D2, R>
::add_recycled_congruences(Congruence_System& cgs) {
  // Let the non-recycling component inspect the donor first; only then
  // may the other component steal its contents. If neither can recycle,
  // both receive ordinary copies.
  if (d1.can_recycle_congruence_systems()) {
    d2.refine_with_congruences(cgs);
    d1.add_recycled_congruences(cgs);
  }
  else {
    if (d2.can_recycle_congruence_systems()) {
      d1.refine_with_congruences(cgs);
      d2.add_recycled_congruences(cgs);
    }
    else {
      d1.add_congruences(cgs);
      d2.add_congruences(cgs);
    }
  }
  clear_reduced_flag();
}

template <typename D1, typename D2, typename R>
Poly_Gen_Relation
Partially_Reduced_Product<D1, D2, R>
::relation_with(const Generator& g) const {
  // A generator is subsumed only when both component tests accept it;
  // rejection by either component prevents subsumption by their intersection.
  reduce();
  if ((Poly_Gen_Relation::nothing() == d1.relation_with(g))
      || (Poly_Gen_Relation::nothing() == d2.relation_with(g))) {
    return Poly_Gen_Relation::nothing();
  }
  else {
    return Poly_Gen_Relation::subsumes();
  }
}

template <typename D1, typename D2, typename R>
Poly_Con_Relation
Partially_Reduced_Product<D1, D2, R>
::relation_with(const Constraint& c) const {
  // A component can certify inclusion, saturation or disjointness for
  // the intersection. Combine those independent proofs; neither component
  // alone can certify strict intersection of the product.
  reduce();
  Poly_Con_Relation relation1 = d1.relation_with(c);
  Poly_Con_Relation relation2 = d2.relation_with(c);

  Poly_Con_Relation result = Poly_Con_Relation::nothing();

  if (relation1.implies(Poly_Con_Relation::is_included())) {
    result = result && Poly_Con_Relation::is_included();
  }
  else if (relation2.implies(Poly_Con_Relation::is_included())) {
    result = result && Poly_Con_Relation::is_included();
  }
  else {
    // Neither component proves inclusion; leave that relation flag unset.
  }
  if (relation1.implies(Poly_Con_Relation::saturates())) {
    result = result && Poly_Con_Relation::saturates();
  }
  else if (relation2.implies(Poly_Con_Relation::saturates())) {
    result = result && Poly_Con_Relation::saturates();
  }
  else {
    // Neither component proves saturation; leave that relation flag unset.
  }
  if (relation1.implies(Poly_Con_Relation::is_disjoint())) {
    result = result && Poly_Con_Relation::is_disjoint();
  }
  else if (relation2.implies(Poly_Con_Relation::is_disjoint())) {
    result = result && Poly_Con_Relation::is_disjoint();
  }
  else {
    // Neither component proves disjointness; leave that relation flag unset.
  }

  return result;
}

template <typename D1, typename D2, typename R>
Poly_Con_Relation
Partially_Reduced_Product<D1, D2, R>
::relation_with(const Congruence& cg) const {
  // A component can certify inclusion, saturation or disjointness for
  // the intersection. Combine those independent proofs; neither component
  // alone can certify strict intersection of the product.
  reduce();
  Poly_Con_Relation relation1 = d1.relation_with(cg);
  Poly_Con_Relation relation2 = d2.relation_with(cg);

  Poly_Con_Relation result = Poly_Con_Relation::nothing();

  if (relation1.implies(Poly_Con_Relation::is_included())) {
    result = result && Poly_Con_Relation::is_included();
  }
  else if (relation2.implies(Poly_Con_Relation::is_included())) {
    result = result && Poly_Con_Relation::is_included();
  }
  else {
    // Neither component proves inclusion; leave that relation flag unset.
  }
  if (relation1.implies(Poly_Con_Relation::saturates())) {
    result = result && Poly_Con_Relation::saturates();
  }
  else if (relation2.implies(Poly_Con_Relation::saturates())) {
    result = result && Poly_Con_Relation::saturates();
  }
  else {
    // Neither component proves saturation; leave that relation flag unset.
  }
  if (relation1.implies(Poly_Con_Relation::is_disjoint())) {
    result = result && Poly_Con_Relation::is_disjoint();
  }
  else if (relation2.implies(Poly_Con_Relation::is_disjoint())) {
    result = result && Poly_Con_Relation::is_disjoint();
  }
  else {
    // Neither component proves disjointness; leave that relation flag unset.
  }

  return result;
}

template <typename D1, typename D2, typename R>
bool
Partially_Reduced_Product<D1, D2, R>
::maximize(const Linear_Expression& expr,
           Coefficient& sup_n,
           Coefficient& sup_d,
           bool& maximum) const {
  reduce();

  if (is_empty()) {
    return false;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(sup1_n);
  PPL_DIRTY_TEMP_COEFFICIENT(sup1_d);
  PPL_DIRTY_TEMP_COEFFICIENT(sup2_n);
  PPL_DIRTY_TEMP_COEFFICIENT(sup2_d);
  bool maximum1;
  bool maximum2;
  bool r1 = d1.maximize(expr, sup1_n, sup1_d, maximum1);
  bool r2 = d2.maximize(expr, sup2_n, sup2_d, maximum2);
  // If neither is bounded from above, return false.
  if (!r1 && !r2) {
    return false;
  }
  // If only d2 is bounded from above, then use the values for d2.
  if (!r1) {
    sup_n = sup2_n;
    sup_d = sup2_d;
    maximum = maximum2;
    return true;
  }
  // If only d1 is bounded from above, then use the values for d1.
  if (!r2) {
    sup_n = sup1_n;
    sup_d = sup1_d;
    maximum = maximum1;
    return true;
  }
  // If both d1 and d2 are bounded from above, then use the minimum values.
  // For equal bounds, prefer a component where the bound is not attained.
  const int comparison
    = Implementation::Partially_Reduced_Products::compare_bounds(
        sup1_n, sup1_d, sup2_n, sup2_d);
  if (comparison < 0 || (comparison == 0 && maximum2)) {
    sup_n = sup1_n;
    sup_d = sup1_d;
    maximum = maximum1;
  }
  else {
    sup_n = sup2_n;
    sup_d = sup2_d;
    maximum = maximum2;
  }
  return true;
}

template <typename D1, typename D2, typename R>
bool
Partially_Reduced_Product<D1, D2, R>
::minimize(const Linear_Expression& expr,
           Coefficient& inf_n,
           Coefficient& inf_d,
           bool& minimum) const {
  reduce();

  if (is_empty()) {
    return false;
  }
  PPL_ASSERT(reduced);

  PPL_DIRTY_TEMP_COEFFICIENT(inf1_n);
  PPL_DIRTY_TEMP_COEFFICIENT(inf1_d);
  PPL_DIRTY_TEMP_COEFFICIENT(inf2_n);
  PPL_DIRTY_TEMP_COEFFICIENT(inf2_d);
  bool minimum1;
  bool minimum2;
  bool r1 = d1.minimize(expr, inf1_n, inf1_d, minimum1);
  bool r2 = d2.minimize(expr, inf2_n, inf2_d, minimum2);
  // If neither is bounded from below, return false.
  if (!r1 && !r2) {
    return false;
  }
  // If only d2 is bounded from below, then use the values for d2.
  if (!r1) {
    inf_n = inf2_n;
    inf_d = inf2_d;
    minimum = minimum2;
    return true;
  }
  // If only d1 is bounded from below, then use the values for d1.
  if (!r2) {
    inf_n = inf1_n;
    inf_d = inf1_d;
    minimum = minimum1;
    return true;
  }
  // If both d1 and d2 are bounded from below, then use the maximum values.
  // For equal bounds, prefer a component where the bound is not attained.
  const int comparison
    = Implementation::Partially_Reduced_Products::compare_bounds(
        inf1_n, inf1_d, inf2_n, inf2_d);
  if (comparison > 0 || (comparison == 0 && minimum2)) {
    inf_n = inf1_n;
    inf_d = inf1_d;
    minimum = minimum1;
  }
  else {
    inf_n = inf2_n;
    inf_d = inf2_d;
    minimum = minimum2;
  }
  return true;
}

template <typename D1, typename D2, typename R>
bool
Partially_Reduced_Product<D1, D2, R>
::maximize(const Linear_Expression& expr,
           Coefficient& sup_n,
           Coefficient& sup_d,
           bool& maximum,
           Generator& g) const {
  reduce();

  if (is_empty()) {
    return false;
  }
  PPL_ASSERT(reduced);

  PPL_DIRTY_TEMP_COEFFICIENT(sup1_n);
  PPL_DIRTY_TEMP_COEFFICIENT(sup1_d);
  PPL_DIRTY_TEMP_COEFFICIENT(sup2_n);
  PPL_DIRTY_TEMP_COEFFICIENT(sup2_d);
  bool maximum1;
  bool maximum2;
  Generator g1(point());
  Generator g2(point());
  bool r1 = d1.maximize(expr, sup1_n, sup1_d, maximum1, g1);
  bool r2 = d2.maximize(expr, sup2_n, sup2_d, maximum2, g2);
  // If neither is bounded from above, return false.
  if (!r1 && !r2) {
    return false;
  }
  // If only d2 is bounded from above, then use the values for d2.
  if (!r1) {
    sup_n = sup2_n;
    sup_d = sup2_d;
    maximum = maximum2;
    g = g2;
    return true;
  }
  // If only d1 is bounded from above, then use the values for d1.
  if (!r2) {
    sup_n = sup1_n;
    sup_d = sup1_d;
    maximum = maximum1;
    g = g1;
    return true;
  }
  // If both d1 and d2 are bounded from above, then use the minimum values.
  // For equal bounds, prefer a component where the bound is not attained.
  const int comparison
    = Implementation::Partially_Reduced_Products::compare_bounds(
        sup1_n, sup1_d, sup2_n, sup2_d);
  if (comparison < 0 || (comparison == 0 && maximum2)) {
    sup_n = sup1_n;
    sup_d = sup1_d;
    maximum = maximum1;
    g = g1;
  }
  else {
    sup_n = sup2_n;
    sup_d = sup2_d;
    maximum = maximum2;
    g = g2;
  }
  return true;
}

template <typename D1, typename D2, typename R>
bool
Partially_Reduced_Product<D1, D2, R>
::minimize(const Linear_Expression& expr,
           Coefficient& inf_n,
           Coefficient& inf_d,
           bool& minimum,
           Generator& g) const {
  reduce();

  if (is_empty()) {
    return false;
  }
  PPL_ASSERT(reduced);

  PPL_DIRTY_TEMP_COEFFICIENT(inf1_n);
  PPL_DIRTY_TEMP_COEFFICIENT(inf1_d);
  PPL_DIRTY_TEMP_COEFFICIENT(inf2_n);
  PPL_DIRTY_TEMP_COEFFICIENT(inf2_d);
  bool minimum1;
  bool minimum2;
  Generator g1(point());
  Generator g2(point());
  bool r1 = d1.minimize(expr, inf1_n, inf1_d, minimum1, g1);
  bool r2 = d2.minimize(expr, inf2_n, inf2_d, minimum2, g2);
  // If neither is bounded from below, return false.
  if (!r1 && !r2) {
    return false;
  }
  // If only d2 is bounded from below, then use the values for d2.
  if (!r1) {
    inf_n = inf2_n;
    inf_d = inf2_d;
    minimum = minimum2;
    g = g2;
    return true;
  }
  // If only d1 is bounded from below, then use the values for d1.
  if (!r2) {
    inf_n = inf1_n;
    inf_d = inf1_d;
    minimum = minimum1;
    g = g1;
    return true;
  }
  // If both d1 and d2 are bounded from below, then use the maximum values.
  // For equal bounds, prefer a component where the bound is not attained.
  const int comparison
    = Implementation::Partially_Reduced_Products::compare_bounds(
        inf1_n, inf1_d, inf2_n, inf2_d);
  if (comparison > 0 || (comparison == 0 && minimum2)) {
    inf_n = inf1_n;
    inf_d = inf1_d;
    minimum = minimum1;
    g = g1;
  }
  else {
    inf_n = inf2_n;
    inf_d = inf2_d;
    minimum = minimum2;
    g = g2;
  }
  return true;
}

template <typename D1, typename D2, typename R>
inline bool
Partially_Reduced_Product<D1, D2, R>::OK() const {
  return d1.space_dimension() == d2.space_dimension()
    && d1.OK() && d2.OK();
}

template <typename D1, typename D2, typename R>
bool
Partially_Reduced_Product<D1, D2, R>::ascii_load(std::istream& s) {
  const char yes = '+';
  const char no = '-';
  std::string str;
  if (!(s >> str) || (str != "Partially_Reduced_Product")) {
    return false;
  }
  if (!(s >> str)
      || ((str[0] != yes) && (str[0] != no))
      || (str.substr(1) != "reduced")) {
    return false;
  }
  reduced = (str[0] == yes);
  if (!(s >> str) || (str != "Domain")) {
    return false;
  }
  if (!(s >> str) || (str != "1:")) {
    return false;
  }
  if (!d1.ascii_load(s)) {
    return false;
  }
  if (!(s >> str) || (str != "Domain")) {
    return false;
  }
  if (!(s >> str) || (str != "2:")) {
    return false;
  }
  if (!d2.ascii_load(s) || (d1.space_dimension() != d2.space_dimension())) {
    return false;
  }
  // An input marker cannot establish that this policy has been applied.
  clear_reduced_flag();
  return true;
}

template <typename D1, typename D2>
void Smash_Reduction<D1, D2>::product_reduce(D1& d1, D2& d2) {
  using std::swap;
  if (d2.is_empty()) {
    if (!d1.is_empty()) {
      D1 new_d1(d1.space_dimension(), EMPTY);
      swap(d1, new_d1);
    }
  }
  else if (d1.is_empty()) {
    D2 new_d2(d2.space_dimension(), EMPTY);
    swap(d2, new_d2);
  }
  else {
    // Both components are nonempty, so emptiness requires no propagation.
  }
}

template <typename D1, typename D2>
void Constraints_Reduction<D1, D2>::product_reduce(D1& d1, D2& d2) {
  // Share constraint consequences in both directions, propagating
  // newly discovered emptiness before continuing to the other component.
  if (d1.is_empty() || d2.is_empty()) {
    // If one of the components is empty, do the smash reduction and return.
    Parma_Polyhedra_Library::Smash_Reduction<D1, D2> sr;
    sr.product_reduce(d1, d2);
    return;
  }
  else {
    using std::swap;
    dimension_type space_dim = d1.space_dimension();
    d1.refine_with_constraints(d2.minimized_constraints());
    if (d1.is_empty()) {
      D2 new_d2(space_dim, EMPTY);
      swap(d2, new_d2);
      return;
    }
    d2.refine_with_constraints(d1.minimized_constraints());
    if (d2.is_empty()) {
      D1 new_d1(space_dim, EMPTY);
      swap(d1, new_d1);
    }
  }
}

/*! \if Include_Implementation_Details
  \brief Uses finite bounds to select a proper congruence's hyperplanes.

  Require a nonzero modulus and a congruence implied by d1, in the common
  component dimension. Bound its expression over d2, scale the two rational
  extrema to a common denominator and locate the first and last admitted
  multiples. Open extrema exclude a multiple exactly at their endpoint;
  signed remainders must be adjusted in the appropriate direction.

  If exactly one hyperplane can meet the bounds, refine both components with
  its equality. If none can meet them, make both empty and return false.
  Otherwise, including unavailable finite bounds, leave this reduction
  undecided and return true. True does not prove a nonempty intersection or
  complete reduction. All coefficient intermediates must be representable.

  @satisfies PPL-SPEC-001440

  \endif

  \param d1
  The first component domain.
  \param d2
  The second component domain.
  \param cg
  The congruence operand.
  \return
  If exactly one hyperplane can meet the bounds, refine both components with
  its equality. If none can meet them, make both empty and return false.
  Otherwise, including unavailable finite bounds, leave this reduction
  undecided and return true. True does not prove a nonempty intersection or
  complete reduction. All coefficient intermediates must be representable.
*/
template <typename D1, typename D2>
bool shrink_to_congruence_no_check(D1& d1, D2& d2, const Congruence& cg) {
  // It is assumed that cg is a proper congruence.
  PPL_ASSERT(cg.modulus() != 0);
  // It is assumed that cg is satisfied by all points in d1.
  PPL_ASSERT(d1.relation_with(cg) == Poly_Con_Relation::is_included());

  Linear_Expression e(cg.expression());

  // Find the maximum and minimum bounds for the domain element d with the
  // linear expression e.
  PPL_DIRTY_TEMP_COEFFICIENT(max_numer);
  PPL_DIRTY_TEMP_COEFFICIENT(max_denom);
  bool max_included;
  PPL_DIRTY_TEMP_COEFFICIENT(min_numer);
  PPL_DIRTY_TEMP_COEFFICIENT(min_denom);
  if (d2.maximize(e, max_numer, max_denom, max_included)) {
    bool min_included;
    if (d2.minimize(e, min_numer, min_denom, min_included)) {
      // Adjust values to allow for the denominators max_denom and min_denom.
      max_numer *= min_denom;
      min_numer *= max_denom;
      PPL_DIRTY_TEMP_COEFFICIENT(denom);
      PPL_DIRTY_TEMP_COEFFICIENT(mod);
      denom = max_denom * min_denom;
      mod = cg.modulus() * denom;
      // If the difference between the maximum and minimum bounds is more than
      // twice the modulus, then there will be two neighboring hyperplanes
      // defined by cg that are intersected by the domain element d;
      // there is no possible reduction in this case.
      PPL_DIRTY_TEMP_COEFFICIENT(mod2);
      mod2 = 2 * mod;
      if ((max_numer - min_numer < mod2)
          || ((max_numer - min_numer == mod2) && (!max_included || !min_included)))
        {
          PPL_DIRTY_TEMP_COEFFICIENT(shrink_amount);
          PPL_DIRTY_TEMP_COEFFICIENT(max_decreased);
          PPL_DIRTY_TEMP_COEFFICIENT(min_increased);
          // Find the amount by which the maximum value may be decreased.
          shrink_amount = max_numer % mod;
          if (!max_included && (shrink_amount == 0)) {
            shrink_amount = mod;
          }
          if (shrink_amount < 0) {
            shrink_amount += mod;
          }
          max_decreased = max_numer - shrink_amount;
          // Find the amount by which the minimum value may be increased.
          shrink_amount = min_numer % mod;
          if (!min_included && (shrink_amount == 0)) {
            shrink_amount = - mod;
          }
          if (shrink_amount > 0) {
            shrink_amount -= mod;
          }
          min_increased = min_numer - shrink_amount;
          if (max_decreased == min_increased) {
            // The domain element d2 intersects exactly one hyperplane
            // defined by cg, so add the equality to d1 and d2.
            Constraint new_c(denom * e == min_increased);
            d1.refine_with_constraint(new_c);
            d2.refine_with_constraint(new_c);
            return true;
          }
          else {
            if (max_decreased < min_increased) {
              using std::swap;
              // In this case, d intersects no hyperplanes defined by cg,
              // so set d to empty and return false.
              D1 new_d1(d1.space_dimension(), EMPTY);
              swap(d1, new_d1);
              D2 new_d2(d2.space_dimension(), EMPTY);
              swap(d2, new_d2);
              return false;
            }
          }
        }
    }
  }
  return true;
}

template <typename D1, typename D2>
void
Congruences_Reduction<D1, D2>::product_reduce(D1& d1, D2& d2) {
  if (d1.is_empty() || d2.is_empty()) {
    // If one of the components is empty, do the smash reduction and return.
    Parma_Polyhedra_Library::Smash_Reduction<D1, D2> sr;
    sr.product_reduce(d1, d2);
    return;
  }
  // Use the congruences representing d1 to shrink both components.
  const Congruence_System cgs1 = d1.minimized_congruences();
  for (const Congruence& cg1 : std::as_const(cgs1)) {
    if (cg1.is_equality()) {
      d2.refine_with_congruence(cg1);
    }
    else {
      if (!Parma_Polyhedra_Library::
          shrink_to_congruence_no_check(d1, d2, cg1)) {
        // The product is empty.
        return;
      }
    }
  }
  // Use the congruences representing d2 to shrink both components.
  const Congruence_System cgs2 = d2.minimized_congruences();
  for (const Congruence& cg2 : std::as_const(cgs2)) {
    if (cg2.is_equality()) {
      d1.refine_with_congruence(cg2);
    }
    else {
      if (!Parma_Polyhedra_Library::
          shrink_to_congruence_no_check(d2, d1, cg2)) {
        // The product is empty.
        return;
      }
    }
  }
}

template <typename D1, typename D2>
void
Shape_Preserving_Reduction<D1, D2>::product_reduce(D1& d1, D2& d2) {
  // First do the congruences reduction.
  Parma_Polyhedra_Library::Congruences_Reduction<D1, D2> cgr;
  cgr.product_reduce(d1, d2);
  if (d1.is_empty()) {
    return;
  }

  PPL_DIRTY_TEMP_COEFFICIENT(freq_n);
  PPL_DIRTY_TEMP_COEFFICIENT(freq_d);
  PPL_DIRTY_TEMP_COEFFICIENT(val_n);
  PPL_DIRTY_TEMP_COEFFICIENT(val_d);

  // Use the constraints representing d2.
  Constraint_System cs = d2.minimized_constraints();
  Constraint_System refining_cs;
  for (const Constraint& c : std::as_const(cs)) {
    if (c.is_equality()) {
      continue;
    }
    // Check the frequency and value of the linear expression for
    // the constraint `c'.
    Linear_Expression le(c.expression());
    if (!d1.frequency(le, freq_n, freq_d, val_n, val_d)) {
      // Nothing to do.
      continue;
    }
    if (val_n == 0) {
      if (!c.is_strict_inequality()) continue;
      if (freq_n == 0) {
        // The strict facet excludes the whole constant image.
        refining_cs.insert(Linear_Expression(-1) >= 0);
        continue;
      }
      // A strict cut through a discrete level must advance one full
      // period. Keeping a zero residue would retain the excluded level.
      val_n = freq_n;
      val_d = freq_d;
    }
    // Adjust the value of the inhomogeneous term to satisfy
    // the implied congruence.
    else if (val_n < 0) {
      val_n = val_n*freq_d + val_d*freq_n;
      val_d *= freq_d;
    }
    else {
      // A positive residue already gives the next admissible bound.
    }
    le *= val_d;
    le -= val_n;
    refining_cs.insert(le >= 0);
  }
  d2.refine_with_constraints(refining_cs);

  // Use the constraints representing d1.
  cs = d1.minimized_constraints();
  refining_cs.clear();
  for (const Constraint& c : std::as_const(cs)) {
    if (c.is_equality()) {
      // Equalities already shared.
      continue;
    }
    // Check the frequency and value of the linear expression for
    // the constraint `c'.
    Linear_Expression le(c.expression());
    if (!d2.frequency(le, freq_n, freq_d, val_n, val_d)) {
      // Nothing to do.
      continue;
    }
    if (val_n == 0) {
      if (!c.is_strict_inequality()) continue;
      if (freq_n == 0) {
        // The strict facet excludes the whole constant image.
        refining_cs.insert(Linear_Expression(-1) >= 0);
        continue;
      }
      // A strict cut through a discrete level must advance one full
      // period. Keeping a zero residue would retain the excluded level.
      val_n = freq_n;
      val_d = freq_d;
    }
    // Adjust the value of the inhomogeneous term to satisfy
    // the implied congruence.
    else if (val_n < 0) {
      val_n = val_n*freq_d + val_d*freq_n;
      val_d *= freq_d;
    }
    else {
      // A positive residue already gives the next admissible bound.
    }
    le *= val_d;
    le -= val_n;
    refining_cs.insert(le >= 0);
  }
  d1.refine_with_constraints(refining_cs);

  // The reduction may have introduced additional equalities
  // so these must be shared with the other component.
  Parma_Polyhedra_Library::Constraints_Reduction<D1, D2> cr;
  cr.product_reduce(d1, d2);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_PARTIALLY_REDUCED_PRODUCT_TEMPLATES_HH)

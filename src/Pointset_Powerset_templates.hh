/* Pointset_Powerset class implementation: non-inline template functions.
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

#ifndef PPL_POINTSET_POWERSET_TEMPLATES_HH
#define PPL_POINTSET_POWERSET_TEMPLATES_HH 1

#include "Constraint_defs.hh"
#include "Constraint_System_defs.hh"
#include "Constraint_System_inlines.hh"
#include "C_Polyhedron_defs.hh"
#include "NNC_Polyhedron_defs.hh"
#include "Rational_Box.hh"
#include "Variables_Set_defs.hh"
#include "Is_Native.hh"
#include <algorithm>
#include <deque>
#include <optional>
#include <string>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <type_traits>

namespace Parma_Polyhedra_Library {

namespace Implementation {

namespace Pointset_Powersets {

/*! Compile-time strict-affine admission of supported pointset bases.
    An unclassified extension is checked through its own empty base operation.
    @satisfies PPL-SPEC-001415
    @satisfies PPL-SPEC-001416
    @satisfies PPL-SPEC-001419
*/
template <typename PSET>
struct Strict_Affine_Admission { static constexpr int value = -1;
};

template <>
struct Strict_Affine_Admission<C_Polyhedron> : std::false_type {};

template <>
struct Strict_Affine_Admission<NNC_Polyhedron> : std::true_type {};

template <>
struct Strict_Affine_Admission<Grid> : std::true_type {};

template <typename Interval>
struct Strict_Affine_Admission<Box<Interval>> : std::true_type {};

template <typename T>
struct Strict_Affine_Admission<BD_Shape<T>> : std::false_type {};

template <typename T>
struct Strict_Affine_Admission<Octagonal_Shape<T>> : std::false_type {};

/*! \brief Identifies exact library bases whose topological closure is identity.

    Unknown extensions conservatively invalidate their reduction certificate.
    The recognized closed bases need neither mutation nor copy-on-write detachment.
    @satisfies PPL-SPEC-001424
*/
template <typename PSET>
struct Closure_Is_Identity : std::false_type {};
template <>
struct Closure_Is_Identity<C_Polyhedron> : std::true_type {};
template <>
struct Closure_Is_Identity<Grid> : std::true_type {};
template <typename T>
struct Closure_Is_Identity<BD_Shape<T>> : std::true_type {};
template <typename T>
struct Closure_Is_Identity<Octagonal_Shape<T>> : std::true_type {};
template <typename Boundary, typename Info>
struct Closure_Is_Identity<Box<Interval<Boundary, Info>>>
  : std::bool_constant<!Info::store_open> {};

// Preserve reduction only when converting a disjunct to NNC_Polyhedron is
// known to preserve its represented set. Derived/custom domains must prove
// this independently, even when their base class has an exact conversion.
template <typename QH>
struct NNC_Conversion_Is_Exact : public std::false_type {};

template <>
struct NNC_Conversion_Is_Exact<C_Polyhedron> : public std::true_type {};

template <>
struct NNC_Conversion_Is_Exact<NNC_Polyhedron> : public std::true_type {};

// Rational_Box has no discrete restrictions. The NNC Box constructor copies
// its rational endpoints and their openness exactly. Other interval policies
// are deliberately not covered by this specialization.
template <>
struct NNC_Conversion_Is_Exact<Rational_Box> : public std::true_type {};

// These NNC constructors import constraints(), which describes the entire
// shape. For PPL's explicitly supported native/GMP coefficient types,
// numer_denom exports finite bounds exactly; octagonal unary bounds keep
// their factor of two in the integer constraint coefficient.
template <typename T>
struct NNC_Conversion_Is_Exact<BD_Shape<T> > : public Is_Native<T> {
};

template <typename T>
struct NNC_Conversion_Is_Exact<Octagonal_Shape<T> > : public Is_Native<T> {
};

} // namespace Pointset_Powersets

} // namespace Implementation

template <typename PSET>
void
Pointset_Powerset<PSET>::add_disjunct(const PSET& ph) {
  // Append a dimension-compatible disjunct, invalidating omega reduction
  // because it can introduce redundancy with existing elements.
  Pointset_Powerset& x = *this;
  if (x.space_dimension() != ph.space_dimension()) {
    std::ostringstream s;
    s << "PPL::Pointset_Powerset<PSET>::add_disjunct(ph):\n"
      << "this->space_dimension() == " << x.space_dimension() << ", "
      << "ph.space_dimension() == " << ph.space_dimension() << ".";
    throw std::invalid_argument(s.str());
  }
  x.sequence.push_back(Determinate<PSET>(ph));
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <>
template <typename QH>
Pointset_Powerset<NNC_Polyhedron>
::Pointset_Powerset(const Pointset_Powerset<QH>& y,
                    Complexity_Class complexity)
  : Base(), space_dim(y.space_dimension()) {
  if (space_dim > max_space_dimension()) {
    throw std::length_error("PPL::Pointset_Powerset: space dimension overflow.");
  }
  Pointset_Powerset& x = *this;
  {
    typename Pointset_Powerset<QH>::const_iterator i = y.begin();
    for (typename Pointset_Powerset<QH>::const_iterator y_end = y.end();
         i != y_end; ++i) {
      x.sequence.push_back(Determinate<NNC_Polyhedron>
                           (NNC_Polyhedron(i->pointset(), complexity)));

    }
  }
  if constexpr (Implementation::Pointset_Powersets::
                NNC_Conversion_Is_Exact<QH>::value) {
    x.reduced = y.reduced;
  }
  else {
    // An unproved conversion may make incomparable disjuncts comparable.
    // Re-establish omega-reduction in the destination when it is needed.
    x.reduced = false;
  }

  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
template <typename QH>
Pointset_Powerset<PSET>
::Pointset_Powerset(const Pointset_Powerset<QH>& y,
                    Complexity_Class complexity)
  : Base(), space_dim(y.space_dimension()) {
  if (space_dim > max_space_dimension()) {
    throw std::length_error("PPL::Pointset_Powerset: space dimension overflow.");
  }
  Pointset_Powerset& x = *this;
  {
    typename Pointset_Powerset<QH>::const_iterator i = y.begin();
    for (typename Pointset_Powerset<QH>::const_iterator y_end = y.end();
         i != y_end; ++i) {
      x.sequence.push_back(Determinate<PSET>(PSET(i->pointset(), complexity)));
    }
  }
  // Note: this might be non-reduced even when `y' is known to be
  // omega-reduced, because the constructor of PSET may have made
  // different QH elements to become comparable.
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::concatenate_assign(const Pointset_Powerset& y) {
  // Form concatenations of every pair of reduced input disjuncts.
  // Reduce first because the pairwise construction has quadratic cost.
  if (y.space_dim > (max_space_dimension() - space_dim)) {
    throw std::length_error("PPL::Pointset_Powerset: space dimension overflow.");
  }
  Pointset_Powerset& x = *this;
  // Ensure omega-reduction here, since what follows has quadratic complexity.
  x.omega_reduce();
  y.omega_reduce();
  Pointset_Powerset<PSET> new_x(x.space_dim + y.space_dim, EMPTY);
  {
    const_iterator xi = x.begin();
    const_iterator x_end = x.end();
    const_iterator y_begin = y.begin();
    for (const_iterator y_end = y.end(); xi != x_end; ) {
      for (const_iterator yi = y_begin; yi != y_end; ++yi) {
        Det_PSET zi = *xi;
        zi.concatenate_assign(*yi);
        PPL_ASSERT_HEAVY(!zi.is_bottom());
        new_x.sequence.push_back(zi);
      }
      ++xi;
      if ((abandon_expensive_computations != nullptr)
          && (xi != x_end) && (y_begin != y_end)) {
        maybe_abandon();
      }
    }
  }
  swap(x, new_x);
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::add_constraint(const Constraint& c) {
  // Apply the restriction to every disjunct and invalidate omega reduction.
  // Even an empty sequence must validate descriptor dimensions and the
  // base domain's supported constraint or congruence forms.
  if (this->sequence.empty()) {
    if (c.space_dimension() > space_dim) {
      throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
    }
    PSET validation(c.space_dimension(), EMPTY);
    validation.add_constraint(c);
    return;
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().add_constraint(c);
    }
  }
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::refine_with_constraint(const Constraint& c) {
  // Apply the restriction to every disjunct and invalidate omega reduction.
  // Even an empty sequence must validate descriptor dimensions and the
  // base domain's supported constraint or congruence forms.
  if (this->sequence.empty()) {
    if (c.space_dimension() > space_dim) {
      throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
    }
    PSET validation(c.space_dimension(), EMPTY);
    validation.refine_with_constraint(c);
    return;
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().refine_with_constraint(c);
    }
  }
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::add_constraints(const Constraint_System& cs) {
  // Apply the restriction to every disjunct and invalidate omega reduction.
  // Even an empty sequence must validate descriptor dimensions and the
  // base domain's supported constraint or congruence forms.
  if (this->sequence.empty()) {
    if (cs.space_dimension() > space_dim) {
      throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
    }
    PSET validation(cs.space_dimension(), EMPTY);
    validation.add_constraints(cs);
    return;
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().add_constraints(cs);
    }
  }
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::refine_with_constraints(const Constraint_System& cs) {
  // Apply the restriction to every disjunct and invalidate omega reduction.
  // Even an empty sequence must validate descriptor dimensions and the
  // base domain's supported constraint or congruence forms.
  if (this->sequence.empty()) {
    if (cs.space_dimension() > space_dim) {
      throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
    }
    PSET validation(cs.space_dimension(), EMPTY);
    validation.refine_with_constraints(cs);
    return;
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().refine_with_constraints(cs);
    }
  }
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::add_congruence(const Congruence& cg) {
  // Apply the restriction to every disjunct and invalidate omega reduction.
  // Even an empty sequence must validate descriptor dimensions and the
  // base domain's supported constraint or congruence forms.
  if (this->sequence.empty()) {
    if (cg.space_dimension() > space_dim) {
      throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
    }
    PSET validation(cg.space_dimension(), EMPTY);
    validation.add_congruence(cg);
    return;
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().add_congruence(cg);
    }
  }
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::refine_with_congruence(const Congruence& cg) {
  // Apply the restriction to every disjunct and invalidate omega reduction.
  // Even an empty sequence must validate descriptor dimensions and the
  // base domain's supported constraint or congruence forms.
  if (this->sequence.empty()) {
    if (cg.space_dimension() > space_dim) {
      throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
    }
    PSET validation(cg.space_dimension(), EMPTY);
    validation.refine_with_congruence(cg);
    return;
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().refine_with_congruence(cg);
    }
  }
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::add_congruences(const Congruence_System& cgs) {
  // Apply the restriction to every disjunct and invalidate omega reduction.
  // Even an empty sequence must validate descriptor dimensions and the
  // base domain's supported constraint or congruence forms.
  if (this->sequence.empty()) {
    if (cgs.space_dimension() > space_dim) {
      throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
    }
    PSET validation(cgs.space_dimension(), EMPTY);
    validation.add_congruences(cgs);
    return;
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().add_congruences(cgs);
    }
  }
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::refine_with_congruences(const Congruence_System& cgs) {
  // Apply the restriction to every disjunct and invalidate omega reduction.
  // Even an empty sequence must validate descriptor dimensions and the
  // base domain's supported constraint or congruence forms.
  if (this->sequence.empty()) {
    if (cgs.space_dimension() > space_dim) {
      throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
    }
    PSET validation(cgs.space_dimension(), EMPTY);
    validation.refine_with_congruences(cgs);
    return;
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().refine_with_congruences(cgs);
    }
  }
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::unconstrain(const Variable var) {
  // Forget the selected coordinates in every disjunct. Previously
  // incomparable disjuncts may become redundant, so discard the cached
  // omega-reduction result.
  if (var.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: invalid variables.");
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().unconstrain(var);
      x.reduced = false;
    }
  }
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::unconstrain(const Variables_Set& vars) {
  // Forget the selected coordinates in every disjunct. Previously
  // incomparable disjuncts may become redundant, so discard the cached
  // omega-reduction result.
  if (vars.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: invalid variables.");
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().unconstrain(vars);
      x.reduced = false;
    }
  }
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::add_space_dimensions_and_embed(dimension_type m) {
  // Extend every disjunct consistently and update the ambient dimension
  // even when the disjunct sequence is empty.
  if (m > (max_space_dimension() - space_dim)) {
    throw std::length_error("PPL::Pointset_Powerset: space dimension overflow.");
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().add_space_dimensions_and_embed(m);
    }
  }
  x.space_dim += m;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::add_space_dimensions_and_project(dimension_type m) {
  // Extend every disjunct consistently and update the ambient dimension
  // even when the disjunct sequence is empty.
  if (m > (max_space_dimension() - space_dim)) {
    throw std::length_error("PPL::Pointset_Powerset: space dimension overflow.");
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().add_space_dimensions_and_project(m);
    }
  }
  x.space_dim += m;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::remove_space_dimensions(const Variables_Set& vars) {
  // Apply the coordinate removal or mapping to every disjunct and update
  // the ambient dimension. Projection can create new containments between
  // disjuncts, invalidating omega reduction.
  if (vars.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: invalid variables.");
  }
  Pointset_Powerset& x = *this;
  Variables_Set::size_type num_removed = vars.size();
  if (num_removed > 0) {
    {
      Sequence_iterator si = x.sequence.begin();
      for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
        si->pointset().remove_space_dimensions(vars);
        x.reduced = false;
      }
    }
    x.space_dim -= num_removed;
    PPL_ASSERT_HEAVY(x.OK());
  }
}

template <typename PSET>
void
Pointset_Powerset<PSET>
::remove_higher_space_dimensions(dimension_type new_dimension) {
  // Apply the coordinate removal or mapping to every disjunct and update
  // the ambient dimension. Projection can create new containments between
  // disjuncts, invalidating omega reduction.
  if (new_dimension > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: invalid prefix dimension.");
  }
  Pointset_Powerset& x = *this;
  if (new_dimension < x.space_dim) {
    {
      Sequence_iterator si = x.sequence.begin();
      for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
        si->pointset().remove_higher_space_dimensions(new_dimension);
        x.reduced = false;
      }
    }
    x.space_dim = new_dimension;
    PPL_ASSERT_HEAVY(x.OK());
  }
}

template <typename PSET>
template <typename Partial_Function>
void
Pointset_Powerset<PSET>::map_space_dimensions(const Partial_Function& pfunc) {
  // Apply the coordinate removal or mapping to every disjunct and update
  // the ambient dimension. Projection can create new containments between
  // disjuncts, invalidating omega reduction.
  // For an empty sequence, count mapped coordinates without dereferencing
  // a nonexistent first disjunct.
  Pointset_Powerset& x = *this;
  if (x.is_bottom()) {
    dimension_type n = 0;
    for (dimension_type i = x.space_dim; i-- > 0; ) {
      dimension_type new_i;
      if (pfunc.maps(i, new_i)) {
        ++n;
      }
    }
    x.space_dim = n;
  }
  else {
    Sequence_iterator s_begin = x.sequence.begin();
    {
      Sequence_iterator si = s_begin;
      for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
        si->pointset().map_space_dimensions(pfunc);
      }
    }
    x.space_dim = s_begin->pointset().space_dimension();
    x.reduced = false;
  }
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::expand_space_dimension(Variable var,
                                                dimension_type m) {
  // Extend every disjunct consistently and update the ambient dimension
  // even when the disjunct sequence is empty.
  if (var.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: invalid variable.");
  }
  if (m > (max_space_dimension() - space_dim)) {
    throw std::length_error("PPL::Pointset_Powerset: space dimension overflow.");
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().expand_space_dimension(var, m);
    }
  }
  x.space_dim += m;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::fold_space_dimensions(const Variables_Set& vars,
                                               Variable dest) {
  // Apply the coordinate removal or mapping to every disjunct and update
  // the ambient dimension. Projection can create new containments between
  // disjuncts, invalidating omega reduction.
  if ((dest.space_dimension() > space_dim) || (vars.count(dest.id()) != 0)) {
    throw std::invalid_argument("PPL::Pointset_Powerset: invalid fold destination.");
  }
  if (vars.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: invalid variables.");
  }
  Pointset_Powerset& x = *this;
  Variables_Set::size_type num_folded = vars.size();
  if (num_folded > 0) {
    x.reduced = false;
    {
      Sequence_iterator si = x.sequence.begin();
      for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
        si->pointset().fold_space_dimensions(vars, dest);
      }
    }
  }
  x.space_dim -= num_folded;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::affine_image(Variable var,
                                      const Linear_Expression& expr,
                                      Coefficient_traits::const_reference
                                      denominator) {
  if (this->sequence.empty()) {
    if ((var.space_dimension() > space_dim) || (expr.space_dimension() > space_dim) || (denominator == 0)) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid affine arguments.");
    }
    return;
  }
  Pointset_Powerset& x = *this;
  Sequence_iterator si = x.sequence.begin();
  const Sequence_iterator s_end = x.sequence.end();
  if (si != s_end) {
    PPL_DIRTY_TEMP_COEFFICIENT(working_denominator);
    working_denominator = denominator;
    do {
      si->pointset().affine_image(var, expr, working_denominator);
      // Note that the underlying domain can apply conservative approximation:
      // that is why it would not be correct to make the loss of reduction
      // conditional on `var' and `expr'.
      x.reduced = false;
    } while (++si != s_end);
  }
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::affine_preimage(Variable var,
                                         const Linear_Expression& expr,
                                         Coefficient_traits::const_reference
                                         denominator) {
  if (this->sequence.empty()) {
    if ((var.space_dimension() > space_dim) || (expr.space_dimension() > space_dim) || (denominator == 0)) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid affine arguments.");
    }
    return;
  }
  Pointset_Powerset& x = *this;
  Sequence_iterator si = x.sequence.begin();
  const Sequence_iterator s_end = x.sequence.end();
  if (si != s_end) {
    PPL_DIRTY_TEMP_COEFFICIENT(working_denominator);
    working_denominator = denominator;
    do {
      si->pointset().affine_preimage(var, expr, working_denominator);
      // Note that the underlying domain can apply conservative approximation:
      // that is why it would not be correct to make the loss of reduction
      // conditional on `var' and `expr'.
      x.reduced = false;
    } while (++si != s_end);
  }
  PPL_ASSERT_HEAVY(x.OK());
}


template <typename PSET>
void
Pointset_Powerset<PSET>
::generalized_affine_image(const Linear_Expression& lhs,
                           const Relation_Symbol relsym,
                           const Linear_Expression& rhs) {
  // Apply the generalized affine relation to every disjunct. An empty
  // sequence must still validate dimensions and strict-relation support
  // using the base domain's admission policy.
  if (this->sequence.empty()) {
    if ((lhs.space_dimension() > space_dim) || (rhs.space_dimension() > space_dim)) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid affine arguments.");
    }
    if ((relsym != EQUAL) && (relsym != LESS_OR_EQUAL)
        && (relsym != GREATER_OR_EQUAL) && (relsym != LESS_THAN)
        && (relsym != GREATER_THAN)) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid relation.");
    }
    if ((relsym == LESS_THAN) || (relsym == GREATER_THAN)) {
      constexpr int admission = Implementation::Pointset_Powersets::
        Strict_Affine_Admission<PSET>::value;
      if constexpr (admission == 0) {
        throw std::invalid_argument("PPL::Pointset_Powerset: strict relation unsupported.");
      }
      else if constexpr (admission < 0) {
        PSET validation(1, EMPTY);
        validation.generalized_affine_image(Linear_Expression(Variable(0)), relsym, Linear_Expression(0));
      }
      else {
        // The admission trait already guarantees support for this strict image relation.
      }
    }
    return;
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().generalized_affine_image(lhs, relsym, rhs);
      x.reduced = false;
    }
  }
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>
::generalized_affine_preimage(const Linear_Expression& lhs,
                              const Relation_Symbol relsym,
                              const Linear_Expression& rhs) {
  // Apply the generalized affine relation to every disjunct. An empty
  // sequence must still validate dimensions and strict-relation support
  // using the base domain's admission policy.
  if (this->sequence.empty()) {
    if ((lhs.space_dimension() > space_dim) || (rhs.space_dimension() > space_dim)) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid affine arguments.");
    }
    if ((relsym != EQUAL) && (relsym != LESS_OR_EQUAL)
        && (relsym != GREATER_OR_EQUAL) && (relsym != LESS_THAN)
        && (relsym != GREATER_THAN)) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid relation.");
    }
    if ((relsym == LESS_THAN) || (relsym == GREATER_THAN)) {
      constexpr int admission = Implementation::Pointset_Powersets::
        Strict_Affine_Admission<PSET>::value;
      if constexpr (admission == 0) {
        throw std::invalid_argument("PPL::Pointset_Powerset: strict relation unsupported.");
      }
      else if constexpr (admission < 0) {
        PSET validation(1, EMPTY);
        validation.generalized_affine_preimage(Linear_Expression(Variable(0)), relsym, Linear_Expression(0));
      }
      else {
        // The admission trait already guarantees support for this strict preimage relation.
      }
    }
    return;
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().generalized_affine_preimage(lhs, relsym, rhs);
      x.reduced = false;
    }
  }
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>
::generalized_affine_image(Variable var,
                           const Relation_Symbol relsym,
                           const Linear_Expression& expr,
                           Coefficient_traits::const_reference denominator) {
  // Apply the generalized affine relation to every disjunct. An empty
  // sequence must still validate dimensions and strict-relation support
  // using the base domain's admission policy.
  if (this->sequence.empty()) {
    if ((var.space_dimension() > space_dim) || (expr.space_dimension() > space_dim) || (denominator == 0)) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid affine arguments.");
    }
    if ((relsym != EQUAL) && (relsym != LESS_OR_EQUAL)
        && (relsym != GREATER_OR_EQUAL) && (relsym != LESS_THAN)
        && (relsym != GREATER_THAN)) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid relation.");
    }
    if ((relsym == LESS_THAN) || (relsym == GREATER_THAN)) {
      constexpr int admission = Implementation::Pointset_Powersets::
        Strict_Affine_Admission<PSET>::value;
      if constexpr (admission == 0) {
        throw std::invalid_argument("PPL::Pointset_Powerset: strict relation unsupported.");
      }
      else if constexpr (admission < 0) {
        PSET validation(1, EMPTY);
        validation.generalized_affine_image(Variable(0), relsym, Linear_Expression(0), Coefficient_one());
      }
      else {
        // The admission trait already guarantees support for this strict image relation.
      }
    }
    return;
  }
  Pointset_Powerset& x = *this;
  Sequence_iterator si = x.sequence.begin();
  const Sequence_iterator s_end = x.sequence.end();
  if (si != s_end) {
    PPL_DIRTY_TEMP_COEFFICIENT(working_denominator);
    working_denominator = denominator;
    do {
      si->pointset().generalized_affine_image(var, relsym, expr, working_denominator);
      x.reduced = false;
    } while (++si != s_end);
  }
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>
::generalized_affine_preimage(Variable var,
                              const Relation_Symbol relsym,
                              const Linear_Expression& expr,
                              Coefficient_traits::const_reference
                              denominator) {
  // Apply the generalized affine relation to every disjunct. An empty
  // sequence must still validate dimensions and strict-relation support
  // using the base domain's admission policy.
  if (this->sequence.empty()) {
    if ((var.space_dimension() > space_dim) || (expr.space_dimension() > space_dim) || (denominator == 0)) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid affine arguments.");
    }
    if ((relsym != EQUAL) && (relsym != LESS_OR_EQUAL)
        && (relsym != GREATER_OR_EQUAL) && (relsym != LESS_THAN)
        && (relsym != GREATER_THAN)) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid relation.");
    }
    if ((relsym == LESS_THAN) || (relsym == GREATER_THAN)) {
      constexpr int admission = Implementation::Pointset_Powersets::
        Strict_Affine_Admission<PSET>::value;
      if constexpr (admission == 0) {
        throw std::invalid_argument("PPL::Pointset_Powerset: strict relation unsupported.");
      }
      else if constexpr (admission < 0) {
        PSET validation(1, EMPTY);
        validation.generalized_affine_preimage(Variable(0), relsym, Linear_Expression(0), Coefficient_one());
      }
      else {
        // The admission trait already guarantees support for this strict preimage relation.
      }
    }
    return;
  }
  Pointset_Powerset& x = *this;
  Sequence_iterator si = x.sequence.begin();
  const Sequence_iterator s_end = x.sequence.end();
  if (si != s_end) {
    PPL_DIRTY_TEMP_COEFFICIENT(working_denominator);
    working_denominator = denominator;
    do {
      si->pointset().generalized_affine_preimage(var, relsym, expr, working_denominator);
      x.reduced = false;
    } while (++si != s_end);
  }
  PPL_ASSERT_HEAVY(x.OK());
}


template <typename PSET>
void
Pointset_Powerset<PSET>
::bounded_affine_image(Variable var,
                       const Linear_Expression& lb_expr,
                       const Linear_Expression& ub_expr,
                       Coefficient_traits::const_reference denominator) {
  // Transform each disjunct with an owned denominator and invalidate
  // omega reduction. Validate the affine arguments separately when no
  // disjunct is available to perform that check.
  if (this->sequence.empty()) {
    if ((var.space_dimension() > space_dim) || (lb_expr.space_dimension() > space_dim) || (ub_expr.space_dimension() > space_dim) || (denominator == 0)) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid affine arguments.");
    }
    return;
  }
  Pointset_Powerset& x = *this;
  Sequence_iterator si = x.sequence.begin();
  const Sequence_iterator s_end = x.sequence.end();
  if (si != s_end) {
    PPL_DIRTY_TEMP_COEFFICIENT(working_denominator);
    working_denominator = denominator;
    do {
      si->pointset().bounded_affine_image(var, lb_expr, ub_expr, working_denominator);
      x.reduced = false;
    } while (++si != s_end);
  }
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>
::bounded_affine_preimage(Variable var,
                          const Linear_Expression& lb_expr,
                          const Linear_Expression& ub_expr,
                          Coefficient_traits::const_reference denominator) {
  // Transform each disjunct with an owned denominator and invalidate
  // omega reduction. Validate the affine arguments separately when no
  // disjunct is available to perform that check.
  if (this->sequence.empty()) {
    if ((var.space_dimension() > space_dim) || (lb_expr.space_dimension() > space_dim) || (ub_expr.space_dimension() > space_dim) || (denominator == 0)) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid affine arguments.");
    }
    return;
  }
  Pointset_Powerset& x = *this;
  Sequence_iterator si = x.sequence.begin();
  const Sequence_iterator s_end = x.sequence.end();
  if (si != s_end) {
    PPL_DIRTY_TEMP_COEFFICIENT(working_denominator);
    working_denominator = denominator;
    do {
      si->pointset().bounded_affine_preimage(var, lb_expr, ub_expr,
                                            working_denominator);
      x.reduced = false;
    } while (++si != s_end);
  }
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
dimension_type
Pointset_Powerset<PSET>::affine_dimension() const {
  // The affine dimension of the powerset is the affine dimension of
  // the smallest vector space in which it can be embedded.
  const Pointset_Powerset& x = *this;
  C_Polyhedron x_ph(space_dim, EMPTY);

  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      PSET pi(si->pointset());
      if (!pi.is_empty()) {
        C_Polyhedron phi(space_dim);
        const Constraint_System& cs = pi.minimized_constraints();
        for (const Constraint& c : std::as_const(cs)) {
          if (c.is_equality()) {
            phi.add_constraint(c);
          }
        }
        x_ph.poly_hull_assign(phi);
      }
    }
  }

  return x_ph.affine_dimension();
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::is_universe() const {
  const Pointset_Powerset& x = *this;
  // Exploit omega-reduction, if already computed.
  if (x.is_omega_reduced()) {
    return x.size() == 1 && x.begin()->pointset().is_universe();
  }

  // A powerset is universe iff one of its disjuncts is.
  {
    const_iterator x_i = x.begin();
    for (const_iterator x_end = x.end(); x_i != x_end; ++x_i) {
      if (x_i->pointset().is_universe()) {
        // Speculative omega-reduction, if it is worth.
        if (x.size() > 1) {
          Pointset_Powerset<PSET> universe(x.space_dimension(), UNIVERSE);
          Pointset_Powerset& xx = const_cast<Pointset_Powerset&>(x);
          swap(xx, universe);
        }
        return true;
      }
    }
  }
  return false;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::is_empty() const {
  // A union is empty exactly when every stored disjunct is empty; the
  // sequence need not already have removed empty elements.
  const Pointset_Powerset& x = *this;
  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      if (!si->pointset().is_empty()) {
        return false;
      }
    }
  }
  return true;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::is_discrete() const {
  // Check the property on every disjunct; a finite union preserves this
  // property when all of its components have it.
  const Pointset_Powerset& x = *this;
  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      if (!si->pointset().is_discrete()) {
        return false;
      }
    }
  }
  return true;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::is_topologically_closed() const {
  const Pointset_Powerset& x = *this;
  // The powerset must be omega-reduced before checking
  // topological closure.
  x.omega_reduce();
  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      if (!si->pointset().is_topologically_closed()) {
        return false;
      }
    }
  }
  return true;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::is_bounded() const {
  // Check the property on every disjunct; a finite union preserves this
  // property when all of its components have it.
  const Pointset_Powerset& x = *this;
  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      if (!si->pointset().is_bounded()) {
        return false;
      }
    }
  }
  return true;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::constrains(Variable var) const {
  const Pointset_Powerset& x = *this;
  // `var' should be one of the dimensions of the powerset.
  const dimension_type var_space_dim = var.space_dimension();
  if (x.space_dimension() < var_space_dim) {
    std::ostringstream s;
    s << "PPL::Pointset_Powerset<PSET>::constrains(v):\n"
      << "this->space_dimension() == " << x.space_dimension() << ", "
      << "v.space_dimension() == " << var_space_dim << ".";
    throw std::invalid_argument(s.str());
  }
  // omega_reduction needed, since a redundant disjunct may constrain var.
  x.omega_reduce();
  // An empty powerset constrains all variables.
  if (x.is_empty()) {
    return true;
  }
  {
    const_iterator x_i = x.begin();
    for (const_iterator x_end = x.end(); x_i != x_end; ++x_i) {
      if (x_i->pointset().constrains(var)) {
        return true;
      }
    }
  }
  return false;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::is_disjoint_from(const Pointset_Powerset& y) const {
  // Every pair of disjuncts must be disjoint for their two unions to be
  // disjoint. One intersecting pair is a counterexample.
  if (space_dim != y.space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible dimensions.");
  }
  const Pointset_Powerset& x = *this;
  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator x_s_end = x.sequence.end(); si != x_s_end; ++si) {
      const PSET& pi = si->pointset();
      {
        Sequence_const_iterator sj = y.sequence.begin();
        for (Sequence_const_iterator y_s_end = y.sequence.end();
             sj != y_s_end; ++sj) {
          const PSET& pj = sj->pointset();
          if (!pi.is_disjoint_from(pj)) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

template <typename PSET>
void
Pointset_Powerset<PSET>
::drop_some_non_integer_points(const Variables_Set& vars,
                               Complexity_Class complexity) {
  // Tighten each disjunct independently and invalidate omega reduction,
  // since removing noninteger points can change their relative order.
  if (vars.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: invalid variables.");
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().drop_some_non_integer_points(vars, complexity);
    }
  }
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>
::drop_some_non_integer_points(Complexity_Class complexity) {
  // Tighten each disjunct independently and invalidate omega reduction,
  // since removing noninteger points can change their relative order.
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().drop_some_non_integer_points(complexity);
    }
  }
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::topological_closure_assign() {
  // Skip base domains whose closure is the identity. Otherwise close
  // each disjunct and invalidate the previous reduction certificate.
  using Implementation::Pointset_Powersets::Closure_Is_Identity;
  if constexpr (!Closure_Is_Identity<PSET>::value) {
    Pointset_Powerset& x = *this;
    x.reduced = false;
    {
      Sequence_iterator si = x.sequence.begin();
      for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
        si->pointset().topological_closure_assign();
      }
    }
    PPL_ASSERT_HEAVY(x.OK());
  }
}

template <typename PSET>
bool
Pointset_Powerset<PSET>
::intersection_preserving_enlarge_element(PSET& dest) const {
  const Pointset_Powerset& context = *this;
  PPL_ASSERT(context.space_dimension() == dest.space_dimension());
  auto si = context.sequence.begin();
  const auto end = context.sequence.end();
  PPL_ASSERT(si != end);
  auto last = end;
  --last;
  // The first effective context is the original context: intersecting it
  // with an initial universe and intersecting its result with that universe
  // only copy shapes and discard useful cached representations.
  PSET enlarged(dest);
  bool nonempty_intersection
    = enlarged.simplify_using_context_assign(si->pointset());
  bool last_nonempty = nonempty_intersection;
  // Every intermediate enlargement contains the original dest. Once it
  // is contained in dest, later intersections cannot change it. Check only
  // after consecutive potentially nonempty contexts and when more than one
  // context remains, to amortize containment on paths with disjoint tails.
  bool check_fixed_point = false;
  std::optional<PSET> context_i;
  std::optional<PSET> enlarged_i;
  for (++si; si != end; ++si) {
    if (check_fixed_point && si != last && dest.contains(enlarged)) {
      return true;
    }
    if (context_i) {
      *context_i = si->pointset();
    }
    else {
      context_i.emplace(si->pointset());
    }
    context_i->intersection_assign(enlarged);
    // An empty effective context imposes no new restriction on enlarged.
    if (context_i->is_empty()) {
      last_nonempty = false;
      check_fixed_point = false;
      continue;
    }
    if (enlarged_i) {
      *enlarged_i = dest;
    }
    else {
      enlarged_i.emplace(dest);
    }
    const bool current_nonempty
      = enlarged_i->simplify_using_context_assign(*context_i);
    check_fixed_point = last_nonempty && current_nonempty;
    last_nonempty = current_nonempty;
    nonempty_intersection = nonempty_intersection || current_nonempty;
    enlarged.intersection_assign(*enlarged_i);
  }
  swap(dest, enlarged);
  return nonempty_intersection;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>
::simplify_using_context_assign(const Pointset_Powerset& y) {
  Pointset_Powerset& x = *this;
  if (x.space_dimension() != y.space_dimension()) {
    std::ostringstream s;
    s << "PPL::Pointset_Powerset<PSET>::simplify_using_context_assign(y):\n"
      << "this->space_dimension() == " << x.space_dimension() << ", "
      << "y.space_dimension() == " << y.space_dimension() << ".";
    throw std::invalid_argument(s.str());
  }

  // Omega reduction is required.
  // TODO: check whether it would be more efficient to Omega-reduce x
  // during the simplification process: when examining *si, we check
  // if it has been made redundant by any of the elements preceding it
  // (which have been already simplified).
  x.omega_reduce();
  if (x.is_empty()) {
    return false;
  }
  y.omega_reduce();
  if (y.is_empty()) {
    x = y;
    return false;
  }

  const bool singleton_context = (y.size() == 1);
  // Component simplification can enlarge disjuncts or remove them. An
  // interrupted call must not retain the previous reduction certificate.
  x.reduced = false;
  if (singleton_context) {
    // More efficient, special handling of the singleton context case.
    const PSET& y_i = y.sequence.begin()->pointset();
    {
      Sequence_iterator si = x.sequence.begin();
      for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ) {
        PSET& x_i = si->pointset();
        if (x_i.simplify_using_context_assign(y_i)) {
          ++si;
        }
        else {
          // Intersection is empty: drop the disjunct.
          si = x.sequence.erase(si);
        }
      }
    }
  }
  else {
    // The context is not a singleton.
    {
      Sequence_iterator si = x.sequence.begin();
      for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ) {
        if (y.intersection_preserving_enlarge_element(si->pointset())) {
          ++si;
        }
        else {
          // Intersection with `*si' is empty: drop the disjunct.
          si = x.sequence.erase(si);
        }
      }
    }
  }
  PPL_ASSERT_HEAVY(x.OK());
  return !x.sequence.empty();
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::contains(const Pointset_Powerset& y) const {
  // Require a containing receiver disjunct for each donor disjunct.
  // This is the powerset order test; coverage by several receivers
  // together belongs to geometrically_covers().
  if (space_dim != y.space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible dimensions.");
  }
  const Pointset_Powerset& x = *this;
  {
    Sequence_const_iterator si = y.sequence.begin();
    for (Sequence_const_iterator y_s_end = y.sequence.end(); si != y_s_end; ++si) {
      const PSET& pi = si->pointset();
      bool pi_is_contained = false;
      {
        Sequence_const_iterator sj = x.sequence.begin();
        for (Sequence_const_iterator x_s_end = x.sequence.end();
             (sj != x_s_end && !pi_is_contained); ++sj) {
          const PSET& pj = sj->pointset();
          if (pj.contains(pi)) {
            pi_is_contained = true;
          }
        }
      }
      if (!pi_is_contained) {
        return false;
      }
    }
  }
  return true;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::strictly_contains(const Pointset_Powerset& y) const {
  if (space_dim != y.space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible dimensions.");
  }
  /* omega reduction ensures that a disjunct of y cannot be strictly
     contained in one disjunct and also contained but not strictly
     contained in another disjunct of *this */
  const Pointset_Powerset& x = *this;
  x.omega_reduce();
  {
    Sequence_const_iterator si = y.sequence.begin();
    for (Sequence_const_iterator y_s_end = y.sequence.end(); si != y_s_end; ++si) {
      const PSET& pi = si->pointset();
      bool pi_is_strictly_contained = false;
      {
        Sequence_const_iterator sj = x.sequence.begin();
        for (Sequence_const_iterator x_s_end = x.sequence.end();
             (sj != x_s_end && !pi_is_strictly_contained); ++sj) {
          const PSET& pj = sj->pointset();
          if (pj.strictly_contains(pi)) {
            pi_is_strictly_contained = true;
          }
        }
      }
      if (!pi_is_strictly_contained) {
        return false;
      }
    }
  }
  return true;
}

template <typename PSET>
template <typename Cons_or_Congr>
Poly_Con_Relation
Pointset_Powerset<PSET>::relation_with_aux(const Cons_or_Congr& c) const {
  if (c.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
  }
  const Pointset_Powerset& x = *this;

  /* *this is included in c if every disjunct is included in c */
  bool is_included = true;
  /* *this is disjoint with c if every disjunct is disjoint with c */
  bool is_disjoint = true;
  /* *this strictly_intersects with c if:
       - some disjunct strictly intersects with c
     or
       - there exists two disjoints d1 and d2
         such that d1 is included in c and d2 is disjoint with c
  */
  bool is_strictly_intersecting = false;
  bool included_once = false;
  bool disjoint_once = false;
  /* *this saturates c if all disjuncts saturate c */
  bool saturates = true;
  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      Poly_Con_Relation relation_i = si->pointset().relation_with(c);
      if (relation_i.implies(Poly_Con_Relation::is_included())) {
        included_once = true;
      }
      else {
        is_included = false;
      }
      if (relation_i.implies(Poly_Con_Relation::is_disjoint())) {
        disjoint_once = true;
      }
      else {
        is_disjoint = false;
      }
      if (relation_i.implies(Poly_Con_Relation::strictly_intersects())) {
        is_strictly_intersecting = true;
      }
      if (!relation_i.implies(Poly_Con_Relation::saturates())) {
        saturates = false;
      }
    }
  }

  Poly_Con_Relation result = Poly_Con_Relation::nothing();
  if (is_included) {
    result = result && Poly_Con_Relation::is_included();
  }
  if (is_disjoint) {
    result = result && Poly_Con_Relation::is_disjoint();
  }
  if (is_strictly_intersecting
      || (included_once && disjoint_once && !is_included && !is_disjoint)) {
    result = result && Poly_Con_Relation::strictly_intersects();
  }
  if (saturates) {
    result = result && Poly_Con_Relation::saturates();
  }
  return result;
}

template <typename PSET>
Poly_Gen_Relation
Pointset_Powerset<PSET>::relation_with(const Generator& g) const {
  // One accepting disjunct suffices for generator subsumption; if none
  // accepts it, the powerset reports no such relation.
  if (g.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
  }
  const Pointset_Powerset& x = *this;

  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      Poly_Gen_Relation relation_i = si->pointset().relation_with(g);
      if (relation_i.implies(Poly_Gen_Relation::subsumes())) {
        return Poly_Gen_Relation::subsumes();
      }
    }
  }

  return Poly_Gen_Relation::nothing();
}

template <typename PSET>
bool
Pointset_Powerset<PSET>
::bounds_from_above(const Linear_Expression& expr) const {
  // Reduce away redundant and empty disjuncts before checking whether
  // every remaining disjunct bounds the requested affine objective.
  if (expr.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
  }
  const Pointset_Powerset& x = *this;
  x.omega_reduce();
  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      if (!si->pointset().bounds_from_above(expr)) {
        return false;
      }
    }
  }
  return true;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>
::bounds_from_below(const Linear_Expression& expr) const {
  // Reduce away redundant and empty disjuncts before checking whether
  // every remaining disjunct bounds the requested affine objective.
  if (expr.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
  }
  const Pointset_Powerset& x = *this;
  x.omega_reduce();
  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      if (!si->pointset().bounds_from_below(expr)) {
        return false;
      }
    }
  }
  return true;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::maximize(const Linear_Expression& expr,
                                  Coefficient& sup_n,
                                  Coefficient& sup_d,
                                  bool& maximum) const {
  // Take the best finite bound across all nonempty disjuncts. One unbounded
  // disjunct makes the whole objective unbounded; at an equal best value,
  // attainment by any disjunct establishes attainment for the union.
  if (expr.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
  }
  const Pointset_Powerset& x = *this;
  x.omega_reduce();
  if (x.is_empty()) {
    return false;
  }

  bool first = true;

  PPL_DIRTY_TEMP_COEFFICIENT(best_sup_n);
  PPL_DIRTY_TEMP_COEFFICIENT(best_sup_d);
  best_sup_n = 0;
  best_sup_d = 1;
  bool best_max = false;

  PPL_DIRTY_TEMP_COEFFICIENT(iter_sup_n);
  PPL_DIRTY_TEMP_COEFFICIENT(iter_sup_d);
  iter_sup_n = 0;
  iter_sup_d = 1;
  bool iter_max = false;

  PPL_DIRTY_TEMP_COEFFICIENT(tmp);

  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      if (!si->pointset().maximize(expr, iter_sup_n, iter_sup_d, iter_max)) {
        return false;
      }
      else
        if (first) {
          first = false;
          best_sup_n = iter_sup_n;
          best_sup_d = iter_sup_d;
          best_max = iter_max;
        }
        else {
          tmp = (best_sup_n * iter_sup_d) - (iter_sup_n * best_sup_d);
          if (tmp < 0) {
            best_sup_n = iter_sup_n;
            best_sup_d = iter_sup_d;
            best_max = iter_max;
          }
          else if (tmp == 0) {
            best_max = (best_max || iter_max);
          }
          else {
            // This disjunct has a smaller supremum, so retain the current best value.
          }
        }
    }
  }
  sup_n = best_sup_n;
  sup_d = best_sup_d;
  maximum = best_max;
  return true;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::maximize(const Linear_Expression& expr,
                                  Coefficient& sup_n,
                                  Coefficient& sup_d,
                                  bool& maximum,
                                  Generator& g) const {
  // Take the best finite bound across all nonempty disjuncts. One unbounded
  // disjunct makes the whole objective unbounded; at an equal best value,
  // attainment by any disjunct establishes attainment for the union.
  if (expr.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
  }
  const Pointset_Powerset& x = *this;
  x.omega_reduce();
  if (x.is_empty()) {
    return false;
  }

  bool first = true;

  PPL_DIRTY_TEMP_COEFFICIENT(best_sup_n);
  PPL_DIRTY_TEMP_COEFFICIENT(best_sup_d);
  best_sup_n = 0;
  best_sup_d = 1;
  bool best_max = false;
  Generator best_g = point();

  PPL_DIRTY_TEMP_COEFFICIENT(iter_sup_n);
  PPL_DIRTY_TEMP_COEFFICIENT(iter_sup_d);
  iter_sup_n = 0;
  iter_sup_d = 1;
  bool iter_max = false;
  Generator iter_g = point();

  PPL_DIRTY_TEMP_COEFFICIENT(tmp);

  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      if (!si->pointset().maximize(expr,
                                   iter_sup_n, iter_sup_d, iter_max, iter_g)) {
        return false;
      }
      else {
        if (first) {
          first = false;
          best_sup_n = iter_sup_n;
          best_sup_d = iter_sup_d;
          best_max = iter_max;
          best_g = iter_g;
        }
        else {
          tmp = (best_sup_n * iter_sup_d) - (iter_sup_n * best_sup_d);
          if (tmp < 0) {
            best_sup_n = iter_sup_n;
            best_sup_d = iter_sup_d;
            best_max = iter_max;
            best_g = iter_g;
          }
          else if (tmp == 0) {
            if (!best_max && iter_max) {
              best_max = true;
              best_g = iter_g;
            }
          }
          else {
            // This disjunct has a smaller supremum, so retain the current best value and witness.
          }
        }
      }
    }
  }
  sup_n = best_sup_n;
  sup_d = best_sup_d;
  maximum = best_max;
  g = best_g;
  return true;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::minimize(const Linear_Expression& expr,
                                  Coefficient& inf_n,
                                  Coefficient& inf_d,
                                  bool& minimum) const {
  // Take the best finite bound across all nonempty disjuncts. One unbounded
  // disjunct makes the whole objective unbounded; at an equal best value,
  // attainment by any disjunct establishes attainment for the union.
  if (expr.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
  }
  const Pointset_Powerset& x = *this;
  x.omega_reduce();
  if (x.is_empty()) {
    return false;
  }

  bool first = true;

  PPL_DIRTY_TEMP_COEFFICIENT(best_inf_n);
  PPL_DIRTY_TEMP_COEFFICIENT(best_inf_d);
  best_inf_n = 0;
  best_inf_d = 1;
  bool best_min = false;

  PPL_DIRTY_TEMP_COEFFICIENT(iter_inf_n);
  PPL_DIRTY_TEMP_COEFFICIENT(iter_inf_d);
  iter_inf_n = 0;
  iter_inf_d = 1;
  bool iter_min = false;

  PPL_DIRTY_TEMP_COEFFICIENT(tmp);

  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      if (!si->pointset().minimize(expr, iter_inf_n, iter_inf_d, iter_min)) {
        return false;
      }
      else {
        if (first) {
          first = false;
          best_inf_n = iter_inf_n;
          best_inf_d = iter_inf_d;
          best_min = iter_min;
        }
        else {
          tmp = (best_inf_n * iter_inf_d) - (iter_inf_n * best_inf_d);
          if (tmp > 0) {
            best_inf_n = iter_inf_n;
            best_inf_d = iter_inf_d;
            best_min = iter_min;
          }
          else if (tmp == 0) {
            best_min = (best_min || iter_min);
          }
          else {
            // This disjunct has a larger infimum, so retain the current best value.
          }
        }
      }
    }
  }
  inf_n = best_inf_n;
  inf_d = best_inf_d;
  minimum = best_min;
  return true;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::minimize(const Linear_Expression& expr,
                                  Coefficient& inf_n,
                                  Coefficient& inf_d,
                                  bool& minimum,
                                  Generator& g) const {
  // Take the best finite bound across all nonempty disjuncts. One unbounded
  // disjunct makes the whole objective unbounded; at an equal best value,
  // attainment by any disjunct establishes attainment for the union.
  if (expr.space_dimension() > space_dim) {
    throw std::invalid_argument("PPL::Pointset_Powerset: incompatible descriptor dimension.");
  }
  const Pointset_Powerset& x = *this;
  x.omega_reduce();
  if (x.is_empty()) {
    return false;
  }

  bool first = true;

  PPL_DIRTY_TEMP_COEFFICIENT(best_inf_n);
  PPL_DIRTY_TEMP_COEFFICIENT(best_inf_d);
  best_inf_n = 0;
  best_inf_d = 1;
  bool best_min = false;
  Generator best_g = point();

  PPL_DIRTY_TEMP_COEFFICIENT(iter_inf_n);
  PPL_DIRTY_TEMP_COEFFICIENT(iter_inf_d);
  iter_inf_n = 0;
  iter_inf_d = 1;
  bool iter_min = false;
  Generator iter_g = point();

  PPL_DIRTY_TEMP_COEFFICIENT(tmp);

  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      if (!si->pointset().minimize(expr,
                                   iter_inf_n, iter_inf_d, iter_min, iter_g)) {
        return false;
      }
      else {
        if (first) {
          first = false;
          best_inf_n = iter_inf_n;
          best_inf_d = iter_inf_d;
          best_min = iter_min;
          best_g = iter_g;
        }
        else {
          tmp = (best_inf_n * iter_inf_d) - (iter_inf_n * best_inf_d);
          if (tmp > 0) {
            best_inf_n = iter_inf_n;
            best_inf_d = iter_inf_d;
            best_min = iter_min;
            best_g = iter_g;
          }
          else if (tmp == 0) {
            if (!best_min && iter_min) {
              best_min = true;
              best_g = iter_g;
            }
          }
          else {
            // This disjunct has a larger infimum, so retain the current best value and witness.
          }
        }
      }
    }
  }
  inf_n = best_inf_n;
  inf_d = best_inf_d;
  minimum = best_min;
  g = best_g;
  return true;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::contains_integer_point() const {
  // An integer point in any disjunct is an integer point of the union;
  // stop at the first witness-bearing disjunct.
  const Pointset_Powerset& x = *this;
  {
    Sequence_const_iterator si = x.sequence.begin();
    for (Sequence_const_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      if (si->pointset().contains_integer_point()) {
        return true;
      }
    }
  }
  return false;
}

template <typename PSET>
void
Pointset_Powerset<PSET>::wrap_assign(const Variables_Set& vars,
                                     Bounded_Integer_Type_Width w,
                                     Bounded_Integer_Type_Representation r,
                                     Bounded_Integer_Type_Overflow o,
                                     const Constraint_System* cs_p,
                                     unsigned complexity_threshold,
                                     bool wrap_individually) {
  // Wrap each disjunct under the requested integer model and invalidate
  // omega reduction. With no disjuncts, still validate all supplied
  // variable and guard dimensions.
  if (this->sequence.empty()) {
    if ((vars.space_dimension() > space_dim)
        || ((cs_p != nullptr) && (cs_p->space_dimension() > space_dim))) {
      throw std::invalid_argument("PPL::Pointset_Powerset: invalid wrapping dimensions.");
    }
    return;
  }
  Pointset_Powerset& x = *this;
  {
    Sequence_iterator si = x.sequence.begin();
    for (Sequence_iterator s_end = x.sequence.end(); si != s_end; ++si) {
      si->pointset().wrap_assign(vars, w, r, o, cs_p,
                                 complexity_threshold, wrap_individually);
    }
  }
  x.reduced = false;
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
void
Pointset_Powerset<PSET>::pairwise_reduce() {
  // Repeat exact pairwise hull merges until a complete pass deletes no
  // disjunct. Mark merged donors, then rebuild the retained sequence.
  Pointset_Powerset& x = *this;
  // It is wise to omega-reduce before pairwise-reducing.
  x.omega_reduce();

  size_type n = x.size();
  size_type deleted;
  do {
    Pointset_Powerset new_x(x.space_dim, EMPTY);
    std::deque<bool> marked(n, false);
    deleted = 0;
    Sequence_iterator s_begin = x.sequence.begin();
    Sequence_iterator s_end = x.sequence.end();
    unsigned si_index = 0;
    for (Sequence_iterator si = s_begin; si != s_end; ++si, ++si_index) {
      if (marked[si_index]) {
        continue;
      }
      PSET& pi = si->pointset();
      Sequence_const_iterator sj = si;
      unsigned sj_index = si_index;
      for (++sj, ++sj_index; sj != s_end; ++sj, ++sj_index) {
        if (marked[sj_index]) {
          continue;
        }
        const PSET& pj = sj->pointset();
        if (pi.upper_bound_assign_if_exact(pj)) {
          marked[si_index] = true;
          marked[sj_index] = true;
          new_x.add_non_bottom_disjunct_preserve_reduction(pi);
          ++deleted;
          goto next;
        }
      }
    next:
      ;
    }
    iterator new_x_begin = new_x.begin();
    iterator new_x_end = new_x.end();
    unsigned xi_index = 0;
    {
      const_iterator xi = x.begin();
      for (const_iterator x_end = x.end(); xi != x_end; ++xi, ++xi_index) {
        if (!marked[xi_index]) {
          new_x_begin
            = new_x.add_non_bottom_disjunct_preserve_reduction(*xi,
                                                               new_x_begin,
                                                               new_x_end);
        }
      }
    }
    using std::swap;
    swap(x.sequence, new_x.sequence);
    n -= deleted;
  } while (deleted > 0);
  PPL_ASSERT_HEAVY(x.OK());
}

template <typename PSET>
template <typename Widening>
void
Pointset_Powerset<PSET>::
BGP99_heuristics_assign(const Pointset_Powerset& y, Widening widen_fun) {
  // Apply the supplied widening to covering current/previous disjunct
  // pairs, then combine their results with the retained current disjuncts.
  // `x' is the current iteration value.
  Pointset_Powerset& x = *this;

#ifndef NDEBUG
  {
    // We assume that `y' entails `x'.
    const Pointset_Powerset<PSET> x_copy = x;
    const Pointset_Powerset<PSET> y_copy = y;
    PPL_ASSERT_HEAVY(y_copy.definitely_entails(x_copy));
  }
#endif

  size_type n = x.size();
  Pointset_Powerset new_x(x.space_dim, EMPTY);
  std::deque<bool> marked(n, false);
  const_iterator x_begin = x.begin();
  const_iterator x_end = x.end();
  unsigned i_index = 0;
  {
    const_iterator i = x_begin;
    const_iterator y_begin = y.begin();
    for (const_iterator y_end = y.end(); i != x_end; ++i, ++i_index) {
      for (const_iterator j = y_begin; j != y_end; ++j) {
        const PSET& pi = i->pointset();
        const PSET& pj = j->pointset();
        if (pi.contains(pj)) {
          PSET pi_copy = pi;
          widen_fun(pi_copy, pj);
          new_x.add_non_bottom_disjunct_preserve_reduction(pi_copy);
          marked[i_index] = true;
        }
      }
    }
  }
  iterator new_x_begin = new_x.begin();
  iterator new_x_end = new_x.end();
  i_index = 0;
  for (const_iterator i = x_begin; i != x_end; ++i, ++i_index) {
    if (!marked[i_index]) {
      new_x_begin
        = new_x.add_non_bottom_disjunct_preserve_reduction(*i,
                                                           new_x_begin,
                                                           new_x_end);
    }
  }
  using std::swap;
  swap(x.sequence, new_x.sequence);
  PPL_ASSERT_HEAVY(x.OK());
  PPL_ASSERT(x.is_omega_reduced());
}

template <typename PSET>
template <typename Widening>
void
Pointset_Powerset<PSET>::
BGP99_extrapolation_assign(const Pointset_Powerset& y,
                           Widening widen_fun,
                           unsigned max_disjuncts) {
  // Use the BGP99 disjunct-pair heuristic, limiting cardinality first when
  // a nonzero maximum was requested.
  // `x' is the current iteration value.
  Pointset_Powerset& x = *this;

#ifndef NDEBUG
  {
    // We assume that `y' entails `x'.
    const Pointset_Powerset<PSET> x_copy = x;
    const Pointset_Powerset<PSET> y_copy = y;
    PPL_ASSERT_HEAVY(y_copy.definitely_entails(x_copy));
  }
#endif

  x.pairwise_reduce();
  if (max_disjuncts != 0) {
    x.collapse(max_disjuncts);
  }
  x.BGP99_heuristics_assign(y, widen_fun);
}

template <typename PSET>
template <typename Cert>
void
Pointset_Powerset<PSET>::
collect_certificates(std::map<Cert, size_type,
                     typename Cert::Compare>& cert_ms) const {
  // Count one certificate per reduced disjunct, retaining multiplicities
  // when different disjuncts have the same certificate.
  const Pointset_Powerset& x = *this;
  PPL_ASSERT(x.is_omega_reduced());
  PPL_ASSERT(cert_ms.size() == 0);
  {
    const_iterator i = x.begin();
    for (const_iterator end = x.end(); i != end; ++i) {
      Cert ph_cert(i->pointset());
      ++cert_ms[ph_cert];
    }
  }
}

template <typename PSET>
template <typename Cert>
bool
Pointset_Powerset<PSET>::
is_cert_multiset_stabilizing(const std::map<Cert, size_type,
                             typename Cert::Compare>& y_cert_ms) const {
  typedef std::map<Cert, size_type, typename Cert::Compare> Cert_Multiset;
  Cert_Multiset x_cert_ms;
  collect_certificates(x_cert_ms);
  typename Cert_Multiset::const_iterator xi = x_cert_ms.begin();
  typename Cert_Multiset::const_iterator x_cert_ms_end = x_cert_ms.end();
  typename Cert_Multiset::const_iterator yi = y_cert_ms.begin();
  typename Cert_Multiset::const_iterator y_cert_ms_end = y_cert_ms.end();
  while (xi != x_cert_ms_end && yi != y_cert_ms_end) {
    const Cert& xi_cert = xi->first;
    const Cert& yi_cert = yi->first;
    switch (xi_cert.compare(yi_cert)) {
    default:
      // All documented comparison outcomes are handled by the case labels.
      break;
    case 0:
      // xi_cert == yi_cert: check the number of multiset occurrences.
      {
        const size_type& xi_count = xi->second;
        const size_type& yi_count = yi->second;
        if (xi_count == yi_count) {
          // Same number of occurrences: compare the next pair.
          ++xi;
          ++yi;
        }
        else {
          // Different number of occurrences: can decide ordering.
          return xi_count < yi_count;
        }
        break;
      }
    case 1:
      // xi_cert > yi_cert: it is not stabilizing.
      return false;

    case -1:
      // xi_cert < yi_cert: it is stabilizing.
      return true;
    }
  }
  // Here xi == x_cert_ms_end or yi == y_cert_ms_end.
  // Stabilization is achieved if `y_cert_ms' still has other elements.
  return yi != y_cert_ms_end;
}

template <typename PSET>
template <typename Cert, typename Widening>
void
Pointset_Powerset<PSET>::BHZ03_widening_assign(const Pointset_Powerset& y,
                                               Widening widen_fun) {
  // `x' is the current iteration value.
  Pointset_Powerset& x = *this;

#ifndef NDEBUG
  {
    // We assume that `y' entails `x'.
    const Pointset_Powerset<PSET> x_copy = x;
    const Pointset_Powerset<PSET> y_copy = y;
    PPL_ASSERT_HEAVY(y_copy.definitely_entails(x_copy));
  }
#endif

  // First widening technique: do nothing.

  // If `y' is the empty collection, do nothing.
  if (y.size() == 0) {
    return;
  }
  PPL_ASSERT(x.size() > 0);

  // Compute the poly-hull of `x'.
  PSET x_hull(x.space_dim, EMPTY);
  {
    const_iterator i = x.begin();
    for (const_iterator x_end = x.end(); i != x_end; ++i) {
      x_hull.upper_bound_assign(i->pointset());
    }
  }

  // Compute the poly-hull of `y'.
  PSET y_hull(y.space_dim, EMPTY);
  {
    const_iterator i = y.begin();
    for (const_iterator y_end = y.end(); i != y_end; ++i) {
      y_hull.upper_bound_assign(i->pointset());
    }
  }
  // Compute the certificate for `y_hull'.
  const Cert y_hull_cert(y_hull);

  // If the hull is stabilizing, do nothing.
  int hull_stabilization = y_hull_cert.compare(x_hull);
  if (hull_stabilization == 1) {
    return;
  }

  // Multiset ordering is only useful when `y' is not a singleton.
  const bool y_is_not_a_singleton = y.size() > 1;

  // The multiset certificate for `y':
  // we want to be lazy about its computation.
  typedef std::map<Cert, size_type, typename Cert::Compare> Cert_Multiset;
  Cert_Multiset y_cert_ms;
  bool y_cert_ms_computed = false;

  if ((hull_stabilization == 0) && y_is_not_a_singleton) {
    // Collect the multiset certificate for `y'.
    y.collect_certificates(y_cert_ms);
    y_cert_ms_computed = true;
    // If multiset ordering is stabilizing, do nothing.
    if (x.is_cert_multiset_stabilizing(y_cert_ms)) {
      return;
    }
  }

  // Second widening technique: try the BGP99 powerset heuristics.
  Pointset_Powerset<PSET> bgp99_heuristics = x;
  bgp99_heuristics.BGP99_heuristics_assign(y, widen_fun);

  // Compute the poly-hull of `bgp99_heuristics'.
  PSET bgp99_heuristics_hull(x.space_dim, EMPTY);
  {
    const_iterator i = bgp99_heuristics.begin();
    for (const_iterator b_h_end = bgp99_heuristics.end(); i != b_h_end; ++i) {
      bgp99_heuristics_hull.upper_bound_assign(i->pointset());
    }
  }

  // Check for stabilization and, if successful,
  // commit to the result of the extrapolation.
  hull_stabilization = y_hull_cert.compare(bgp99_heuristics_hull);
  if (hull_stabilization == 1) {
    // The poly-hull is stabilizing.
    swap(x, bgp99_heuristics);
    return;
  }
  else if ((hull_stabilization == 0) && y_is_not_a_singleton) {
    // If not already done, compute multiset certificate for `y'.
    if (!y_cert_ms_computed) {
      y.collect_certificates(y_cert_ms);
      y_cert_ms_computed = true;
    }
    if (bgp99_heuristics.is_cert_multiset_stabilizing(y_cert_ms)) {
      swap(x, bgp99_heuristics);
      return;
    }
    // Third widening technique: pairwise-reduction on `bgp99_heuristics'.
    // Note that pairwise-reduction does not affect the computation
    // of the poly-hulls, so that we only have to check the multiset
    // certificate relation.
    Pointset_Powerset<PSET> reduced_bgp99_heuristics(bgp99_heuristics);
    reduced_bgp99_heuristics.pairwise_reduce();
    if (reduced_bgp99_heuristics.is_cert_multiset_stabilizing(y_cert_ms)) {
      swap(x, reduced_bgp99_heuristics);
      return;
    }
  }
  else {
    // The certificate does not select these widening heuristics; try the next technique.
  }

  // Fourth widening technique: this is applicable only when
  // `y_hull' is a proper subset of `bgp99_heuristics_hull'.
  if (bgp99_heuristics_hull.strictly_contains(y_hull)) {
    // Compute (y_hull \widen bgp99_heuristics_hull).
    PSET ph = bgp99_heuristics_hull;
    widen_fun(ph, y_hull);
    // Compute the difference between `ph' and `bgp99_heuristics_hull'.
    ph.difference_assign(bgp99_heuristics_hull);
    x.add_disjunct(ph);
    return;
  }

  // Fall back to the computation of the poly-hull.
  Pointset_Powerset<PSET> x_hull_singleton(x.space_dim, EMPTY);
  x_hull_singleton.add_disjunct(x_hull);
  swap(x, x_hull_singleton);
}

/*!
  @satisfies PPL-SPEC-001431 */
template <typename PSET>
void
Pointset_Powerset<PSET>::ascii_dump(std::ostream& s) const {
  // Serialize the stored disjunct count and ambient dimension before
  // each base-domain record, including the dimension of an empty sequence.
  const Pointset_Powerset& x = *this;
  s << "size " << x.size()
    << "\nspace_dim " << x.space_dim
    << "\n";
  {
    const_iterator xi = x.begin();
    for (const_iterator x_end = x.end(); xi != x_end; ++xi) {
      xi->pointset().ascii_dump(s);
    }
  }
}

PPL_OUTPUT_TEMPLATE_DEFINITIONS(PSET, Pointset_Powerset<PSET>)

template <typename PSET>
bool
Pointset_Powerset<PSET>::ascii_load(std::istream& s) {
  // Read the ambient dimension independently of the disjunct count, then
  // load dimension-compatible base records into the replacement sequence.
  Pointset_Powerset& x = *this;
  std::string str;

  if (!(s >> str) || (str != "size")) {
    return false;
  }

  size_type sz;

  s >> std::ws;
  if ((s.peek() == '-') || !(s >> sz)) {
    return false;
  }

  if (!(s >> str) || (str != "space_dim")) {
    return false;
  }

  dimension_type loaded_dimension;
  s >> std::ws;
  if ((s.peek() == '-') || !(s >> loaded_dimension)
      || (loaded_dimension > max_space_dimension())) {
    return false;
  }

  Pointset_Powerset new_x(loaded_dimension, EMPTY);
  while (sz-- > 0) {
    PSET ph;
    if (!ph.ascii_load(s) || (ph.space_dimension() != loaded_dimension)) {
      return false;
    }
    new_x.add_disjunct(ph);
  }
  swap(x, new_x);

  // Check invariants.
  PPL_ASSERT_HEAVY(x.OK());
  return true;
}

template <typename PSET>
bool
Pointset_Powerset<PSET>::OK() const {
  // Check that every disjunct has the ambient dimension, then delegate
  // sequence and reduction invariants to the base powerset.
  const Pointset_Powerset& x = *this;
  {
    const_iterator xi = x.begin();
    for (const_iterator x_end = x.end(); xi != x_end; ++xi) {
      const PSET& pi = xi->pointset();
      if (pi.space_dimension() != x.space_dim) {
#ifndef NDEBUG
        std::cerr << "Space dimension mismatch: is " << pi.space_dimension()
                  << " in an element of the sequence,\nshould be "
                  << x.space_dim << "."
                  << std::endl;
#endif
        return false;
      }
    }
  }
  return x.Base::OK();
}

namespace Implementation {

namespace Pointset_Powersets {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief Splits the remaining polyhedron at one inequality.

  c must be an admitted inequality, not an equality. Retain the part
  satisfying c in pset and append its nonempty complementary part to r as
  an NNC polyhedron. Use a non-strict complement for a strict cut, and a
  strict complement otherwise. The caller splits equalities into two cuts.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename PSET>
void
linear_partition_aux(const Constraint& c,
                     PSET& pset,
                     Pointset_Powerset<NNC_Polyhedron>& r) {
  const Linear_Expression le(c.expression());
  const Constraint& neg_c = c.is_strict_inequality() ? (le <= 0) : (le < 0);
  NNC_Polyhedron nnc_ph_pset(pset);
  nnc_ph_pset.add_constraint(neg_c);
  if (!nnc_ph_pset.is_empty()) {
    r.add_disjunct(nnc_ph_pset);
  }
  pset.add_constraint(c);
}

} // namespace Pointset_Powersets

} // namespace Implementation


/*! \ingroup PPL_CXX_interface
    @satisfies PPL-SPEC-001429
*/
template <typename PSET>
std::pair<PSET, Pointset_Powerset<NNC_Polyhedron> >
linear_partition(const PSET& p, const PSET& q) {
  using Implementation::Pointset_Powersets::linear_partition_aux;

  Pointset_Powerset<NNC_Polyhedron> r(p.space_dimension(), EMPTY);
  PSET pset = q;
  const Constraint_System& p_constraints = p.constraints();
  // Each new residue is cut from the surviving part of q, so it is
  // disjoint from every residue removed by an earlier constraint.
  for (const Constraint& c : std::as_const(p_constraints)) {
    if (c.is_equality()) {
      const Linear_Expression le(c.expression());
      linear_partition_aux(le <= 0, pset, r);
      linear_partition_aux(le >= 0, pset, r);
    }
    else {
      linear_partition_aux(c, pset, r);
    }
  }
  return std::make_pair(pset, r);
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_POINTSET_POWERSET_TEMPLATES_HH)

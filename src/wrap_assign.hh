/* Generic implementation of the wrap_assign() function.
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

#ifndef PPL_WRAP_ASSIGN_HH
#define PPL_WRAP_ASSIGN_HH 1

#include "globals_defs.hh"
#include "Coefficient_defs.hh"
#include "Variable_defs.hh"
#include "Constraint_System_defs.hh"
#include "assertions.hh"
#include <utility>
#include <ranges>

namespace Parma_Polyhedra_Library {

namespace Implementation {

/*!
  @satisfies PPL-SPEC-001225
*/
struct Wrap_Dim_Translations {
  Variable var;
  Coefficient first_quadrant;
  Coefficient last_quadrant;
  /*!
    @satisfies PPL-SPEC-001225 */
  Wrap_Dim_Translations(Variable v,
                        Coefficient_traits::const_reference f,
                        Coefficient_traits::const_reference l)
    : var(v), first_quadrant(f), last_quadrant(l) {
  }
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Stores the per-coordinate bounded-integer translations used by
    guarded interval wrapping.
  @satisfies PPL-SPEC-001041
  @satisfies PPL-SPEC-001042
*/
#endif
/* @satisfies PPL-SPEC-001041
   @satisfies PPL-SPEC-001042 */
typedef std::vector<Wrap_Dim_Translations> Wrap_Translations;
/*! Wraps translated coordinates independently.
  @satisfies PPL-SPEC-001225

  \param pointset
  The pointset represented by the disjunct.
  \param vars
  The set of space dimensions selected for the operation.
  \param first
  The iterator at the beginning of the input range.
  \param end
  The past-the-end index of the selected half-open range.
  \param w
  The bit width of the bounded-integer representation.
  \param min_value
  The minimum admitted value.
  \param max_value
  The maximum admitted value.
  \param cs
  The constraint system operand.
  \param tmp1
  Scratch storage for intermediate arithmetic.
  \param tmp2
  Scratch storage for intermediate arithmetic.
*/
template <typename PSET>
void
wrap_assign_ind(PSET& pointset,
                Variables_Set& vars,
                Wrap_Translations::const_iterator first,
                Wrap_Translations::const_iterator end,
                Bounded_Integer_Type_Width w,
                Coefficient_traits::const_reference min_value,
                Coefficient_traits::const_reference max_value,
                const Constraint_System& cs,
                Coefficient& tmp1,
                Coefficient& tmp2) {
  const dimension_type space_dim = pointset.space_dimension();
  for (const auto& wrap_dim_translations : std::ranges::subrange{first, end}) {
    const Variable x(wrap_dim_translations.var);
    const Coefficient& first_quadrant = wrap_dim_translations.first_quadrant;
    const Coefficient& last_quadrant = wrap_dim_translations.last_quadrant;
    Coefficient& quadrant = tmp1;
    Coefficient& shift = tmp2;
    PSET hull(space_dim, EMPTY);
    for (quadrant = first_quadrant; quadrant <= last_quadrant; ++quadrant) {
      PSET p(pointset);
      if (quadrant != 0) {
        mul_2exp_assign(shift, quadrant, static_cast<unsigned int>(w));
        p.affine_image(x, x - shift, 1);
      }
      // `x' has just been wrapped.
      (void) vars.erase(x.id());

      // Refine `p' with all the constraints in `cs' not depending
      // on variables in `vars'.
      if (vars.empty()) {
        p.refine_with_constraints(cs);
      }
      else {
        for (const Constraint& current_constraint : std::as_const(cs)) {
          const dimension_type guard_space_dim = current_constraint.space_dimension();
          bool all_zeroes = true;
          if (vars.space_dimension() <= guard_space_dim) {
            all_zeroes = current_constraint.expression().all_zeroes(vars);
          }
          else {
            // Variables beyond the guard's dimension have zero coefficients.
            for (auto k = vars.begin(),
                   vars_end = vars.end();
                 (k != vars_end) && (*k < guard_space_dim); ++k) {
              if (current_constraint.coefficient(Variable(*k)) != 0) {
                all_zeroes = false;
                break;
              }
            }
          }
          if (all_zeroes) {
            // `current_constraint' does not depend on variables in `vars'.
            p.refine_with_constraint(current_constraint);
          }
        }
      }
      p.refine_with_constraint(min_value <= x);
      p.refine_with_constraint(x <= max_value);
      hull.upper_bound_assign(p);
    }
    pointset.m_swap(hull);
  }
}
/*! \if Include_Implementation_Details
  \brief Joins the guarded slices for every remaining joint quadrant choice.

  Recurse through the stable translation range, shifting each selected
  coordinate by its quadrant times 2^w. At a leaf refine the copied source
  with the optional result guard and all selected machine-range bounds,
  then join it into dest. Source/translation/guard storage must remain
  independent of mutated destination and scratch storage. Numerical and
  pointset-operation prerequisites apply to every slice.

  @satisfies PPL-SPEC-001225

  \endif

  \param dest
  The destination object or storage.
  \param src
  The source object or storage.
  \param vars
  The set of space dimensions selected for the operation.
  \param first
  The iterator at the beginning of the input range.
  \param end
  The past-the-end index of the selected half-open range.
  \param w
  The bit width of the bounded-integer representation.
  \param min_value
  The minimum admitted value.
  \param max_value
  The maximum admitted value.
  \param cs_p
  The pointer to the constraint system retained by the operation.
  \param tmp
  Scratch storage for intermediate values.
*/
template <typename PSET>
void
wrap_assign_col(PSET& dest,
                const PSET& src,
                const Variables_Set& vars,
                Wrap_Translations::const_iterator first,
                Wrap_Translations::const_iterator end,
                Bounded_Integer_Type_Width w,
                Coefficient_traits::const_reference min_value,
                Coefficient_traits::const_reference max_value,
                const Constraint_System* cs_p,
                Coefficient& tmp) {
  if (first == end) {
    PSET p(src);
    if (cs_p != nullptr) {
      p.refine_with_constraints(*cs_p);
    }
    for (const dimension_type variable_id : std::as_const(vars)) {
      const Variable x(variable_id);
      p.refine_with_constraint(min_value <= x);
      p.refine_with_constraint(x <= max_value);
    }
    dest.upper_bound_assign(p);
  }
  else {
    const Wrap_Dim_Translations& wrap_dim_translations = *first;
    const Variable x(wrap_dim_translations.var);
    const Coefficient& first_quadrant = wrap_dim_translations.first_quadrant;
    const Coefficient& last_quadrant = wrap_dim_translations.last_quadrant;
    Coefficient& shift = tmp;
    PPL_DIRTY_TEMP_COEFFICIENT(quadrant);
    for (quadrant = first_quadrant; quadrant <= last_quadrant; ++quadrant) {
      if (quadrant != 0) {
        mul_2exp_assign(shift, quadrant, static_cast<unsigned int>(w));
        PSET p(src);
        p.affine_image(x, x - shift, 1);
        wrap_assign_col(dest, p, vars, first+1, end, w, min_value, max_value,
                        cs_p, tmp);
      }
      else {
        wrap_assign_col(dest, src, vars, first+1, end, w, min_value, max_value,
                        cs_p, tmp);
      }
    }
  }
}
/*! \if Include_Implementation_Details
  \brief Encloses selected-integer outcomes under the modeled overflow policy.

  Require named width, representation and overflow values; guard coefficients
  may depend only on selected coordinates. Validate dimensions before empty
  shortcuts. Wrapping enumerates translations when affordable, individually
  or jointly; unbounded ranges or excessive combinations may lose relations
  by unconstraining coordinates and imposing the full machine range.

  OVERFLOW_IMPOSSIBLE can discard overflowing inputs; OVERFLOW_UNDEFINED
  allows the full modeled result range for them. Apply the guard to resulting
  coordinates. No least-hull guarantee or complete integer filtering follows.
  Machine limits, quadrant arithmetic, translations and all chosen pointset
  operations must satisfy their backend range/FPU/initialization conditions.

  @satisfies PPL-SPEC-001225

  \endif

  \param pointset
  The pointset represented by the disjunct.
  \param vars
  The set of space dimensions selected for the operation.
  \param w
  The bit width of the bounded-integer representation.
  \param r
  The sparse or dense storage representation to use.
  \param o
  The other operand.
  \param cs_p
  The pointer to the constraint system retained by the operation.
  \param complexity_threshold
  The complexity limit used to select the wrapping algorithm.
  \param wrap_individually
  Whether each selected variable is wrapped independently.
  \param class_name
  The class name included in the diagnostic.
*/
template <typename PSET>
void
wrap_assign(PSET& pointset,
            const Variables_Set& vars,
            const Bounded_Integer_Type_Width w,
            const Bounded_Integer_Type_Representation r,
            const Bounded_Integer_Type_Overflow o,
            const Constraint_System* cs_p,
            const unsigned complexity_threshold,
            const bool wrap_individually,
            const char* class_name) {
  // We must have cs_p->space_dimension() <= vars.space_dimension()
  //         and  vars.space_dimension() <= pointset.space_dimension().

  // Dimension-compatibility check of `*cs_p', if any.
  if (cs_p != nullptr) {
    const dimension_type vars_space_dim = vars.space_dimension();
    if (cs_p->space_dimension() > vars_space_dim) {
      std::ostringstream s;
      s << "PPL::" << class_name << "::wrap_assign(..., cs_p, ...):"
        << std::endl
        << "vars.space_dimension() == " << vars_space_dim
        << ", cs_p->space_dimension() == " << cs_p->space_dimension() << ".";
      throw std::invalid_argument(s.str());
    }

#ifndef NDEBUG
    // Check that all variables upon which `*cs_p' depends are in `vars'.
    // An assertion is violated otherwise.
    const Constraint_System cs = *cs_p;
    const dimension_type cs_space_dim = cs.space_dimension();
    Variables_Set::const_iterator vars_end = vars.end();
    for (const Constraint& c : std::as_const(cs)) {
      for (dimension_type d = cs_space_dim; d-- > 0; ) {
        PPL_ASSERT(c.coefficient(Variable(d)) == 0
                   || vars.find(d) != vars_end);
      }
    }
#endif
  }

  // Wrapping no variable only requires refining with *cs_p, if any.
  if (vars.empty()) {
    if (cs_p != nullptr) {
      pointset.refine_with_constraints(*cs_p);
    }
    return;
  }

  // Dimension-compatibility check of `vars'.
  const dimension_type space_dim = pointset.space_dimension();
  if (vars.space_dimension() > space_dim) {
    std::ostringstream s;
    s << "PPL::" << class_name << "::wrap_assign(vs, ...):" << std::endl
      << "this->space_dimension() == " << space_dim
      << ", required space dimension == " << vars.space_dimension() << ".";
    throw std::invalid_argument(s.str());
  }

  // Wrapping an empty polyhedron is a no-op.
  if (pointset.is_empty()) {
    return;
  }
  // Set `min_value' and `max_value' to the minimum and maximum values
  // a variable of width `w' and signedness `s' can take.
  PPL_DIRTY_TEMP_COEFFICIENT(min_value);
  PPL_DIRTY_TEMP_COEFFICIENT(max_value);
  if (r == UNSIGNED) {
    min_value = 0;
    mul_2exp_assign(max_value, Coefficient_one(), static_cast<unsigned int>(w));
    --max_value;
  }
  else {
    PPL_ASSERT(r == SIGNED_2_COMPLEMENT);
    mul_2exp_assign(max_value, Coefficient_one(), static_cast<unsigned int>(w - 1));
    neg_assign(min_value, max_value);
    --max_value;
  }

  // If we are wrapping variables collectively, the ranges for the
  // required translations are saved in `translations' instead of being
  // immediately applied.
  Wrap_Translations translations;

  // Dimensions subject to translation are added to this set if we are
  // wrapping collectively or if `cs_p' is non null.
  Variables_Set dimensions_to_be_translated;

  // This will contain a lower bound to the number of abstractions
  // to be joined in order to obtain the collective wrapping result.
  // As soon as this exceeds `complexity_threshold', counting will be
  // interrupted and the full range will be the result of wrapping
  // any dimension that is not fully contained in quadrant 0.
  unsigned collective_wrap_complexity = 1;

  // This flag signals that the maximum complexity for collective
  // wrapping as been exceeded.
  bool collective_wrap_too_complex = false;

  if (!wrap_individually) {
    translations.reserve(space_dim);
  }

  // We use `full_range_bounds' to delay conversions whenever
  // this delay does not negatively affect precision.
  Constraint_System full_range_bounds;

  PPL_DIRTY_TEMP_COEFFICIENT(l_n);
  PPL_DIRTY_TEMP_COEFFICIENT(l_d);
  PPL_DIRTY_TEMP_COEFFICIENT(u_n);
  PPL_DIRTY_TEMP_COEFFICIENT(u_d);

  for (const dimension_type variable_id : std::as_const(vars)) {

    const Variable x(variable_id);

    bool extremum{};

    if (!pointset.minimize(x, l_n, l_d, extremum)) {
    set_full_range:
      pointset.unconstrain(x);
      full_range_bounds.insert(min_value <= x);
      full_range_bounds.insert(x <= max_value);
      continue;
    }

    if (!pointset.maximize(x, u_n, u_d, extremum)) {
      goto set_full_range;
    }

    (void) div_assign_r(l_n, l_n, l_d, ROUND_DOWN);
    (void) div_assign_r(u_n, u_n, u_d, ROUND_DOWN);
    l_n -= min_value;
    u_n -= min_value;
    (void) div_2exp_assign_r(l_n, l_n, static_cast<unsigned int>(w), ROUND_DOWN);
    (void) div_2exp_assign_r(u_n, u_n, static_cast<unsigned int>(w), ROUND_DOWN);
    Coefficient& first_quadrant = l_n;
    const Coefficient& last_quadrant = u_n;

    // Special case: this variable does not need wrapping.
    if ((first_quadrant == 0) && (last_quadrant == 0)) {
      continue;
    }

    // If overflow is impossible, try not to add useless constraints.
    if (o == OVERFLOW_IMPOSSIBLE) {
      if (first_quadrant < 0) {
        full_range_bounds.insert(min_value <= x);
      }
      if (last_quadrant > 0) {
        full_range_bounds.insert(x <= max_value);
      }
      continue;
    }

    if ((o == OVERFLOW_UNDEFINED) || collective_wrap_too_complex) {
      goto set_full_range;
    }

    Coefficient& quadrants = u_d;
    quadrants = last_quadrant - first_quadrant + 1;

    PPL_UNINITIALIZED(unsigned, extension);
    Result res = assign_r(extension, quadrants, ROUND_IGNORE);
    if ((result_overflow(res) != 0) || (extension > complexity_threshold)) {
      goto set_full_range;
    }

    if (!wrap_individually && !collective_wrap_too_complex) {
      res = mul_assign_r(collective_wrap_complexity,
                         collective_wrap_complexity, extension, ROUND_IGNORE);
      if ((result_overflow(res) != 0)
          || (collective_wrap_complexity > complexity_threshold)) {
        collective_wrap_too_complex = true;
      }
      if (collective_wrap_too_complex) {
        // Set all the dimensions in `translations' to full range.
        for (const auto& translation : std::as_const(translations)) {
          const Variable y(translation.var);
          pointset.unconstrain(y);
          full_range_bounds.insert(min_value <= y);
          full_range_bounds.insert(y <= max_value);
        }
        translations.clear();
        goto set_full_range;
      }
    }

    if (wrap_individually && (cs_p == nullptr)) {
      Coefficient& quadrant = first_quadrant;
      // Temporary variable holding the shifts to be applied in order
      // to implement the translations.
      Coefficient& shift = l_d;
      PSET hull(space_dim, EMPTY);
      for ( ; quadrant <= last_quadrant; ++quadrant) {
        PSET p(pointset);
        if (quadrant != 0) {
          mul_2exp_assign(shift, quadrant, static_cast<unsigned int>(w));
          p.affine_image(x, x - shift, 1);
        }
        p.refine_with_constraint(min_value <= x);
        p.refine_with_constraint(x <= max_value);
        hull.upper_bound_assign(p);
      }
      pointset.m_swap(hull);
    }
    else if (wrap_individually || !collective_wrap_too_complex) {
      PPL_ASSERT(!wrap_individually || cs_p != nullptr);
      dimensions_to_be_translated.insert(x);
      translations
        .push_back(Wrap_Dim_Translations(x, first_quadrant, last_quadrant));
    }
    else {
      // Collective wrapping is too complex; the fallback below enforces the full target range.
    }
  }

  // After abandoning translations, retain one leaf so that guards are
  // refined both before and after the queued dimensions receive their bounds.
  if (!translations.empty() || collective_wrap_too_complex) {
    if (wrap_individually) {
      PPL_ASSERT(cs_p != nullptr);
      wrap_assign_ind(pointset, dimensions_to_be_translated,
                      translations.begin(), translations.end(),
                      w, min_value, max_value, *cs_p, l_n, l_d);
    }
    else {
      PSET hull(space_dim, EMPTY);
      wrap_assign_col(hull, pointset, dimensions_to_be_translated,
                      translations.begin(), translations.end(),
                      w, min_value, max_value, cs_p, l_n);
      pointset.m_swap(hull);
    }
  }

  if (cs_p != nullptr) {
    pointset.refine_with_constraints(*cs_p);
  }
  pointset.refine_with_constraints(full_range_bounds);
}

} // namespace Implementation

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_WRAP_ASSIGN_HH)

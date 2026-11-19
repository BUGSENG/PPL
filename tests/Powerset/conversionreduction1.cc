/* Test reduction after potentially inexact powerset conversion.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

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

#include "ppl_test.hh"

namespace {

/* @verifies PPL-SPEC-001396
   @verifies PPL-SPEC-001383 */
template <typename Domain>
class Reduction_Probe : public Pointset_Powerset<Domain> {
public:
  /* @verifies PPL-SPEC-001396
     @verifies PPL-SPEC-001383 */
  Reduction_Probe(dimension_type dim, Degenerate_Element kind)
    : Pointset_Powerset<Domain>(dim, kind) {
  }

  /* @verifies PPL-SPEC-001396
     @verifies PPL-SPEC-001383 */
  template <typename Other>
  explicit Reduction_Probe(const Pointset_Powerset<Other>& source,
                           Complexity_Class complexity = ANY_COMPLEXITY)
    : Pointset_Powerset<Domain>(source, complexity) {
  }

  /*!
    \brief Check reduction is known.
    \return True when the stated verification or condition succeeds.
    @verifies PPL-SPEC-001396
    @verifies PPL-SPEC-001383
  */
  bool
  reduction_is_known() const {
    return this->reduced;
  }
};

// Even an unchanged derived domain must not acquire exact-conversion status
// from its base class: a later subclass may change its represented sets.
/* @verifies PPL-SPEC-001396
   @verifies PPL-SPEC-001383 */
class Derived_Rational_Box : public Rational_Box {
public:
  /* @verifies PPL-SPEC-001396
     @verifies PPL-SPEC-001383 */
  explicit Derived_Rational_Box(dimension_type dim,
                                Degenerate_Element kind = UNIVERSE)
    : Rational_Box(dim, kind) {
  }
};

// A small nonconvex domain whose base polyhedron is its convex hull.
// Conversion to NNC_Polyhedron is therefore deliberately inexact, while
// source containment uses the actual finite set of integer points.
/* @verifies PPL-SPEC-001396
   @verifies PPL-SPEC-001383 */
class Finite_Set : public C_Polyhedron {
  unsigned points;
  bool universal;

public:
  /* @verifies PPL-SPEC-001396
     @verifies PPL-SPEC-001383 */
  explicit Finite_Set(unsigned mask)
    : C_Polyhedron(1, EMPTY), points(mask), universal(false) {
    const Variable A(0);
    for (unsigned value = 0; value < 8; ++value) {
      if ((points & (1U << value)) != 0) {
        add_generator(point(value * A));
      }
    }
  }

  /* @verifies PPL-SPEC-001396
     @verifies PPL-SPEC-001383 */
  Finite_Set(dimension_type dim, Degenerate_Element kind)
    : C_Polyhedron(dim, kind), points(0), universal(kind == UNIVERSE) {
  }

  /* @verifies PPL-SPEC-001396
     @verifies PPL-SPEC-001383 */
  bool
  contains(const Finite_Set& other) const {
    return universal ||
           (!other.universal && (points & other.points) == other.points);
  }

  /* @verifies PPL-SPEC-001396
     @verifies PPL-SPEC-001383 */
  bool
  operator==(const Finite_Set& other) const {
    return space_dimension() == other.space_dimension() &&
           universal == other.universal && points == other.points;
  }
};

/*!
  \brief Check inexact convex conversion invalidates reduction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001396
  @verifies PPL-SPEC-001383
*/
bool
inexact_convex_conversion_invalidates_reduction() {
  // {0,2} and {1} are incomparable finite sets. Their convex hulls are
  // [0,2] and {1}, so the second destination disjunct becomes redundant.
  Reduction_Probe<Finite_Set> source(1, EMPTY);
  const Finite_Set disconnected((1U << 0) | (1U << 2));
  source.add_disjunct(disconnected);
  source.add_disjunct(Finite_Set(1U << 1));
  source.omega_reduce();
  if (!source.OK() || !source.reduction_is_known() || source.size() != 2 ||
      !(source.begin()->pointset() == disconnected)) {
    return false;
  }
  Reduction_Probe<NNC_Polyhedron> converted(source);
  if (converted.reduction_is_known()) {
    return false;
  }
  converted.omega_reduce();
  const Variable A(0);
  NNC_Polyhedron hull(1);
  hull.add_constraint(A >= 0);
  hull.add_constraint(A <= 2);
  return converted.OK() && converted.size() == 1 &&
         converted.begin()->pointset() == hull;
}

/* @verifies PPL-SPEC-001396
   @verifies PPL-SPEC-001383 */
template <typename Domain>
bool
exact_conversion(bool preserves_reduction) {
  const Variable A(0);
  Domain first(1), second(1);
  first.add_constraint(A == 0);
  second.add_constraint(A == 2);
  Reduction_Probe<Domain> source(1, EMPTY);
  source.add_disjunct(first);
  source.add_disjunct(second);
  if (source.reduction_is_known()) {
    return false;
  }
  Reduction_Probe<NNC_Polyhedron> unreduced(source);
  if (!unreduced.OK() || unreduced.reduction_is_known()) {
    return false;
  }
  source.omega_reduce();
  if (!source.reduction_is_known()) {
    return false;
  }
  Pointset_Powerset<NNC_Polyhedron> expected(1, EMPTY);
  expected.add_disjunct(NNC_Polyhedron(first));
  expected.add_disjunct(NNC_Polyhedron(second));
  for (Complexity_Class complexity :
       {ANY_COMPLEXITY, POLYNOMIAL_COMPLEXITY, SIMPLEX_COMPLEXITY}) {
    Reduction_Probe<NNC_Polyhedron> converted(source, complexity);
    if (!converted.OK() ||
        converted.reduction_is_known() != preserves_reduction) {
      return false;
    }
    converted.omega_reduce();
    if (!converted.OK() || !converted.reduction_is_known() ||
        converted.size() != 2 || converted != expected) {
      return false;
    }
  }
  Reduction_Probe<Domain> empty(1, EMPTY);
  Reduction_Probe<NNC_Polyhedron> converted_empty(empty);
  if (!empty.reduction_is_known() ||
      converted_empty.reduction_is_known() != preserves_reduction) {
    return false;
  }
  converted_empty.omega_reduce();
  return converted_empty.OK() && converted_empty.size() == 0;
}

/*!
  \brief Check exact conversion trait controls reduction state.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001396
  @verifies PPL-SPEC-001383
*/
bool
exact_conversion_trait_controls_reduction_state() {
  return exact_conversion<C_Polyhedron>(true) &&
         exact_conversion<NNC_Polyhedron>(true) &&
         exact_conversion<Rational_Box>(true) &&
         exact_conversion<BD_Shape<mpq_class>>(true) &&
         exact_conversion<Octagonal_Shape<mpq_class>>(true) &&
         exact_conversion<Grid>(false) &&
         exact_conversion<Box<Integer_Interval>>(false) &&
         exact_conversion<Derived_Rational_Box>(false);
}

/* @verifies PPL-SPEC-001396
   @verifies PPL-SPEC-001383 */
template <typename T>
bool
native_shape_conversions() {
  return exact_conversion<BD_Shape<T>>(true) &&
         exact_conversion<Octagonal_Shape<T>>(true);
}

/*!
  \brief Check native shape conversion preserves only proven reduction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001396
  @verifies PPL-SPEC-001383
*/
bool
native_shape_conversion_preserves_only_proven_reduction() {
  bool result = native_shape_conversions<mpz_class>() &&
                native_shape_conversions<int8_t>() &&
                native_shape_conversions<int16_t>() &&
                native_shape_conversions<int32_t>() &&
                native_shape_conversions<int64_t>();
#if PPL_SUPPORTED_FLOAT
  result = result && native_shape_conversions<float>();
#endif
#if PPL_SUPPORTED_DOUBLE
  result = result && native_shape_conversions<double>();
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  result = result && native_shape_conversions<long_double>();
#endif
  return result;
}

/*!
  \brief Check rational box conversion preserves open disjuncts and
  reduction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001396
  @verifies PPL-SPEC-001383
*/
bool
rational_box_conversion_preserves_open_disjuncts_and_reduction() {
  const Variable A(0);
  Rational_Box open(2);
  open.add_constraint(A > 0);
  open.add_constraint(A < 1);
  Rational_Box separated(2);
  separated.add_constraint(A == 3);
  Reduction_Probe<Rational_Box> source(2, EMPTY);
  source.add_disjunct(open);
  source.add_disjunct(separated);
  source.omega_reduce();
  Reduction_Probe<NNC_Polyhedron> converted(source);
  NNC_Polyhedron expected_open(2);
  expected_open.add_constraint(A > 0);
  expected_open.add_constraint(A < 1);
  NNC_Polyhedron expected_separated(2);
  expected_separated.add_constraint(A == 3);
  if (!converted.OK() || !converted.reduction_is_known() ||
      converted.size() != 2) {
    return false;
  }
  auto i = converted.begin();
  if (i->pointset() != expected_open) {
    return false;
  }
  return (++i)->pointset() == expected_separated;
}

} // namespace

BEGIN_MAIN
DO_TEST(inexact_convex_conversion_invalidates_reduction);
DO_TEST(exact_conversion_trait_controls_reduction_state);
DO_TEST(native_shape_conversion_preserves_only_proven_reduction);
DO_TEST(rational_box_conversion_preserves_open_disjuncts_and_reduction);
END_MAIN

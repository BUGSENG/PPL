/* Test interval-affine products on unbounded bounded-difference shapes.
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

#include "ppl_test.hh"
#include <algorithm>
#include <sstream>
#include <vector>

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
namespace {

/*!
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
*/
struct Case {
  bool lower_finite;
  int lower;
  bool upper_finite;
  int upper;
  int coefficient_lower;
  int coefficient_upper;
};

/*!
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
*/
const Case cases[] = {
  {true, 1, false, 0, -2, -1}, {false, 0, true, -1, 1, 2},
  {true, 1, false, 0, -2, 0},  {false, 0, true, -1, 0, 2},
  {true, 1, false, 0, 0, 2},   {false, 0, true, -1, -2, 0},
  {false, 0, false, 0, -2, 0}, {false, 0, false, 0, 0, 2},
  {false, 0, false, 0, -2, 1}, {true, 1, true, 3, -2, -1},
  {true, -3, true, -1, 1, 2},  {true, -3, true, 2, -2, 1},
  {true, 1, false, 0, 0, 0},   {true, 1, false, 0, -1, -1},
  {false, 0, true, -1, 1, 1}};

// Fixing each coefficient corner leaves a scalar linear objective. Its sign
// chooses the maximizing variable endpoint; zero gives zero even without a
// finite variable bound. All calculations here are small exact integers.
/*!
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
*/
bool
exact_product_supremum(const Case& c, int& supremum) {
  bool first = true;
  for (int coefficient : {c.coefficient_lower, c.coefficient_upper}) {
    int endpoint_value = 0;
    if (coefficient > 0) {
      if (!c.upper_finite) {
        return false;
      }
      endpoint_value = coefficient * c.upper;
    } else if (coefficient < 0) {
      if (!c.lower_finite) {
        return false;
      }
      endpoint_value = coefficient * c.lower;
    }
    if (first || endpoint_value > supremum) {
      supremum = endpoint_value;
      first = false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
*/
template <typename Value>
std::string
record(const Value& value) {
  std::ostringstream stream;
  value.ascii_dump(stream);
  return stream.str();
}

/*!
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
*/
class Rounding_Scope {
  fpu_rounding_control_word_type saved;

public:
  /*!
    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
  */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*! \brief
    Restore the PPL rounding direction saved on entry to this fixture.

    @verifies PPL-SPEC-001119
    @verifies PPL-SPEC-001133
  */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001133
*/
template <typename T>
bool
product_endpoint_profile(bool refine) {
  using I = Interval<T, Floating_Real_Open_Interval_Info>;
  using F = Linear_Form<I>;
  const Variable x(0), y(1);
  for (unsigned index = 0; index != sizeof(cases) / sizeof(cases[0]);
       ++index) {
    const Case& c = cases[index];
    BD_Shape<T> value(2);
    C_Polyhedron frame(2);
    if (c.lower_finite) {
      value.add_constraint(x >= c.lower);
      frame.add_constraint(x >= c.lower);
    }
    if (c.upper_finite) {
      value.add_constraint(x <= c.upper);
      frame.add_constraint(x <= c.upper);
    }
    I coefficient{T(c.coefficient_lower)};
    coefficient.join_assign(T(c.coefficient_upper));
    F form{x};
    form *= coefficient;
    const F selected{y};
    const std::string form_before = record(form);
    const std::string selected_before = record(selected);
    if (refine) {
      value.refine_with_linear_form_inequality(selected, form);
    } else {
      value.affine_form_image(y, form);
    }
    if (!value.OK() || value.space_dimension() != 2 ||
        record(form) != form_before || record(selected) != selected_before) {
      return false;
    }
    C_Polyhedron observed(2);
    observed.add_constraints(value.constraints());
    if (!frame.contains(observed)) {
      return false;
    }
    int supremum = 0;
    const bool expected_bounded = exact_product_supremum(c, supremum);
    Coefficient numerator(11), denominator(13);
    bool included = false;
    const bool bounded =
      observed.maximize(y, numerator, denominator, included);
    if (bounded != expected_bounded ||
        (bounded && (numerator != supremum * denominator || !included))) {
      nout << "product endpoint: case=" << index << ", refine=" << refine
           << '\n';
      return false;
    }

    std::vector<int> source_points{0};
    if (c.lower_finite) {
      source_points.push_back(c.lower);
    } else {
      source_points.push_back(c.upper_finite ? c.upper - 8 : -8);
    }
    if (c.upper_finite) {
      source_points.push_back(c.upper);
    } else {
      source_points.push_back(c.lower_finite ? c.lower + 8 : 8);
    }
    for (int coordinate : source_points) {
      if ((c.lower_finite && coordinate < c.lower) ||
          (c.upper_finite && coordinate > c.upper)) {
        continue;
      }
      for (int multiplier : {c.coefficient_lower, c.coefficient_upper}) {
        const int image = coordinate * multiplier;
        if (!observed.relation_with(point(coordinate * x + image * y))
               .implies(Poly_Gen_Relation::subsumes())) {
          return false;
        }
        if (refine &&
            !observed.relation_with(point(coordinate * x + (image - 1) * y))
               .implies(Poly_Gen_Relation::subsumes())) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001119 */
bool
native_affine_images_preserve_unbounded_product_suprema() {
  const Rounding_Scope rounding;
  bool okay = true;
#if PPL_SUPPORTED_FLOAT
  okay = product_endpoint_profile<float>(false) && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = product_endpoint_profile<double>(false) && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = product_endpoint_profile<long double>(false) && okay;
#endif
  return fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
}

/*! @verifies PPL-SPEC-001133 */
bool
native_inequality_refinement_preserves_unbounded_product_suprema() {
  const Rounding_Scope rounding;
  bool okay = true;
#if PPL_SUPPORTED_FLOAT
  okay = product_endpoint_profile<float>(true) && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = product_endpoint_profile<double>(true) && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = product_endpoint_profile<long double>(true) && okay;
#endif
  return fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
}

} // namespace

BEGIN_MAIN
DO_TEST(native_affine_images_preserve_unbounded_product_suprema);
DO_TEST(native_inequality_refinement_preserves_unbounded_product_suprema);
END_MAIN
#else
int
main() {
  return 77;
}
#endif

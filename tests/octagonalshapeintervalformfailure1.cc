/* Octagonal interval-form allocation-failure cleanup.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#include "ppl_test.hh"
#include "bdshapefiltersoracle.hh"
#include "octagonalshapevalueoracle.hh"
#include "boxallocationfixture.hh"
#include <cfenv>

namespace {

namespace F = BD_Shape_Filters_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
namespace Q = Octagonal_Shape_Value_Oracle;
/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
using Noempty_Info =
  Interval_Info_Bitset<unsigned int,
                       Floating_Real_Closed_Interval_Info_Policy>;

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
struct Environment {
  std::fenv_t saved;

  /*! \brief
    Save the floating environment and select upward rounding.

    \exception std::runtime_error
    Saving the floating environment fails.

    @verifies PPL-SPEC-001236
    @verifies PPL-SPEC-001237
    @verifies PPL-SPEC-001238
    @verifies PPL-SPEC-001239
  */
  Environment() {
    if (std::feholdexcept(&saved) != 0) {
      throw std::runtime_error("floating environment");
    }
    fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
  }

  /* @verifies PPL-SPEC-001236
     @verifies PPL-SPEC-001237
     @verifies PPL-SPEC-001238
     @verifies PPL-SPEC-001239 */
  ~Environment() {
    std::fesetenv(&saved);
  }
};

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
template <typename T, typename Info>
bool
frontier(unsigned operation) {
  using I = Interval<T, Info>;
  using L = Linear_Form<I>;
  const Variable x(0), y(1), z(2);
  I uncertain(T(-1));
  uncertain.join_assign(T(2));
  L left(x);
  left *= uncertain;
  left += L(y) * I(T(2));
  left += I(T(1));
  L right(z);
  right *= I(T(-1));
  right += I(T(2));
  const auto ls = record(left), rs = record(right);
  const Octagonal_Shape<T> seed(Q::constraints(3, {{{1, 0, 0}, 2, 1},
                                                   {{-1, 0, 0}, 2, 1},
                                                   {{0, 1, 0}, 1, 1},
                                                   {{0, -1, 0}, 1, 1},
                                                   {{0, 0, 1}, 1, 1},
                                                   {{0, 0, -1}, 1, 1},
                                                   {{-1, -1, 0}, 2, 1}}));
  const auto entry = Q::observe(seed).rows;
  auto lmodel = F::zero(3), rmodel = F::zero(3);
  lmodel.coefficients[0] = {-1, 2};
  lmodel.coefficients[1] = F::point(2);
  lmodel.constant = F::point(1);
  rmodel.coefficients[2] = F::point(-1);
  rmodel.constant = F::point(2);
  const auto wanted = F::guard(3, entry, lmodel, rmodel,
                               operation == 2 ? EQUAL : LESS_OR_EQUAL);
  auto apply = [&](Octagonal_Shape<T>& value, Box<I>& store) {
    if (operation == 0) {
      value.affine_form_image(x, left);
    } else if (operation == 1) {
      value.refine_with_linear_form_inequality(left, right);
    } else if (operation == 2) {
      value.generalized_refine_with_linear_form_inequality(left, right,
                                                           EQUAL);
    } else {
      value.refine_fp_interval_abstract_store(store);
    }
  };
  // Initialize reusable arithmetic storage before measuring operation-owned
  // allocations. Receivers and arguments remain independently owned.
  {
    auto warm = seed;
    Box<I> store(3);
    apply(warm, store);
  }
  bool completed = false;
  for (long position = 0; position < 512; ++position) {
    {
      auto value = seed;
      Box<I> store(3);
      {
        Box_Allocation::Observe observe;
        Box_Allocation::fail_after = position;
        try {
          apply(value, store);
          Box_Allocation::fail_after = -1;
          completed = true;
        } catch (const std::bad_alloc&) {
        }
        Box_Allocation::fail_after = -1;
      }
      if (record(left) != ls || record(right) != rs || !left.OK() ||
          !right.OK()) {
        return false;
      }
      if (completed) {
        if (!value.OK() || value.space_dimension() != 3 || !store.OK()) {
          return false;
        }
        const auto actual = Q::observe(value).rows;
        if (operation == 0) {
          // At x=y=z=0 the independent choices contain x'=1.
          if (!Q::member(actual, {1, 0, 0})) {
            return false;
          }
          auto frame = C::parallel_tighten(C::eliminate(entry, 0));
          if (!C::subset(3, actual, frame)) {
            return false;
          }
        } else if (operation < 3) {
          if (!C::subset(3, actual, entry) ||
              !F::contains(3, actual, wanted)) {
            return false;
          }
        } else if (!Q::same(3, actual, entry) ||
                   !Q::same(3, C::observe(store.constraints()),
                            F::cartesian_hull(3, entry).bounds)) {
          return false;
        }
      }
    }
    if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
      return false;
    }
    if (completed) {
      break;
    }
  }
  return completed && fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}

/*!
  @verifies PPL-SPEC-001236
  @verifies PPL-SPEC-001237
  @verifies PPL-SPEC-001238
  @verifies PPL-SPEC-001239
*/
template <unsigned Operation>
bool
native_profiles() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = frontier<float, Floating_Real_Open_Interval_Info>(Operation) &&
         frontier<float, Noempty_Info>(Operation) && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = frontier<double, Floating_Real_Open_Interval_Info>(Operation) &&
         frontier<double, Noempty_Info>(Operation) && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = frontier<long double, Floating_Real_Open_Interval_Info>(Operation) &&
         frontier<long double, Noempty_Info>(Operation) && okay;
#endif
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001236 */
bool
image_allocation_cleanup() {
  return native_profiles<0>();
}

/*! @verifies PPL-SPEC-001237 */
bool
basic_guard_allocation_cleanup() {
  return native_profiles<1>();
}

/*! @verifies PPL-SPEC-001238 */
bool
generalized_guard_allocation_cleanup() {
  return native_profiles<2>();
}

/*! @verifies PPL-SPEC-001239 */
bool
store_allocation_cleanup() {
  return native_profiles<3>();
}
} // namespace

BEGIN_MAIN
DO_TEST(image_allocation_cleanup);
DO_TEST(basic_guard_allocation_cleanup);
DO_TEST(generalized_guard_allocation_cleanup);
DO_TEST(store_allocation_cleanup);
END_MAIN

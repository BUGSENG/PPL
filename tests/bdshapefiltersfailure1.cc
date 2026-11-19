/* Bounded-difference interval filter allocation and callback failures.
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
#include "boxallocationfixture.hh"
#include "bdshapefiltersoracle.hh"
#include <cfenv>
#include <sstream>

namespace {

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001135
*/
template <typename T>
std::string
record(const T& value) {
  std::ostringstream out;
  value.ascii_dump(out);
  return out.str();
}

/* @verifies PPL-SPEC-001133
   @verifies PPL-SPEC-001134
   @verifies PPL-SPEC-001135 */
struct Environment {
  std::fenv_t saved;

  /* @verifies PPL-SPEC-001133
     @verifies PPL-SPEC-001134
     @verifies PPL-SPEC-001135 */
  Environment() {
    std::feholdexcept(&saved);
    fpu_set_rounding_direction(round_fpu_dir(ROUND_UP));
  }

  /* @verifies PPL-SPEC-001133
     @verifies PPL-SPEC-001134
     @verifies PPL-SPEC-001135 */
  ~Environment() {
    std::fesetenv(&saved);
  }
};

/*!
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001135
*/
template <typename T>
bool
native_type() {
  using I = Interval<T, Floating_Real_Open_Interval_Info>;
  using F = Linear_Form<I>;
  BD_Shape<T> source(2);
  source.add_constraint(Variable(0) >= -2);
  source.add_constraint(Variable(0) <= 3);
  source.add_constraint(Variable(1) >= -1);
  source.add_constraint(Variable(1) <= 2);
  F left(Variable(0)), right(Variable(1));
  left *= I(T(2));
  left += I(T(0.5));
  right *= I(T(-2));
  right += I(T(1));
  const auto sb = record(source), lb = record(left), rb = record(right);
  for (unsigned operation = 0; operation < 3; ++operation) {
    auto apply = [&](BD_Shape<T>& value, Box<I>& store) {
      if (operation == 0) {
        value.refine_with_linear_form_inequality(left, right);
      } else if (operation == 1) {
        value.generalized_refine_with_linear_form_inequality(
          left, right, GREATER_OR_EQUAL);
      } else {
        value.refine_fp_interval_abstract_store(store);
      }
    };
    {
      BD_Shape<T> warm(source);
      Box<I> store(2);
      apply(warm, store);
    }
    bool completed = false, failed = false;
    for (long fail = 0; fail < 80 && !completed; ++fail) {
      if (Box_Allocation::live_bytes() != 0) {
        return false;
      }
      {
        Box_Allocation::Observe observe;
        BD_Shape<T> value(source);
        Box<I> store(2);
        Box_Allocation::fail_after = fail;
        try {
          apply(value, store);
          completed = true;
        } catch (const std::bad_alloc&) {
          failed = true;
        }
        Box_Allocation::fail_after = -1;
      }
      if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0 ||
          record(source) != sb || record(left) != lb || record(right) != rb) {
        return false;
      }
    }
    if (!completed || !failed) {
      return false;
    }
  }
  return source.OK();
}

/*! @verifies PPL-SPEC-001133
    @verifies PPL-SPEC-001134
    @verifies PPL-SPEC-001135 */
bool
filter_allocation_failures() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  Environment environment;
#if PPL_SUPPORTED_FLOAT
  okay = native_type<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = native_type<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = native_type<long double>() && okay;
#endif
#endif
  return okay;
}

/*!
  @verifies PPL-SPEC-001136
*/
struct Destination {
  unsigned fail, calls = 0;

  /*!
    @verifies PPL-SPEC-001136
  */
  explicit Destination(unsigned index) : fail(index) {
  }

  /*!
    @verifies PPL-SPEC-001136
  */
  dimension_type
  space_dimension() const {
    return 2;
  }

  /*! \brief
    Count a destination operation and inject its allocation failure.

    \exception std::bad_alloc
    The old calls count equals the configured failure point.

    @verifies PPL-SPEC-001136
  */
  void
  touch() {
    if (calls++ == fail) {
      throw std::bad_alloc();
    }
  }

  /*!
    @verifies PPL-SPEC-001136
  */
  void
  set_empty() {
    touch();
  }

  /*!
    @verifies PPL-SPEC-001136
  */
  bool
  restrict_lower(dimension_type, const mpq_class&) {
    touch();
    return true;
  }

  /*!
    @verifies PPL-SPEC-001136
  */
  bool
  restrict_upper(dimension_type, const mpq_class&) {
    touch();
    return true;
  }
};

/*! @verifies PPL-SPEC-001136 */
bool
callback_resource_failures() {
  BD_Shape<mpq_class> source(2);
  source.add_constraint(Variable(0) >= -1);
  source.add_constraint(Variable(0) <= 2);
  source.add_constraint(Variable(1) >= 0);
  source.add_constraint(Variable(1) <= 3);
  const auto saved = BD_Shape_Filters_Oracle::observe(source);
  for (unsigned index = 0; index < 4; ++index) {
    Destination d(index);
    bool caught = false;
    try {
      source.export_interval_constraints(d);
    } catch (const std::bad_alloc&) {
      caught = true;
    }
    if (!caught || !source.OK() || source.space_dimension() != 2) {
      return false;
    }
  }
  Destination retry(9);
  source.export_interval_constraints(retry);
  if (!BD_Shape_Filters_Oracle::equal(
        2, saved, BD_Shape_Filters_Oracle::observe(source))) {
    return false;
  }
  BD_Shape<mpq_class> cold(3);
  cold.add_constraint(Variable(0) - Variable(1) <= 1);
  cold.add_constraint(Variable(1) - Variable(2) <= 1);
  cold.add_constraint(Variable(2) <= 2);
  cold.add_constraint(Variable(0) >= 0);
  const auto entry = BD_Shape_Filters_Oracle::observe(cold);
  bool completed = false, failed = false;

  struct Large_Destination {
    dimension_type
    space_dimension() const {
      return 3;
    }

    void
    set_empty() {
    }

    bool
    restrict_lower(dimension_type, const mpq_class&) {
      return true;
    }

    bool
    restrict_upper(dimension_type, const mpq_class&) {
      return true;
    }
  };

  {
    BD_Shape<mpq_class> warm(cold);
    Large_Destination d;
    warm.export_interval_constraints(d);
  }
  for (long fail = 0; fail < 100 && !completed; ++fail) {
    if (Box_Allocation::live_bytes() != 0) {
      return false;
    }
    {
      Box_Allocation::Observe observe;
      BD_Shape<mpq_class> value(cold);
      Large_Destination d;
      Box_Allocation::fail_after = fail;
      try {
        value.export_interval_constraints(d);
        completed = true;
      } catch (const std::bad_alloc&) {
        failed = true;
      }
      Box_Allocation::fail_after = -1;
      if (!BD_Shape_Filters_Oracle::equal(
            3, entry, BD_Shape_Filters_Oracle::observe(value))) {
        return false;
      }
    }
    if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
      return false;
    }
  }
  (void) failed;
  return completed && BD_Shape_Filters_Oracle::equal(
                        3, entry, BD_Shape_Filters_Oracle::observe(cold));
}
} // namespace

BEGIN_MAIN
DO_TEST(filter_allocation_failures);
DO_TEST(callback_resource_failures);
END_MAIN

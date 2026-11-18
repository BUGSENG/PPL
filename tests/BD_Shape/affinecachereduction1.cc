/* Test bounded-difference affine-image reduction certificates.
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
#include <limits>
#include <sstream>

namespace {

/*!
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001119
*/
template <typename Value>
std::string
record(const Value& value) {
  std::ostringstream stream;
  value.ascii_dump(stream);
  return stream.str();
}

/*!
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001119
*/
template <typename T>
void
prime_reduction(BD_Shape<T>& value, unsigned cache) {
  switch (cache) {
  case 1:
    (void)value.constraints();
    break;
  case 2:
    (void)value.minimized_constraints();
    break;
  case 3: {
    BD_Shape<T> recipient(value);
    recipient.BHMZ05_widening_assign(value);
    break;
  }
  default:
    break;
  }
}

/*!
  @verifies PPL-SPEC-001115
*/
template <typename T>
bool
general_expression_profile() {
  const Variable x(0), y(1), z(2);
  for (unsigned cache = 0; cache != 4; ++cache) {
    for (unsigned form = 0; form != 3; ++form) {
      for (Relation_Symbol relation :
           {EQUAL, LESS_OR_EQUAL, GREATER_OR_EQUAL}) {
        // Zero-weight equality and nonnegative bounds admit unsigned as well
        // as signed carriers without a negative finite matrix coefficient.
        BD_Shape<T> value(3);
        value.add_constraint(x == y);
        value.add_constraint(x >= 0);
        value.add_constraint(x <= 3);
        value.add_constraint(z == 0);
        prime_reduction(value, cache);
        if (!value.OK()) {
          return false;
        }
        const Linear_Expression lhs = form == 1 ? x - y : x + y + 2;
        const Linear_Expression rhs = form == 0   ? Linear_Expression(y)
                                      : form == 1 ? Linear_Expression(0)
                                                  : Linear_Expression(z);
        const std::string lhs_before = record(lhs);
        const std::string rhs_before = record(rhs);
        value.generalized_affine_image(lhs, relation, rhs);
        if (!value.OK() || value.space_dimension() != 3 ||
            record(lhs) != lhs_before || record(rhs) != rhs_before) {
          return false;
        }

        // Both updated coordinates are forgotten. Their sum is outside the
        // BD language; a supported difference is reintroduced exactly. The
        // untouched coordinate remains zero in all three cases.
        C_Polyhedron expected(3);
        expected.add_constraint(z == 0);
        if (form == 1) {
          if (relation == EQUAL) {
            expected.add_constraint(x == y);
          } else if (relation == LESS_OR_EQUAL) {
            expected.add_constraint(x <= y);
          } else {
            expected.add_constraint(x >= y);
          }
        }
        C_Polyhedron observed(3);
        observed.add_constraints(value.constraints());
        if (observed != expected) {
          nout << "general expression: cache=" << cache << ", form=" << form
               << ", relation=" << relation << '\n';
          return false;
        }
        // Exercise consumers of the newly rebuilt certificate as well.
        (void)value.minimized_constraints();
        if (!value.OK()) {
          return false;
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001115
*/
template <typename T>
bool
optional_general_expression_profile() {
  if constexpr (Is_Native<T>::value) {
    return general_expression_profile<T>();
  } else {
    return true;
  }
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  @verifies PPL-SPEC-001115
  @verifies PPL-SPEC-001119
*/
class Rounding_Scope {
  fpu_rounding_control_word_type saved;

public:
  /*!
    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001119
  */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*! \brief
    Restore the PPL rounding direction saved on entry to this fixture.

    @verifies PPL-SPEC-001115
    @verifies PPL-SPEC-001119
  */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001119
*/
template <typename T>
bool
unit_interval_image_profile() {
  using I = Interval<T, Floating_Real_Open_Interval_Info>;
  using F = Linear_Form<I>;
  const Variable x(0), y(1), z(2);
  for (unsigned cache = 0; cache != 4; ++cache) {
    for (unsigned form = 0; form != 7; ++form) {
      BD_Shape<T> value(3);
      value.add_constraint(x - y == 1);
      value.add_constraint(x >= 0);
      value.add_constraint(x <= 3);
      value.add_constraint(z == 2);
      prime_reduction(value, cache);
      if (!value.OK()) {
        return false;
      }
      I offset(T(0));
      F expression{x};
      switch (form) {
      case 0:
        // x' = x + b, 1 <= b <= 2: 2 <= x'-y <= 3.
        offset.assign(T(1));
        offset.join_assign(T(2));
        expression += F(offset);
        break;
      case 1:
        // The identity must retain its old equality class.
        break;
      case 2:
        expression += F(I(T(1)));
        break;
      case 3:
        expression *= I(T(-1));
        break;
      case 4:
        expression *= I(T(0));
        offset.assign(T(1));
        offset.join_assign(T(2));
        expression += F(offset);
        break;
      case 5:
        expression = F(y) + F(I(T(1)));
        break;
      default:
        expression = F(y) * I(T(-1)) + F(I(T(1)));
        break;
      }
      const std::string expression_before = record(expression);
      value.affine_form_image(x, expression);
      if (!value.OK() || value.space_dimension() != 3 ||
          record(expression) != expression_before) {
        return false;
      }
      C_Polyhedron expected(3);
      expected.add_constraint(z == 2);
      expected.add_constraint(y >= -1);
      expected.add_constraint(y <= 2);
      if (form <= 2 || form == 5) {
        const int lower_difference = form == 1 || form == 5 ? 1 : 2;
        const int upper_difference = form == 0 ? 3 : lower_difference;
        expected.add_constraint(x - y >= lower_difference);
        expected.add_constraint(x - y <= upper_difference);
      } else if (form == 3) {
        expected.add_constraint(x >= -3);
        expected.add_constraint(x <= 0);
      } else if (form == 4) {
        expected.add_constraint(x >= 1);
        expected.add_constraint(x <= 2);
      } else {
        expected.add_constraint(x >= -1);
        expected.add_constraint(x <= 2);
      }
      C_Polyhedron observed(3);
      observed.add_constraints(value.constraints());
      if (observed != expected) {
        nout << "interval image: cache=" << cache << ", form=" << form
             << '\n';
        return false;
      }
      (void)value.minimized_constraints();
      if (!value.OK()) {
        return false;
      }
    }
  }
  return true;
}
#endif

/*! @verifies PPL-SPEC-001115 */
bool
general_expression_images_invalidate_old_reduction() {
  bool okay = general_expression_profile<mpq_class>() &&
              general_expression_profile<mpz_class>() &&
              general_expression_profile<char>() &&
              general_expression_profile<signed char>() &&
              general_expression_profile<unsigned char>() &&
              general_expression_profile<short>() &&
              general_expression_profile<unsigned short>() &&
              general_expression_profile<int>() &&
              general_expression_profile<unsigned int>() &&
              general_expression_profile<long>() &&
              general_expression_profile<unsigned long>() &&
              general_expression_profile<long long>() &&
              general_expression_profile<unsigned long long>();
#if defined(__SIZEOF_INT128__)
  okay = optional_general_expression_profile<__int128_t>() && okay;
  okay = optional_general_expression_profile<__uint128_t>() && okay;
#endif
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const Rounding_Scope rounding;
#if PPL_SUPPORTED_FLOAT
  okay = general_expression_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = general_expression_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = general_expression_profile<long double>() && okay;
#endif
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
#endif
  return okay;
}

/*! @verifies PPL-SPEC-001119 */
bool
native_interval_images_invalidate_old_reduction() {
  bool okay = true;
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
  const Rounding_Scope rounding;
#if PPL_SUPPORTED_FLOAT
  okay = unit_interval_image_profile<float>() && okay;
#endif
#if PPL_SUPPORTED_DOUBLE
  okay = unit_interval_image_profile<double>() && okay;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  okay = unit_interval_image_profile<long double>() && okay;
#endif
  okay = fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP) && okay;
#endif
  return okay;
}

} // namespace

BEGIN_MAIN
DO_TEST(general_expression_images_invalidate_old_reduction);
DO_TEST(native_interval_images_invalidate_old_reduction);
END_MAIN

/* Test Box::wrap_assign().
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
#include <limits>
#include <utility>

namespace {

// Box endpoints can exceed the configured linear-constraint coefficient range.
/*! @verifies PPL-SPEC-001043 */
template <typename ITV>
void
set_closed_interval(Box<ITV>& box, Variable variable, int lower, int upper) {
  ITV interval;
  interval.build(i_constraint(GREATER_OR_EQUAL, lower),
                 i_constraint(LESS_OR_EQUAL, upper));
  box.set_interval(variable, interval);
}

/*! @verifies PPL-SPEC-001043 */
bool
unsigned_byte_wrap_closes_full_residue_hull() {
  Variable x(0);
  Variable y(1);
  TBox box(2);
  set_closed_interval(box, x, 100, 300);
  set_closed_interval(box, y, -50, 50);

  print_constraints(box, "*** box ***");

  Variables_Set vars(x, y);

  box.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);

  // The integer residue hull is closed: both 0 and 255 occur.
  TBox known_result(2);
  set_closed_interval(known_result, x, 0, 255);
  set_closed_interval(known_result, y, 0, 255);

  bool ok = (box == known_result);

  print_constraints(box, "*** box.wrap_assign(...) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001043 */
bool
wrapped_value_guard_restricts_coordinate_residues() {
  Variable x(0);
  Variable y(1);
  TBox box(2);
  set_closed_interval(box, x, 100, 300);
  set_closed_interval(box, y, -50, 50);

  print_constraints(box, "*** box ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x >= y);
  cs.insert(y <= 75);

  box.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);

  // The guard applies to wrapped values: y <= 75 retains residues 0..50.
  TBox known_result(2);
  set_closed_interval(known_result, x, 0, 255);
  set_closed_interval(known_result, y, 0, 50);

  bool ok = (box == known_result);

  print_constraints(box, "*** box.wrap_assign(...) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001043 */
bool
relational_wrapped_guards_preserve_coordinate_enclosure() {
  Variable x(0);
  Variable y(1);
  TBox box(2);
  set_closed_interval(box, x, 100, 300);
  set_closed_interval(box, y, -50, 50);

  print_constraints(box, "*** box ***");

  Variables_Set vars(x, y);

  Constraint_System cs;
  cs.insert(x + y >= 50);
  cs.insert(x >= y);
  cs.insert(y <= 75);

  box.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS, &cs);

  TBox known_result(2);
  set_closed_interval(known_result, x, 0, 255);
  set_closed_interval(known_result, y, 0, 50);

  bool ok = (box == known_result);

  print_constraints(box, "*** box.wrap_assign(...) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001043 */
bool
fractional_boundary_singleton_respects_wrapping_precision_envelope() {
  Variable x(0);
  TBox box1(1);
  box1.set_interval(x, BOX_INSTANCE(mpq_class(511, 2)));

  print_constraints(box1, "*** box ***");

  Variables_Set vars(x);

  // Making copies before affecting box1.
  TBox box2(box1);
  TBox box3(box1);

  TBox good_enough_result(box1);
  TBox precise_result(1, EMPTY);

  box1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  box2.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);
  box3.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE);

  // There is no integer point in the fractional singleton. Wrapping may
  // discard it, but the contract does not require removal of every
  // non-integral point; retain the permitted precision envelope.
  bool ok = box1.contains(precise_result) && good_enough_result.contains(box1)
    && box2.contains(precise_result) && good_enough_result.contains(box2)
    && box3.contains(precise_result) && good_enough_result.contains(box3);

  print_constraints(box1, "*** box.wrap_assign(..., OVERFLOW_WRAPS) ***");
  print_constraints(box2, "*** box.wrap_assign(..., OVERFLOW_UNDEFINED) ***");
  print_constraints(box3, "*** box.wrap_assign(..., OVERFLOW_IMPOSSIBLE) ***");

  return ok;
}

/*! @verifies PPL-SPEC-001043 */
bool
out_of_range_fractional_singleton_distinguishes_overflow_policies() {
  Variable x(0);
  TBox box1(1);
  box1.set_interval(x, BOX_INSTANCE(mpq_class(18*256 + 511, 2)));

  print_constraints(box1, "*** box ***");

  Variables_Set vars(x);

  // Making copies before affecting box1.
  TBox box2(box1);
  TBox box3(box1);

  box1.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  box2.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_UNDEFINED);
  box3.wrap_assign(vars, BITS_8, UNSIGNED, OVERFLOW_IMPOSSIBLE);

  TBox known_result1(1, EMPTY);
  TBox known_result2(1);
  set_closed_interval(known_result2, x, 0, 255);
  TBox known_result3(1, EMPTY);

  bool ok = (box1 == known_result1)
    && (box2 == known_result2)
    && (box3 == known_result3);

  print_constraints(box1, "*** box.wrap_assign(..., OVERFLOW_WRAPS) ***");
  print_constraints(box2, "*** box.wrap_assign(..., OVERFLOW_UNDEFINED) ***");
  print_constraints(box3, "*** box.wrap_assign(..., OVERFLOW_IMPOSSIBLE) ***");

  return ok;
}


// Compute the least closed interval containing the integer images using
// only ordinary integer arithmetic. Negative C++ remainders are normalized
// to 0..255 before translating the upper half into signed residues.
/*!
  @verifies PPL-SPEC-001043
*/
int
byte_residue(int value, Bounded_Integer_Type_Representation representation) {
  int result = value % 256;
  if (result < 0) {
    result += 256;
  }
  if (representation == SIGNED_2_COMPLEMENT && result >= 128) {
    result -= 256;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001043
*/
struct Integer_Hull {
  bool empty = true;
  int lower = 0;
  int upper = 0;

  /*!
    @verifies PPL-SPEC-001043
  */
  void insert(int value) {
    if (empty) {
      lower = upper = value;
      empty = false;
    }
    else {
      lower = std::min(lower, value);
      upper = std::max(upper, value);
    }
  }
};

/*!
  @verifies PPL-SPEC-001043
*/
Integer_Hull
integer_image_hull(int lower, int upper,
                   Bounded_Integer_Type_Representation representation,
                   Bounded_Integer_Type_Overflow overflow,
                   int guard_lower, int guard_upper) {
  const int type_lower = representation == UNSIGNED ? 0 : -128;
  const int type_upper = representation == UNSIGNED ? 255 : 127;
  Integer_Hull result;
  for (int value = lower; value <= upper; ++value) {
    const bool in_range = type_lower <= value && value <= type_upper;
    if (overflow == OVERFLOW_UNDEFINED && !in_range) {
      // Once overflow is possible, every bounded integer is an image.
      for (int image = type_lower; image <= type_upper; ++image) {
        if (guard_lower <= image && image <= guard_upper) {
          result.insert(image);
        }
      }
    }
    else if (overflow == OVERFLOW_WRAPS || in_range) {
      const int image = overflow == OVERFLOW_WRAPS
        ? byte_residue(value, representation) : value;
      if (guard_lower <= image && image <= guard_upper) {
        result.insert(image);
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001043
*/
TBox
literal_interval_box(dimension_type dimension, Variable variable,
                     const Integer_Hull& hull) {
  TBox result(dimension, hull.empty ? EMPTY : UNIVERSE);
  if (!hull.empty) {
    set_closed_interval(result, variable, hull.lower, hull.upper);
  }
  return result;
}

/*! @verifies PPL-SPEC-001043 */
bool
byte_interval_images() {
  const Variable A(0);
  // Include both seam crossings, exact periods, negative periods, singleton
  // endpoints, wholly overflowing intervals and intervals with no overflow.
  const std::pair<int, int> ranges[] = {
    {-513, -509}, {-257, -253}, {-130, -126}, {-129, -129},
    {-128, -128}, {-3, 3}, {0, 0}, {17, 31}, {126, 130},
    {127, 127}, {128, 128}, {253, 257}, {255, 255}, {256, 256},
    {509, 513}, {-128, 127}, {0, 255}, {-260, 260}
  };
  for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    for (auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED,
                          OVERFLOW_IMPOSSIBLE}) {
      for (const auto& range : ranges) {
        TBox actual(1);
        set_closed_interval(actual, A, range.first, range.second);
        const Integer_Hull images
          = integer_image_hull(range.first, range.second, representation, overflow,
                               -128, 255);
        const TBox expected = literal_interval_box(1, A, images);
        actual.wrap_assign(Variables_Set(A), BITS_8, representation, overflow);
        if (!actual.OK() || actual != expected) {
          nout << "range=" << range.first << ".." << range.second
               << ", representation=" << representation
               << ", overflow=" << overflow << endl;
          print_constraints(actual, "*** actual integer image hull ***");
          print_constraints(expected, "*** enumerated integer image hull ***");
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001043 */
bool
byte_unary_guards() {
  const Variable A(0);
  const std::pair<int, int> ranges[] = {{-260, -250}, {-4, 4}, {120, 136}, {250, 266}};
  const std::pair<int, int> guards[] = {{-127, -120}, {-2, 2}, {120, 125}, {250, 253}};
  for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    for (auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED,
                          OVERFLOW_IMPOSSIBLE}) {
      for (const auto& range : ranges) {
        for (const auto& guard : guards) {
#if PPL_COEFFICIENT_BITS == 8
          // Constraint coefficients cannot express the large positive guard.
          // The other guards still exercise signed and unsigned wrapping.
          if (guard.second > 127) {
            continue;
          }
#endif
          TBox actual(1);
          set_closed_interval(actual, A, range.first, range.second);
          Constraint_System cs;
          cs.insert(A >= guard.first);
          cs.insert(A <= guard.second);
          const Integer_Hull images
            = integer_image_hull(range.first, range.second, representation, overflow,
                                 guard.first, guard.second);
          const TBox expected = literal_interval_box(1, A, images);
          actual.wrap_assign(Variables_Set(A), BITS_8, representation,
                             overflow, &cs);
          // Undefined-overflow guard handling permits a wider enclosure.
          // For modular and impossible overflow these unary integer hulls
          // are exact, with no relational abstraction loss.
          const bool ok = overflow == OVERFLOW_UNDEFINED
            ? actual.contains(expected) : actual == expected;
          if (!actual.OK() || !ok) {
            nout << "range=" << range.first << ".." << range.second
                 << ", guard=" << guard.first << ".." << guard.second
                 << ", representation=" << representation
                 << ", overflow=" << overflow << endl;
            print_constraints(actual, "*** guarded image ***");
            print_constraints(expected, "*** enumerated guarded image ***");
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001043 */
bool
byte_sparse_coordinates() {
  const Variable A(0), B(1), C(2), D(3);
  Variables_Set vars;
  vars.insert(A);
  vars.insert(C);
  for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    for (auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED,
                          OVERFLOW_IMPOSSIBLE}) {
      TBox actual(4);
      set_closed_interval(actual, A, 253, 257);
      set_closed_interval(actual, B, -7, -7);
      set_closed_interval(actual, C, -3, 3);
      set_closed_interval(actual, D, 300, 301);
      const Integer_Hull a_images
        = integer_image_hull(253, 257, representation, overflow, -128, 255);
      const Integer_Hull c_images
        = integer_image_hull(-3, 3, representation, overflow, -128, 255);
      TBox expected = literal_interval_box(4, A, a_images);
      expected.intersection_assign(literal_interval_box(4, C, c_images));
      set_closed_interval(expected, B, -7, -7);
      set_closed_interval(expected, D, 300, 301);
      actual.wrap_assign(vars, BITS_8, representation, overflow);
      if (!actual.OK() || actual != expected) {
        print_constraints(actual, "*** sparse-coordinate image ***");
        print_constraints(expected, "*** independent Cartesian image ***");
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001043 */
bool
byte_relational_guard_enclosure() {
  const Variable A(0), B(1);
  for (auto representation : {UNSIGNED, SIGNED_2_COMPLEMENT}) {
    TBox actual(2);
    set_closed_interval(actual, A, 253, 257);
    set_closed_interval(actual, B, -3, 3);
    Constraint_System guard;
    guard.insert(A + B >= 2);
    guard.insert(A - B <= 4);
    actual.wrap_assign(Variables_Set(A, B), BITS_8, representation,
                       OVERFLOW_WRAPS, &guard);
    unsigned surviving_points = 0;
    for (int a = 253; a <= 257; ++a) {
      for (int b = -3; b <= 3; ++b) {
        const int image_a = byte_residue(a, representation);
        const int image_b = byte_residue(b, representation);
        if (image_a + image_b < 2 || image_a - image_b > 4) {
          continue;
        }
        ++surviving_points;
        TBox image(2);
        set_closed_interval(image, A, image_a, image_a);
        set_closed_interval(image, B, image_b, image_b);
        if (!actual.contains(image)) {
          nout << "missing guarded image (" << image_a << ", "
               << image_b << ")" << endl;
          return false;
        }
      }
    }
    if (!actual.OK() || surviving_points == 0) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001043 */
bool
byte_ignored_precision_parameters() {
  const Variable A(0), B(1);
  TBox source(2);
  set_closed_interval(source, A, 250, 270);
  set_closed_interval(source, B, -130, -120);
  Constraint_System cs;
  cs.insert(A <= 3);
  cs.insert(B >= 120);
  for (auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED,
                        OVERFLOW_IMPOSSIBLE}) {
    TBox expected(source);
    expected.wrap_assign(Variables_Set(A, B), BITS_8, UNSIGNED, overflow, &cs);
    for (unsigned threshold : {0U, 1U, 16U,
                              std::numeric_limits<unsigned>::max()}) {
      for (bool individually : {false, true}) {
        TBox actual(source);
        actual.wrap_assign(Variables_Set(A, B), BITS_8, UNSIGNED, overflow,
                           &cs, threshold, individually);
        if (!actual.OK() || actual != expected) {
          return false;
        }
      }
    }
  }
  return true;
}


/*! @verifies PPL-SPEC-001043 */
bool wrapping_rejects_dimensions_outside_the_box() {
  const Variable x(0), y(1), outside(2);
  for (bool empty : {false, true}) {
    for (unsigned bad_case = 0; bad_case < 2; ++bad_case) {
      TBox actual(2, empty ? EMPTY : UNIVERSE);
      actual.add_constraint(x == 1);
      actual.add_constraint(y == 7);
      const TBox before(actual);
      Constraint_System guard;
      guard.insert(outside <= 1);
      bool rejected = false;
      try {
        if (bad_case == 0)
          actual.wrap_assign(Variables_Set(outside), BITS_8, UNSIGNED, OVERFLOW_WRAPS);
        else
          actual.wrap_assign(Variables_Set(x, y), BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                             &guard);
      }
      catch (const std::invalid_argument& e) {
        rejected = true;
        nout << e.what() << '\n';
        if (std::string(e.what()).find("wrap_assign") == std::string::npos)
          return false;
      }
      if (!rejected || actual != before || !actual.OK()) return false;
      actual.wrap_assign(Variables_Set(x, y), BITS_8, UNSIGNED, OVERFLOW_WRAPS);
      if (actual != before || !actual.OK()) return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001043 */
bool wrapping_no_variables_obeys_constant_guards() {
  const Variable x(0), y(1);
  for (auto overflow : {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED, OVERFLOW_IMPOSSIBLE}) {
    for (bool false_guard : {false, true}) {
      TBox actual(2);
      actual.add_constraint(x >= 0);
      actual.add_constraint(x <= 2);
      actual.add_constraint(y == -3);
      const TBox before(actual);
      Constraint_System guard;
      guard.insert(Linear_Expression(0) >= (false_guard ? 1 : 0));
      actual.wrap_assign(Variables_Set(), BITS_8, UNSIGNED, overflow, &guard);
      if (actual.space_dimension() != 2 || !actual.OK()
          || (false_guard ? !actual.is_empty() : actual != before))
        return false;
      // The same constant truth table applies to the unique zero-dimensional
      // point. No wrapped variable may introduce a byte-range restriction.
      TBox zero(0);
      zero.wrap_assign(Variables_Set(), BITS_8, UNSIGNED, overflow, &guard);
      if (zero.space_dimension() != 0 || zero.is_empty() != false_guard || !zero.OK())
        return false;
    }
  }
  return true;
}

/*!
  \brief Check generic box wrapping preserves its supplied guard constraints.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001043
*/
bool
generic_box_fallback_preserves_the_guard_after_queued_bounds() {
  const Variable A(0), B(1);
  for (const int limit : {0, 3, 10, 127, 255}) {
#if PPL_COEFFICIENT_BITS == 8
    if (limit > 127) {
      continue;
    }
#endif
    Rational_Box initial(2), expected(2);
    for (const Variable x : {A, B}) {
      set_closed_interval(initial, x, 0, 256);
      set_closed_interval(expected, x, 0, 255);
    }
    const Rational_Box source(initial);
    Rational_Box actual(source);
    Constraint_System guard;
    guard.insert(A + B <= limit);
    const Constraint_System saved_guard(guard);
    const Variables_Set variables(A, B);
    const Variables_Set saved_variables(variables);

    // A is queued; B makes the collective product exceed 3. In the retained
    // leaf, the first guard sees two unbounded coordinates. Bounding A before
    // the second guard derives B <= limit; B's bounds are added afterwards.
    expected.add_constraint(B <= limit);
    Implementation::wrap_assign(actual, variables, BITS_8, UNSIGNED,
                                OVERFLOW_WRAPS, &guard, 3, false,
                                "Rational_Box generic guard control");
    print_constraints(actual, "*** generic fallback with guard ***");
    print_constraints(expected, "*** guard-order oracle ***");
    if (!actual.OK() || actual != expected || !source.OK()
        || source != initial || guard != saved_guard
        || variables != saved_variables)
      return false;
  }
  return true;
}

/*! @verifies PPL-SPEC-001043 */
bool
public_box_specialized_wrapping_is_an_unchanged_control() {
  const Variable A(0), B(1);
  for (const int limit : {0, 3, 10, 127, 255}) {
#if PPL_COEFFICIENT_BITS == 8
    if (limit > 127) {
      continue;
    }
#endif
    Rational_Box initial(2), expected(2);
    for (const Variable x : {A, B}) {
      set_closed_interval(initial, x, 0, 256);
      set_closed_interval(expected, x, 0, 255);
    }
    const Rational_Box source(initial);
    Rational_Box actual(source);
    Constraint_System guard;
    guard.insert(A + B <= limit);
    const Constraint_System saved_guard(guard);
    const Variables_Set variables(A, B);
    const Variables_Set saved_variables(variables);

    // The public Box member uses its specialized implementation. Its interval
    // guard extraction ignores this two-variable constraint, independently of
    // the generic implementation exercised by the preceding control.
    actual.wrap_assign(variables, BITS_8, UNSIGNED, OVERFLOW_WRAPS,
                       &guard, 3, false);
    print_constraints(actual, "*** specialized Box wrapping control ***");
    if (!actual.OK() || actual != expected || !source.OK()
        || source != initial || guard != saved_guard
        || variables != saved_variables)
      return false;
  }
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(unsigned_byte_wrap_closes_full_residue_hull);
  DO_TEST(wrapped_value_guard_restricts_coordinate_residues);
  DO_TEST(relational_wrapped_guards_preserve_coordinate_enclosure);
  DO_TEST(fractional_boundary_singleton_respects_wrapping_precision_envelope);
  DO_TEST(out_of_range_fractional_singleton_distinguishes_overflow_policies);
  DO_TEST(byte_interval_images);
  DO_TEST(byte_unary_guards);
  DO_TEST(byte_sparse_coordinates);
  DO_TEST(byte_relational_guard_enclosure);
  DO_TEST(byte_ignored_precision_parameters);
  DO_TEST(wrapping_rejects_dimensions_outside_the_box);
  DO_TEST(wrapping_no_variables_obeys_constant_guards);
  // The generic implementation constructs 256 in Coefficient, unlike Box.
#if !defined(PPL_NATIVE_INTEGERS) || PPL_COEFFICIENT_BITS != 8
  DO_TEST_F8(generic_box_fallback_preserves_the_guard_after_queued_bounds);
#endif
  DO_TEST(public_box_specialized_wrapping_is_an_unchanged_control);
END_MAIN

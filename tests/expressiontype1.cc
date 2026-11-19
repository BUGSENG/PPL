/* Test concrete-expression type descriptor metadata.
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

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl_header.hh"
#include <array>
#include <exception>
#include <iostream>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000981
  @verifies PPL-SPEC-000983
*/
const std::array<Bounded_Integer_Type_Width, 5> widths = {
  {BITS_8, BITS_16, BITS_32, BITS_64, BITS_128}};
/*!
  @verifies PPL-SPEC-000981
*/
const std::array<Bounded_Integer_Type_Representation, 2> representations = {
  {UNSIGNED, SIGNED_2_COMPLEMENT}};
/*!
  @verifies PPL-SPEC-000981
*/
const std::array<Bounded_Integer_Type_Overflow, 3> overflows = {
  {OVERFLOW_WRAPS, OVERFLOW_UNDEFINED, OVERFLOW_IMPOSSIBLE}};
/*!
  @verifies PPL-SPEC-000982
  @verifies PPL-SPEC-000983
*/
const std::array<Floating_Point_Format, 7> formats = {
  {IEEE754_HALF, IEEE754_SINGLE, IEEE754_DOUBLE, IEEE754_QUAD,
   INTEL_DOUBLE_EXTENDED, IBM_SINGLE, IBM_DOUBLE}};

/*!
  @verifies PPL-SPEC-000981
  @verifies PPL-SPEC-000983
*/
bool
matches_integer(const Concrete_Expression_Type& type,
                const Bounded_Integer_Type_Width width,
                const Bounded_Integer_Type_Representation representation,
                const Bounded_Integer_Type_Overflow overflow) {
  // The matching-kind precondition is checked before querying the getters.
  return type.is_bounded_integer() && !type.is_floating_point() &&
         type.bounded_integer_type_width() == width &&
         type.bounded_integer_type_representation() == representation &&
         type.bounded_integer_type_overflow() == overflow && type.OK();
}

/*!
  @verifies PPL-SPEC-000982
  @verifies PPL-SPEC-000983
*/
bool
matches_floating(const Concrete_Expression_Type& type,
                 const Floating_Point_Format format) {
  return type.is_floating_point() && !type.is_bounded_integer() &&
         type.floating_point_format() == format && type.OK();
}

/*! @verifies PPL-SPEC-000981 */
bool
bounded_integer_metadata() {
  for (const auto width : widths) {
    for (const auto representation : representations) {
      for (const auto overflow : overflows) {
        const auto type = Concrete_Expression_Type::bounded_integer(
          width, representation, overflow);
        const Concrete_Expression_Type copy(type);
        if (!matches_integer(type, width, representation, overflow) ||
            !matches_integer(copy, width, representation, overflow)) {
          return false;
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000982 */
bool
floating_format_metadata() {
  // Metadata does not require host support for these arithmetic formats.
  // All seven named formats are valid metadata, including formats whose
  // arithmetic is unavailable on this host.
  for (const auto format : formats) {
    const auto type = Concrete_Expression_Type::floating_point(format);
    const Concrete_Expression_Type copy(type);
    if (!matches_floating(type, format) || !matches_floating(copy, format)) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000983 */
bool
assignment_replaces_the_discriminator() {
  for (const auto format : formats) {
    for (const auto width : widths) {
      const auto integer = Concrete_Expression_Type::bounded_integer(
        width, SIGNED_2_COMPLEMENT, OVERFLOW_IMPOSSIBLE);
      const auto floating = Concrete_Expression_Type::floating_point(format);
      auto changed(integer);
      changed = floating;
      if (!matches_floating(changed, format) ||
          !matches_integer(integer, width, SIGNED_2_COMPLEMENT,
                           OVERFLOW_IMPOSSIBLE)) {
        return false;
      }
      changed = integer;
      if (!matches_integer(changed, width, SIGNED_2_COMPLEMENT,
                           OVERFLOW_IMPOSSIBLE) ||
          !matches_floating(floating, format)) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000983 */
bool
copied_values_are_independent() {
  const auto original = Concrete_Expression_Type::bounded_integer(
    BITS_8, UNSIGNED, OVERFLOW_WRAPS);
  auto first(original);
  const auto second(first);
  first = Concrete_Expression_Type::bounded_integer(
    BITS_128, SIGNED_2_COMPLEMENT, OVERFLOW_UNDEFINED);
  if (!matches_integer(first, BITS_128, SIGNED_2_COMPLEMENT,
                       OVERFLOW_UNDEFINED) ||
      !matches_integer(original, BITS_8, UNSIGNED, OVERFLOW_WRAPS) ||
      !matches_integer(second, BITS_8, UNSIGNED, OVERFLOW_WRAPS)) {
    return false;
  }
  first = Concrete_Expression_Type::floating_point(IEEE754_QUAD);
  const auto floating_copy(first);
  first = original;
  return matches_floating(floating_copy, IEEE754_QUAD) &&
         matches_integer(first, BITS_8, UNSIGNED, OVERFLOW_WRAPS) &&
         matches_integer(original, BITS_8, UNSIGNED, OVERFLOW_WRAPS);
}

// These are diagnostic tests, not numerical expression types.  An unnamed
// value inside an enumeration's C++ value range is valid to construct.  Feed
// it through the public factory and inspect only the returned value's OK()
// predicate; do not use it to construct or evaluate a concrete expression.
/*! @verifies PPL-SPEC-000983 */
bool
unnamed_integer_widths_fail_the_invariant_check() {
  // The largest named width is 128, so values from 0 through 255 are in
  // the enumeration's value range.  None of these three widths is named.
  const unsigned int invalid_widths[] = {0, 24, 255};
  for (const unsigned int width : invalid_widths) {
    const auto type = Concrete_Expression_Type::bounded_integer(
      static_cast<Bounded_Integer_Type_Width>(width), SIGNED_2_COMPLEMENT,
      OVERFLOW_IMPOSSIBLE);
    const Concrete_Expression_Type copy(type);
    if (type.OK() || copy.OK()) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000983 */
bool
unnamed_integer_overflow_fails_the_invariant_check() {
  // The named values are 0, 1 and 2; 3 is in the enumeration's value range.
  const auto type = Concrete_Expression_Type::bounded_integer(
    BITS_32, UNSIGNED, static_cast<Bounded_Integer_Type_Overflow>(3));
  const Concrete_Expression_Type copy(type);
  return !type.OK() && !copy.OK();
}

/*! @verifies PPL-SPEC-000983 */
bool
unnamed_floating_format_fails_the_invariant_check() {
  // The seven named values are 0 through 6; 7 is in the value range.
  const auto type = Concrete_Expression_Type::floating_point(
    static_cast<Floating_Point_Format>(7));
  const Concrete_Expression_Type copy(type);
  return !type.OK() && !copy.OK();
}

/*!
  \brief Run the expressiontype1 contract controls and report their outcome.
  @verifies PPL-SPEC-000981
  @verifies PPL-SPEC-000982
  @verifies PPL-SPEC-000983
*/
struct Test {
  const char* name;
  bool (*run)();
};

} // namespace

/*!
  \brief Run the expressiontype1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000981
  @verifies PPL-SPEC-000982
  @verifies PPL-SPEC-000983
*/
int
main() {
  const std::array<Test, 7> tests = {
    {{"bounded_integer_metadata", bounded_integer_metadata},
     {"floating_format_metadata", floating_format_metadata},
     {"assignment_replaces_the_discriminator",
      assignment_replaces_the_discriminator},
     {"copied_values_are_independent", copied_values_are_independent},
     {"unnamed_integer_widths_fail_the_invariant_check",
      unnamed_integer_widths_fail_the_invariant_check},
     {"unnamed_integer_overflow_fails_the_invariant_check",
      unnamed_integer_overflow_fails_the_invariant_check},
     {"unnamed_floating_format_fails_the_invariant_check",
      unnamed_floating_format_fails_the_invariant_check}}};
  initialize();
  bool ok = true;
  for (const Test& test : tests) {
    bool passed = false;
    try {
      passed = test.run();
    } catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    }
    std::cout << (passed ? "PASS: " : "FAIL: ") << test.name << '\n';
    ok = passed && ok;
  }
  // No descriptor or other PPL object outlives the explicit library lifetime.
  finalize();
  return ok ? 0 : 1;
}

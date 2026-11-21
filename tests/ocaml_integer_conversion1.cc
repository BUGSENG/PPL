/* Test OCaml conversion inlines with simulated tagged-integer ABIs.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).
Distributed under the GNU Affero General Public License, version 3 only. */

#include "ppl_test.hh"
#include <cstdint>
#include <cstddef>
#include <limits>

// These are ABI stubs, not a linked OCaml runtime.  They allow the actual
// conversion header to be tested even when OCaml is not installed.
#if defined(PPL_OCAML_TEST_BITS) && PPL_OCAML_TEST_BITS == 32
/*! @satisfies PPL-SPEC-001723 */
typedef int32_t intnat;
/*! @satisfies PPL-SPEC-001723 */
typedef uint32_t uintnat;
#else
/*! @satisfies PPL-SPEC-001723 */
typedef std::intptr_t intnat;
/*! @satisfies PPL-SPEC-001723 */
typedef std::uintptr_t uintnat;
#endif
/*! @satisfies PPL-SPEC-001723 */
typedef intnat value;

/*! @satisfies PPL-SPEC-001723 */
inline value
test_ocaml_val_long(intnat number) {
  return static_cast<value>((static_cast<uintnat>(number) << 1) | 1U);
}

#define Max_long (std::numeric_limits<intnat>::max() / 2)
#define Is_long(v) (((v) & 1) != 0)
#define Long_val(v) (static_cast<intnat>(v) >> 1)
#define Val_long(v) test_ocaml_val_long(static_cast<intnat>(v))

// The common inlines also define heap-view helpers. This integer-only ABI
// fixture must compile those bodies, but must never pretend to model an OCaml
// heap. Any accidental heap operation fails the test instead of returning a
// plausible mock value.
namespace {
/*!
  @satisfies PPL-SPEC-001723
*/
[[noreturn]] value
test_ocaml_heap_access(value, std::size_t = 0) {
  throw std::logic_error("OCaml heap access in tagged-integer fixture");
}
} // namespace

#define Custom_tag 255
#define Val_unit Val_long(0)
#define Tag_val(v) test_ocaml_heap_access(v)
#define Wosize_val(v) test_ocaml_heap_access(v)
#define Field(v, i) test_ocaml_heap_access(v, i)

namespace Parma_Polyhedra_Library::Interfaces::OCaml {
/*!
  @satisfies PPL-SPEC-001723
*/
[[noreturn]] void throw_ocaml_unsigned_argument_error(const char*);
/*!
  @satisfies PPL-SPEC-001723
*/
[[noreturn]] void throw_invalid_ocaml_domain_view();

/*!
  @satisfies PPL-SPEC-001723
*/
[[noreturn]] void
throw_ocaml_unsigned_argument_error(const char* message) {
  throw std::invalid_argument(message);
}

/*!
  @satisfies PPL-SPEC-001723
*/
[[noreturn]] void
throw_invalid_ocaml_domain_view() {
  throw std::logic_error("OCaml heap access in tagged-integer fixture");
}
} // namespace Parma_Polyhedra_Library::Interfaces::OCaml

#include "../interfaces/OCaml/ppl_ocaml_common_inlines.hh"

namespace {

using namespace Parma_Polyhedra_Library::Interfaces::OCaml;

/*!
  @verifies PPL-SPEC-001692
*/
template <typename Function>
bool
rejects_argument(const Function& operation) {
  try {
    operation();
  } catch (const std::invalid_argument&) {
    return true;
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001723
*/
bool
heap_access_is_rejected() {
  try {
    ocaml_domain_native_block(value(0));
  } catch (const std::logic_error& error) {
    return std::string(error.what()) == "OCaml heap access in tagged-integer fixture";
  }
  return false;
}

/*!
  @verifies PPL-SPEC-001692
*/
bool
tagged_integer_conversions() {
  const dimension_type maximum = static_cast<dimension_type>(Max_long);
  for (dimension_type number :
       {dimension_type(0), dimension_type(1), maximum}) {
    const value tagged = ppl_dimension_to_value(number);
    if (!Is_long(tagged) || Long_val(tagged) != static_cast<intnat>(number) ||
        value_to_ppl_dimension(tagged) != number) {
      return false;
    }
  }
  return build_ppl_Variable(Val_long(0)).id() == 0 &&
         value_to_unsigned<uint8_t>(Val_long(255)) == 255 &&
         value_to_unsigned<uint64_t>(Val_long(Max_long)) ==
           static_cast<uint64_t>(Max_long) &&
         rejects_argument([] {
           value_to_unsigned<unsigned>(value(0));
         }) &&
         rejects_argument([] {
           value_to_unsigned<unsigned>(Val_long(-1));
         }) &&
         rejects_argument([] {
           value_to_unsigned<uint8_t>(Val_long(256));
         }) &&
         rejects_argument([] {
           ppl_dimension_to_value(static_cast<dimension_type>(Max_long) + 1);
         }) &&
         rejects_argument([] {
           ppl_dimension_to_value(std::numeric_limits<dimension_type>::max());
         });
}

} // namespace

#if defined(PPL_OCAML_TEST_INVALID_SIGNED)
int
main() {
  return value_to_unsigned<int>(Val_long(0));
}
#elif defined(PPL_OCAML_TEST_INVALID_FLOAT)
int
main() {
  return static_cast<int>(value_to_unsigned<double>(Val_long(0)));
}
#else
BEGIN_MAIN
DO_TEST(tagged_integer_conversions);
DO_TEST(heap_access_is_rejected);
END_MAIN
#endif

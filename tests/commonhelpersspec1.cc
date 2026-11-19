/* Numerical result and rounding protocol tests.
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
#include "assign_or_swap.hh"
#include <array>
#include <bit>
#include <clocale>
#include <cctype>
#include <concepts>
#include <cstdint>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <tuple>
#include <vector>

namespace {

/*!
  @verifies PPL-SPEC-001633
  @verifies PPL-SPEC-001708
*/
struct Member_Transfer {
  int value;
  unsigned calls = 0;
  bool reject = false;

  /*!
    @verifies PPL-SPEC-001633
  */
  void
  assign_or_swap(Member_Transfer& from) {
    ++calls;
    if (reject) {
      throw std::runtime_error("member transfer");
    }
    value = from.value;
  }
};

/*!
  @verifies PPL-SPEC-001633
*/
struct Slow_Transfer {
  int value;
  inline static unsigned calls = 0;
};

/*!
  @verifies PPL-SPEC-001633
*/
void
swap(Slow_Transfer& to, Slow_Transfer& from) {
  ++Slow_Transfer::calls;
  std::swap(to.value, from.value);
}

/*!
  @verifies PPL-SPEC-001633
*/
struct Invariant {
  bool answer;
  mutable unsigned calls = 0;

  /*!
    @verifies PPL-SPEC-001633
  */
  bool
  OK() const {
    ++calls;
    return answer;
  }
};

/*!
  \brief Compile-time member-detection control for transfer and invariant
    dispatch.
  @verifies PPL-SPEC-001633
*/
struct Wrong_Member_Signatures {
  /*!
    \brief Compile-time member-detection control for transfer and invariant
      dispatch.
    @verifies PPL-SPEC-001633
  */
  [[maybe_unused]] void assign_or_swap(const Wrong_Member_Signatures&);
  /*!
    \brief Compile-time member-detection control for transfer and invariant
      dispatch.
    \return Whether the observation satisfies the independent expected
      result.
    @verifies PPL-SPEC-001633
  */
  [[maybe_unused]] bool OK();
};

/*!
  \brief Compile-time member-detection control for transfer and invariant
    dispatch.
  @verifies PPL-SPEC-001633
*/
struct Overloaded_Members {
  /*!
    \brief Compile-time member-detection control for transfer and invariant
      dispatch.
    @verifies PPL-SPEC-001633
  */
  [[maybe_unused]] void assign_or_swap(Overloaded_Members&);
  /*!
    \brief Compile-time member-detection control for transfer and invariant
      dispatch.
    @verifies PPL-SPEC-001633
  */
  [[maybe_unused]] void assign_or_swap(int);
  /*!
    \brief Compile-time member-detection control for transfer and invariant
      dispatch.
    \return Whether the observation satisfies the independent expected
      result.
    @verifies PPL-SPEC-001633
  */
  [[maybe_unused]] bool OK() const;
  /*!
    \brief Compile-time member-detection control for transfer and invariant
      dispatch.
    \return Whether the observation satisfies the independent expected
      result.
    @verifies PPL-SPEC-001633
  */
  [[maybe_unused]] bool OK(int) const;
};

/*!
  \brief Compile-time member-detection control for transfer and invariant
    dispatch.
  @verifies PPL-SPEC-001633
*/
class Private_Members {
  /*!
    \brief Compile-time member-detection control for transfer and invariant
      dispatch.
    @verifies PPL-SPEC-001633
  */
  [[maybe_unused]] void assign_or_swap(Private_Members&);
  /*!
    \brief Compile-time member-detection control for transfer and invariant
      dispatch.
    \return Whether the observation satisfies the independent expected
      result.
    @verifies PPL-SPEC-001633
  */
  [[maybe_unused]] bool OK() const;
};

/*!
  \brief Implicit interval-base view used only for classification checks.
  @verifies PPL-SPEC-000701
*/
struct Interval_Base_View {
  /*!
    \brief Implicit interval-base view used only for classification checks.
    \return Reference type used only by the compile-time conversion/admission
      check.
    @verifies PPL-SPEC-000701
  */
  [[maybe_unused]] operator const Interval_Base&() const;
};

static_assert(Is_Interval<Interval_Base>::value);
static_assert(Is_Interval<Rational_Interval>::value);
static_assert(Is_Interval<Interval_Base_View>::value);
static_assert(!Is_Interval<int>::value);

static_assert(Has_Assign_Or_Swap<Member_Transfer>::value);
static_assert(Has_OK<Invariant>::value);
static_assert(Has_Assign_Or_Swap<Overloaded_Members>::value);
static_assert(Has_OK<Overloaded_Members>::value);
static_assert(!Has_Assign_Or_Swap<Wrong_Member_Signatures>::value);
static_assert(!Has_OK<Wrong_Member_Signatures>::value);
static_assert(!Has_Assign_Or_Swap<Private_Members>::value);
static_assert(!Has_OK<Private_Members>::value);
static_assert(!Has_Assign_Or_Swap<int>::value);
static_assert(!Has_OK<int>::value);

template <typename T>
concept Has_Free_OK = requires(const T& value) { f_OK(value); };

template <typename T>
concept Has_Mutable_Transfer = requires(T& to, T& from) {
  assign_or_swap(to, from);
};

template <typename T>
concept Has_Const_Transfer = requires(T& to, const T& from) {
  assign_or_swap(to, from);
};

static_assert(Has_Free_OK<Invariant>);
static_assert(!Has_Free_OK<Wrong_Member_Signatures>);
static_assert(!Has_Free_OK<Private_Members>);
static_assert(Has_Mutable_Transfer<Member_Transfer>);
static_assert(!Has_Const_Transfer<Member_Transfer>);
static_assert(Has_Const_Transfer<int>);

static_assert(Is_Native<char>::value);
static_assert(Is_Native<long long>::value);
static_assert(Is_Native<unsigned long long>::value);
static_assert(Is_Native<mpz_class>::value);
static_assert(Is_Native<mpq_class>::value);
static_assert(Is_Native<float>::value == bool(PPL_SUPPORTED_FLOAT));
static_assert(Is_Native<double>::value == bool(PPL_SUPPORTED_DOUBLE));
static_assert(Is_Native<long double>::value == bool(PPL_SUPPORTED_LONG_DOUBLE));
static_assert(!Is_Native<bool>::value);
static_assert(!Is_Native<wchar_t>::value);
static_assert(!Is_Native<char8_t>::value);
static_assert(!Is_Native<const int>::value);
static_assert(!Is_Native<int&>::value);
} // namespace

namespace Parma_Polyhedra_Library {

/*!
  \brief Select swap-based transfer for the instrumented slow-copy value.
  @verifies PPL-SPEC-001633
*/
template <>
struct Slow_Copy<Slow_Transfer> : std::true_type {};
} // namespace Parma_Polyhedra_Library

namespace {

static_assert(Has_Mutable_Transfer<Slow_Transfer>);
static_assert(!Has_Const_Transfer<Slow_Transfer>);

/*!
  @verifies PPL-SPEC-001630
*/
template <typename U>
bool
bit_type() {
  constexpr unsigned width = std::numeric_limits<U>::digits;
  for (unsigned k = 0; k != width; ++k) {
    const U power = U(1) << k;
    if (clz(power) != width - 1 - k || ctz(power) != k) {
      return false;
    }
    for (U value : {power, U(power | (power - 1)),
                    U(std::numeric_limits<U>::max() ^ (power - 1))}) {
      if (clz(value) != unsigned(std::countl_zero(value)) ||
          ctz(value) != unsigned(std::countr_zero(value))) {
        return false;
      }
    }
  }
  U state = 1;
  for (unsigned i = 0; i != 4096; ++i) {
    state = state * U(1664525) + U(1013904223);
    if (state && (clz(state) != unsigned(std::countl_zero(state)) ||
                  ctz(state) != unsigned(std::countr_zero(state)))) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001630 */
bool
bit_positions() {
  for (unsigned k = 0; k != std::numeric_limits<unsigned long long>::digits;
       ++k) {
    if (msb_position(1ULL << k) != k) {
      return false;
    }
  }
  return bit_type<unsigned>() && bit_type<unsigned long>() &&
         bit_type<unsigned long long>();
}

/*! @verifies PPL-SPEC-001631 */
bool
dimensions_and_capacity() {
  for (dimension_type maximum = 0; maximum != 129; ++maximum) {
    for (dimension_type n = 0; n <= maximum; ++n) {
      const dimension_type expected = n < maximum / 2 ? 2 * (n + 1) : maximum;
      if (compute_capacity(n, maximum) != expected) {
        return false;
      }
    }
  }
  const dimension_type maximum = std::numeric_limits<dimension_type>::max();
  for (dimension_type n :
       {dimension_type(0), dimension_type(1), dimension_type(maximum / 2 - 1),
        maximum / 2, dimension_type(maximum - 1), maximum}) {
    const auto capacity = compute_capacity(n, maximum);
    if (capacity < n || capacity > maximum) {
      return false;
    }
  }
  for (dimension_type i :
       {dimension_type(0), dimension_type(1), dimension_type(0x7fffffffU),
        dimension_type(0x80000000U), maximum}) {
    if (hash_code_from_dimension(i) != int32_t(i % 2147483648ULL)) {
      return false;
    }
  }
  for (unsigned k = 0; k != std::numeric_limits<dimension_type>::digits;
       ++k) {
    const dimension_type bit = dimension_type(1) << k;
    if (least_significant_one_mask(bit) != bit ||
        least_significant_one_mask(maximum ^ (bit - 1)) != bit) {
      return false;
    }
  }
  return least_significant_one_mask(0) == 0;
}

/*! @verifies PPL-SPEC-001631 */
bool
iteration_and_characters() {
  std::vector<int> values{2, 3, 5, 7};
  const auto& read_only = values;
  static_assert(std::is_same_v<decltype(nth_iter(values, 0)),
                               std::vector<int>::iterator>);
  static_assert(std::is_same_v<decltype(nth_iter(read_only, 0)),
                               std::vector<int>::const_iterator>);
  for (dimension_type i = 0; i <= values.size(); ++i) {
    if (nth_iter(values, i) != values.begin() + i ||
        nth_iter(read_only, i) != read_only.begin() + i) {
      return false;
    }
  }
  std::vector<int> empty;
  if (nth_iter(empty, 0) != empty.end()) {
    return false;
  }
  const std::string old_locale = std::setlocale(LC_CTYPE, nullptr);
  if (!std::setlocale(LC_CTYPE, "C")) {
    return false;
  }
  bool result = true;
  for (unsigned byte = 0; byte <= UCHAR_MAX; ++byte) {
    const char value = static_cast<char>(static_cast<unsigned char>(byte));
    const bool whitespace = byte == 9 || byte == 10 || byte == 11 ||
                            byte == 12 || byte == 13 || byte == 32;
    result = result && is_space(value) == whitespace;
  }
  std::setlocale(LC_CTYPE, old_locale.c_str());
  return result;
}

/*! @verifies PPL-SPEC-001632 @verifies PPL-SPEC-000560 */
bool
memory_accounting() {
  const auto native = []<typename T>() {
    T value{};
    return external_memory_in_bytes(value) == 0 &&
           total_memory_in_bytes(value) == sizeof(T);
  };
  if (!native.operator()<int>() || !native.operator()<long long>()) {
    return false;
  }
#if PPL_SUPPORTED_DOUBLE
  if (!native.operator()<double>()) {
    return false;
  }
#endif // PPL_SUPPORTED_DOUBLE
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!native.operator()<long double>()) {
    return false;
  }
#endif // PPL_SUPPORTED_LONG_DOUBLE
  mpz_class integer;
  mpz_realloc2(integer.get_mpz_t(), 4096);
  if (integer != 0) {
    return false;
  }
  for (unsigned bits : {1U, 127U, 1024U, 2048U}) {
    mpz_setbit(integer.get_mpz_t(), bits);
    const auto expected =
      memory_size_type(integer.get_mpz_t()->_mp_alloc) * PPL_SIZEOF_MP_LIMB_T;
    if (external_memory_in_bytes(integer) != expected ||
        total_memory_in_bytes(integer) != expected + sizeof(integer)) {
      return false;
    }
  }
  mpq_class rational(integer, integer + 1);
  const auto expected =
    memory_size_type(mpq_numref(rational.get_mpq_t())->_mp_alloc +
                     mpq_denref(rational.get_mpq_t())->_mp_alloc) *
    PPL_SIZEOF_MP_LIMB_T;
  Checked_Number<mpq_class, Extended_Number_Policy> checked;
  checked.raw_value() = rational;
  return external_memory_in_bytes(rational) == expected &&
         total_memory_in_bytes(rational) == expected + sizeof(rational) &&
         total_memory_in_bytes(checked) ==
           total_memory_in_bytes(checked.raw_value()) &&
         checked.raw_value() == rational;
}

/*! @verifies PPL-SPEC-001633 */
bool
transfer_and_invariants() {
  Member_Transfer target{1}, source{9};
  assign_or_swap(target, source);
  if (target.value != 9 || source.value != 9 || target.calls != 1) {
    return false;
  }
  assign_or_swap(target, target);
  if (target.calls != 2 || target.value != 9) {
    return false;
  }
  target.reject = true;
  try {
    assign_or_swap(target, source);
    return false;
  } catch (const std::runtime_error&) {
  }
  if (target.calls != 3 || source.value != 9) {
    return false;
  }
  int a = 1, b = 7;
  assign_or_swap(a, b);
  if (a != 7 || b != 7) {
    return false;
  }
  Slow_Transfer x{2}, y{5};
  assign_or_swap(x, y);
  if (x.value != 5 || y.value != 2 || Slow_Transfer::calls != 1) {
    return false;
  }
  mpz_class z1(17), z2(29);
  const auto* limbs = z1.get_mpz_t()->_mp_d;
  assign_or_swap(z1, z2);
  if (z1 != 29 || z2 != 17 || z2.get_mpz_t()->_mp_d != limbs) {
    return false;
  }
  mpq_class q1(2, 3), q2(7, 11);
  assign_or_swap(q1, q2);
  if (q1 != mpq_class(7, 11) || q2 != mpq_class(2, 3)) {
    return false;
  }
  Invariant invariant{false};
  if (f_OK(invariant) || invariant.calls != 1) {
    return false;
  }
  invariant.answer = true;
  return f_OK(invariant) && invariant.calls == 2 && f_OK(a) && f_OK(z1) &&
         f_OK(q1);
}

/*! @verifies PPL-SPEC-001634 */
bool
representation_records() {
  for (Representation value : {DENSE, SPARSE}) {
    std::ostringstream output;
    ascii_dump(output, value);
    const std::string expected = value == DENSE ? "DENSE" : "SPARSE";
    if (output.str() != expected) {
      return false;
    }
    for (Representation initial : {DENSE, SPARSE}) {
      Representation restored = initial;
      std::istringstream input(" \n" + expected + " suffix");
      std::string suffix;
      if (!ascii_load(input, restored) || restored != value ||
          !(input >> suffix) || suffix != "suffix") {
        return false;
      }
    }
  }
  for (const char* invalid :
       {"", " ", "dense", "Sparse", "DENSE!", "UNKNOWN"}) {
    for (Representation initial : {DENSE, SPARSE}) {
      Representation value = initial;
      std::istringstream input(invalid);
      if (ascii_load(input, value) || value != initial) {
        return false;
      }
    }
  }
  Representation value = SPARSE;
  std::istringstream throwing;
  throwing.exceptions(std::ios::failbit);
  try {
    ascii_load(throwing, value);
    return false;
  } catch (const std::ios_base::failure&) {
  }
  std::ostringstream failed;
  failed.setstate(std::ios::badbit);
  ascii_dump(failed, value);
  if (!failed.bad() || value != SPARSE) {
    return false;
  }
  return value == SPARSE;
}
} // namespace

namespace {
/*!
  \brief Trait-shape control for native classification and checked adapters.
  @verifies PPL-SPEC-000556
  @verifies PPL-SPEC-000558
*/
struct Concept_Enum_Native { int value; };
/*!
  \brief Trait-shape control for native classification and checked adapters.
  @verifies PPL-SPEC-000556
  @verifies PPL-SPEC-000558
*/
struct Concept_Missing_Native {};
/*!
  \brief Trait-shape control for dirty-temporary strategy selection.
  @verifies PPL-SPEC-000899
*/
struct Concept_Enum_Slow {};
/*!
  \brief Trait-shape control for dirty-temporary strategy selection.
  @verifies PPL-SPEC-000899
*/
struct Concept_Missing_Slow {};
/*!
  \brief Unsupported cutoff criterion used to test constrained storage
    admission.
  @verifies PPL-SPEC-000682
*/
struct Concept_Unknown_Criterion {};
}
namespace Parma_Polyhedra_Library {
/*!
  \brief Trait-shape control for native classification and checked adapters.
  @verifies PPL-SPEC-000556
  @verifies PPL-SPEC-000558
*/
template <> struct Is_Native<Concept_Enum_Native> {
  /*!
    \brief Trait-shape control for native classification and checked
      adapters.
    @verifies PPL-SPEC-000556
    @verifies PPL-SPEC-000558
  */
  enum { value = 1 };
};
/*!
  \brief Trait-shape control for native classification and checked adapters.
  @verifies PPL-SPEC-000556
  @verifies PPL-SPEC-000558
*/
template <> struct Is_Native<Concept_Missing_Native> {};
/*!
  \brief Trait-shape control for dirty-temporary strategy selection.
  @verifies PPL-SPEC-000899
*/
template <> struct Slow_Copy<Concept_Enum_Slow> {
  /*!
    \brief Trait-shape control for dirty-temporary strategy selection.
    @verifies PPL-SPEC-000899
  */
  enum { value = 1 };
};
/*!
  \brief Trait-shape control for dirty-temporary strategy selection.
  @verifies PPL-SPEC-000899
*/
template <> struct Slow_Copy<Concept_Missing_Slow> {};
}
namespace {
template <typename T>
concept Has_Native_From_Wrapper = requires(const T& value) {
  typename Native_Checked_From_Wrapper<T>::Policy;
  Native_Checked_From_Wrapper<T>::raw_value(value);
};
template <typename T>
concept Has_Native_To_Wrapper = requires(T& value) {
  typename Native_Checked_To_Wrapper<T>::Policy;
  Native_Checked_To_Wrapper<T>::raw_value(value);
};
template <typename T>
concept Complete_Dispatch = requires { sizeof(T); };
template <typename T>
concept Has_Cutoff_Get = requires(const T& value) { value.get(); };

/*! @verifies PPL-SPEC-000558 Checks scalar adapter admission and reference identity.
    @verifies PPL-SPEC-000899 Checks both temporary-holder selections.
    @verifies PPL-SPEC-000682 Checks cutoff strategy admission and storage. */
bool
numeric_dispatch_constraints() {
  using Checked_Int = Checked_Number<int, Checked_Number_Transparent_Policy<int>>;
  static_assert(Native_Number<int> && Native_Number<char>);
  static_assert(Native_Number<mpz_class> && Native_Number<mpq_class>);
  static_assert(Native_Number<float> == bool(PPL_SUPPORTED_FLOAT));
  static_assert(Native_Number<double> == bool(PPL_SUPPORTED_DOUBLE));
  static_assert(Native_Number<long double> == bool(PPL_SUPPORTED_LONG_DOUBLE));
  static_assert(!Native_Number<bool> && !Native_Number<wchar_t>);
  static_assert(!Native_Number<char8_t> && !Native_Number<char16_t>);
  static_assert(!Native_Number<const int> && !Native_Number<int&>);
  static_assert(!Native_Number<Checked_Int> && !Native_Number<Variable>);
  static_assert(Native_Number<Concept_Enum_Native>);
  static_assert(!Native_Number<Concept_Missing_Native>);
  static_assert(C_Integer_Type<int> && C_Integer_Type<unsigned long long>);
  static_assert(!C_Integer_Type<bool> && !C_Integer_Type<const int>);
  static_assert(!C_Integer_Type<mpz_class> && !C_Integer_Type<double>);

  static_assert(Has_Native_From_Wrapper<int> && Has_Native_To_Wrapper<int>);
  static_assert(Has_Native_From_Wrapper<mpz_class> && Has_Native_To_Wrapper<mpq_class>);
  static_assert(Has_Native_From_Wrapper<Checked_Int> && Has_Native_To_Wrapper<Checked_Int>);
  static_assert(Has_Native_From_Wrapper<Concept_Enum_Native>);
  static_assert(!Has_Native_From_Wrapper<bool> && !Has_Native_To_Wrapper<bool>);
  static_assert(!Has_Native_From_Wrapper<const int> && !Has_Native_To_Wrapper<const int>);
  static_assert(!Has_Native_From_Wrapper<Variable> && !Has_Native_To_Wrapper<Variable>);
  static_assert(!Has_Native_From_Wrapper<Concept_Missing_Native>);
  static_assert(!Has_Native_To_Wrapper<Concept_Missing_Native>);
  static_assert(!Complete_Dispatch<Native_Checked_From_Wrapper<int, int>>);
  static_assert(!Complete_Dispatch<Native_Checked_To_Wrapper<int, int>>);
  static_assert(std::is_same_v<Native_Checked_From_Wrapper<int>::Policy,
                               Checked_Number_Transparent_Policy<int>>);
  static_assert(std::is_same_v<Native_Checked_To_Wrapper<int>::Policy,
                               Check_Overflow_Policy<int>>);
  static_assert(std::is_same_v<Native_Checked_To_Wrapper<Checked_Int>::Policy,
                               Checked_Number_Transparent_Policy<int>>);
  static_assert(std::is_base_of_v<Temp_Value_Holder<int>, Dirty_Temp<int>>);
  static_assert(std::is_base_of_v<Temp_Reference_Holder<mpz_class>, Dirty_Temp<mpz_class>>);
  static_assert(std::is_base_of_v<Temp_Reference_Holder<Concept_Enum_Slow>,
                                 Dirty_Temp<Concept_Enum_Slow>>);
  static_assert(!Complete_Dispatch<Dirty_Temp<Concept_Missing_Slow>>);
  static_assert(!Complete_Dispatch<Dirty_Temp<int, int>>);
  static_assert(!Has_Cutoff_Get<Val_Or_Ref<int, Concept_Unknown_Criterion>>);
  static_assert(!Has_Cutoff_Get<Val_Or_Ref<int, By_Value, int>>);
  static_assert(std::is_same_v<decltype(std::declval<const Val_Or_Ref<int, By_Value>&>().get()), int>);
  static_assert(std::is_same_v<decltype(std::declval<const Val_Or_Ref<int, By_Ref>&>().get()), const int&>);
  static_assert(std::is_same_v<decltype(std::declval<const Val_Or_Ref<mpz_class>&>().get()), const mpz_class&>);
  static_assert(Fit<signed char, -1>::value && !Fit<unsigned char, -1>::value);
  static_assert(!Fit<bool, 0>::value && !Fit<mpz_class, 0>::value);
  static_assert(!Fit<int, 1, int>::value);
  static_assert(std::is_same_v<Constant<0>::value_type, signed char>);
  static_assert(std::is_same_v<Constant<0, false>::value_type, unsigned char>);
  static_assert(std::is_same_v<Constant_<long long, 0, true, int>::value_type, long long>);
  static_assert(Checked::Safe_Int_Comparison<signed char, unsigned char>::value);
  static_assert(!Checked::Safe_Int_Comparison<int, unsigned int>::value);
  static_assert(Checked::Safe_Int_Comparison<long long, unsigned int>::value);
  static_assert(!Checked::Safe_Int_Comparison<mpz_class, int>::value);
  static_assert(std::is_same_v<decltype(std::declval<Variable>() == std::declval<Variable>()), Constraint>);
  static_assert(!std::regular<Variable>);

  int value = 7;
  Checked_Int checked(3);
  Val_Or_Ref<int, By_Ref> borrowed(value);
  Val_Or_Ref<int, By_Value> owned(value);
  Native_Checked_To_Wrapper<int>::raw_value(value) = 9;
  Native_Checked_To_Wrapper<Checked_Int>::raw_value(checked) = 5;
  return &Native_Checked_From_Wrapper<int>::raw_value(value) == &value &&
         &Native_Checked_From_Wrapper<Checked_Int>::raw_value(checked) == &checked.raw_value() &&
         &borrowed.get() == &value && borrowed.get() == 9 && owned.get() == 7 &&
         checked.raw_value() == 5;
}
}

namespace {
/*!
  \brief Adapter-conversion control for affine-expression constructor
    admission.
  @verifies PPL-SPEC-000072
*/
struct Constraint_Plain {};
/*!
  \brief Adapter-conversion control for affine-expression constructor
    admission.
  @verifies PPL-SPEC-000072
*/
struct Constraint_Public_Source : Expression_Adapter_Base {};
/*!
  \brief Adapter-conversion control for affine-expression constructor
    admission.
  @verifies PPL-SPEC-000072
*/
struct Constraint_Private_Source : private Expression_Adapter_Base {};
/*!
  \brief Adapter-conversion control for affine-expression constructor
    admission.
  @verifies PPL-SPEC-000072
*/
struct Constraint_Other_Source : Expression_Adapter_Base {};
/*!
  \brief Adapter-conversion control for affine-expression constructor
    admission.
  @verifies PPL-SPEC-000072
*/
struct Constraint_Ambiguous_Source
  : Constraint_Public_Source, Constraint_Other_Source {};
/*!
  \brief Adapter-conversion control for affine-expression constructor
    admission.
  @verifies PPL-SPEC-000072
*/
struct Constraint_Implicit_Source {
  /*!
    \brief Adapter-conversion control for affine-expression constructor
      admission.
    \return Reference type used only by the compile-time conversion/admission
      check.
    @verifies PPL-SPEC-000072
  */
  operator const Expression_Adapter_Base&() const;
};
/*!
  \brief Adapter-conversion control for affine-expression constructor
    admission.
  @verifies PPL-SPEC-000072
*/
struct Constraint_Explicit_Source {
  /*!
    \brief Adapter-conversion control for affine-expression constructor
      admission.
    \return Reference type used only by the compile-time conversion/admission
      check.
    @verifies PPL-SPEC-000072
  */
  explicit operator const Expression_Adapter_Base&() const;
};

template <typename To, typename From>
concept Has_Numeric_Assignment = requires(To& to, const From& from) {
  { Parma_Polyhedra_Library::assign_r(to, from, ROUND_NOT_NEEDED) }
    -> std::same_as<Result>;
};
template <typename T>
concept Has_Numeric_Classification = requires(const T& value) {
  { Parma_Polyhedra_Library::is_not_a_number(value) } -> std::same_as<bool>;
  { Parma_Polyhedra_Library::infinity_sign(value) } -> std::same_as<int>;
};
template <typename L, typename R>
concept Has_Checked_Addition = requires(const L& left, const R& right) {
  Parma_Polyhedra_Library::operator+(left, right);
};

/*! @verifies PPL-SPEC-000556 Checks raw/checked overload participation.
    @verifies PPL-SPEC-000844 Checks marker classification and assignment.
    @verifies PPL-SPEC-000072 Checks adapter admission and constructor arities. */
/*! @verifies PPL-SPEC-001709 Checks excluded and explicitly selected trait parameters. */
bool
constrained_numeric_overloads() {
  using C = Checked_Number<int, Checked_Number_Transparent_Policy<int>>;
  using A = Expression_Adapter<Linear_Expression>;
  static_assert(Native_Or_Checked_Number<int>);
  static_assert(Native_Or_Checked_Number<mpz_class>);
  static_assert(Native_Or_Checked_Number<C>);
  static_assert(Native_Or_Checked_Number<Concept_Enum_Native>);
  static_assert(!Native_Or_Checked_Number<const C>);
  static_assert(!Native_Or_Checked_Number<bool>);
  static_assert(!Native_Or_Checked_Number<Variable>);
  static_assert(Special_Marker<Minus_Infinity> && Special_Marker<Plus_Infinity>);
  static_assert(Special_Marker<Not_A_Number>);
  static_assert(!Special_Marker<const Plus_Infinity> && !Special_Marker<int>);
  static_assert(Has_Numeric_Assignment<int, long>);
  static_assert(Has_Numeric_Assignment<C, mpq_class>);
  static_assert(Has_Numeric_Assignment<mpz_class, C>);
  static_assert(Has_Numeric_Assignment<C, Plus_Infinity>);
  static_assert(Has_Numeric_Assignment<int, const int>);
  static_assert(!Has_Numeric_Assignment<const int, int>);
  static_assert(!Has_Numeric_Assignment<int, bool>);
  static_assert(!Has_Numeric_Assignment<bool, int>);
  static_assert(!Has_Numeric_Assignment<int, Variable>);
  static_assert(!Has_Numeric_Assignment<int, Constraint_Plain>);
  static_assert(Has_Numeric_Classification<C>);
  static_assert(Has_Numeric_Classification<mpq_class>);
  static_assert(!Has_Numeric_Classification<Variable>);
  static_assert(!Has_Numeric_Classification<bool>);
  static_assert(Has_Checked_Addition<C, int> && Has_Checked_Addition<int, C>);
  static_assert(!Has_Checked_Addition<C, bool>);
  static_assert(!Has_Checked_Addition<C, Constraint_Plain>);
  static_assert(std::is_constructible_v<C, Plus_Infinity>);
  static_assert(std::is_constructible_v<C, Plus_Infinity, Rounding_Dir>);
  static_assert(std::is_constructible_v<C, Plus_Infinity, bool>);
  static_assert(std::is_constructible_v<C, Plus_Infinity, Rounding_Dir, bool>);
  static_assert(Expression_Adapter_Source<A>);
  static_assert(Expression_Adapter_Source<Constraint_Public_Source>);
  static_assert(Expression_Adapter_Source<Constraint_Implicit_Source>);
  static_assert(!Expression_Adapter_Source<Constraint_Private_Source>);
  static_assert(!Expression_Adapter_Source<Constraint_Ambiguous_Source>);
  static_assert(!Expression_Adapter_Source<Constraint_Explicit_Source>);
  static_assert(!Expression_Adapter_Source<Constraint_Plain>);
  static_assert(std::is_constructible_v<Linear_Expression, const A&>);
  static_assert(std::is_constructible_v<Linear_Expression, const A&,
                                        Representation>);
  static_assert(std::is_constructible_v<Linear_Expression, const A&,
                                        dimension_type>);
  static_assert(std::is_constructible_v<Linear_Expression, const A&,
                                        dimension_type, Representation>);
  static_assert(std::is_constructible_v<Linear_Expression, const A&, void*>);
  static_assert(std::is_constructible_v<Linear_Expression, const A&,
                                        Representation, void*>);
  static_assert(std::is_same_v<decltype(std::declval<Variable>() ==
                                        std::declval<Variable>()), Constraint>);
  static_assert(!std::regular<Variable>);
  static_assert(!Interval_Source<Variable>);
  static_assert(!Interval_Constraint_Source<Variable>);
  return true;
}
} // namespace

namespace {

/*! @verifies PPL-SPEC-001708 Derives finite-domain containment from independent range and precision limits. */
template <typename To, typename From>
constexpr bool
finite_embedding_capacity() {
  if constexpr (std::is_same_v<To, From>) {
    return true;
  }
  else if constexpr (std::is_same_v<To, mpq_class>) {
    return true;
  }
  else if constexpr (std::is_same_v<To, mpz_class>) {
    return std::is_integral_v<From>;
  }
  else if constexpr (!std::is_arithmetic_v<From>) {
    return false;
  }
  else if constexpr (std::is_integral_v<To>) {
    return std::is_integral_v<From>
      && (!std::is_signed_v<From> || std::is_signed_v<To>)
      && (std::numeric_limits<To>::digits >= std::numeric_limits<From>::digits);
  }
  else if constexpr (std::is_integral_v<From>) {
    return (std::numeric_limits<To>::radix == 2)
      && (std::numeric_limits<To>::digits >= std::numeric_limits<From>::digits)
      && (std::numeric_limits<To>::max_exponent >= std::numeric_limits<From>::digits);
  }
  else {
    return (std::numeric_limits<To>::radix == std::numeric_limits<From>::radix)
      && (std::numeric_limits<To>::digits >= std::numeric_limits<From>::digits)
      && (std::numeric_limits<To>::max_exponent >= std::numeric_limits<From>::max_exponent)
      && ((std::numeric_limits<To>::min_exponent - std::numeric_limits<To>::digits)
          <= (std::numeric_limits<From>::min_exponent - std::numeric_limits<From>::digits));
  }
}

/*! @verifies PPL-SPEC-001708 Checks all certified destinations for one source family. */
template <typename From, typename Types, std::size_t... I>
constexpr bool
finite_embedding_destinations(std::index_sequence<I...>) {
  return ((!Checked::Safe_Conversion<std::tuple_element_t<I, Types>, From>::value
           || finite_embedding_capacity<std::tuple_element_t<I, Types>, From>()) && ...);
}

/*! @verifies PPL-SPEC-001708 Checks every ordered pair in the configured scalar families. */
template <typename Types, std::size_t... I>
constexpr bool
finite_embedding_pairs(std::index_sequence<I...> indices) {
  return (finite_embedding_destinations<std::tuple_element_t<I, Types>, Types>(indices) && ...);
}

/*! @verifies PPL-SPEC-001708 Checks all scalar certificates, identity and default false cases. */
bool
finite_embedding_certificates() {
  using Types = std::tuple<char, signed char, unsigned char, short, unsigned short,
                           int, unsigned int, long, unsigned long,
                           long long, unsigned long long, float, double,
                           long double, mpz_class, mpq_class>;
  static_assert(Checked::Safe_Conversion<Member_Transfer, Member_Transfer>::value);
  static_assert(!Checked::Safe_Conversion<Member_Transfer, int>::value);
  static_assert(!Checked::Safe_Conversion<int, Member_Transfer>::value);
  static_assert(finite_embedding_pairs<Types>(std::make_index_sequence<16>{}));
  return finite_embedding_pairs<Types>(std::make_index_sequence<16>{});
}

} // namespace

namespace {

/*! @verifies PPL-SPEC-001709 Checks a candidate against native limits without using Fit or C_Integer. */
template <typename T, long long Value>
constexpr bool
constant_candidate_fits() {
  if constexpr (std::is_signed_v<T>) {
    return (Value >= static_cast<long long>(std::numeric_limits<T>::min()))
      && (Value <= static_cast<long long>(std::numeric_limits<T>::max()));
  }
  else {
    return (Value >= 0)
      && (static_cast<unsigned long long>(Value)
          <= static_cast<unsigned long long>(std::numeric_limits<T>::max()));
  }
}

/*! @verifies PPL-SPEC-001709 Checks selection against an ordered candidate list rather than predecessor recursion. */
template <long long Value, bool Prefer_Signed>
constexpr bool
constant_selection_case() {
  using Candidates = std::tuple<signed char, unsigned char, short, unsigned short,
                                int, unsigned int, long, unsigned long, long long>;
  using Actual = typename Constant<Value, Prefer_Signed>::value_type;
  const auto check = []<std::size_t... I>(std::index_sequence<I...>) {
    const std::array<bool, sizeof...(I)> fits = {
      constant_candidate_fits<std::tuple_element_t<I, Candidates>, Value>()...
    };
    const std::array<bool, sizeof...(I)> selected = {
      std::is_same_v<Actual, std::tuple_element_t<I, Candidates>>...
    };
    for (std::size_t rank = 0; rank != 8; rank += 2) {
      if (fits[rank] || fits[rank + 1]) {
        const std::size_t preferred = rank + (Prefer_Signed ? 0 : 1);
        return selected[fits[preferred] ? preferred : rank + (Prefer_Signed ? 1 : 0)];
      }
    }
    return selected[8];
  };
  return check(std::make_index_sequence<9>{})
    && (Constant<Value, Prefer_Signed>::value == Value);
}

/*! @verifies PPL-SPEC-001709 Checks both preferences at integral representation transitions. */
template <long long... Value>
constexpr bool
constant_selection_values(std::integer_sequence<long long, Value...>) {
  return ((constant_selection_case<Value, true>()
           && constant_selection_case<Value, false>()) && ...);
}

/*! @verifies PPL-SPEC-001709 Checks negative, unsigned and final signed fallback boundaries. */
bool
integral_constant_selection() {
  using Values = std::integer_sequence<long long,
    LLONG_MIN, -4294967297LL, -2147483649LL, -2147483648LL,
    -65537, -32769, -32768, -129, -128, -1, 0, 1, 127, 128, 255, 256,
    32767, 32768, 65535, 65536, 2147483647LL, 2147483648LL,
    4294967295LL, 4294967296LL, LLONG_MAX>;
  static_assert(constant_selection_values(Values{}));
  static_assert(!Fit<const int, 0>::value && !Fit<int&, 0>::value);
  static_assert(!Fit<bool, 0>::value && !Fit<mpz_class, 0>::value);
  static_assert(!Fit<int, 0, int>::value);
  return constant_selection_values(Values{});
}

} // namespace

BEGIN_MAIN
DO_TEST(finite_embedding_certificates);
DO_TEST(integral_constant_selection);
DO_TEST(numeric_dispatch_constraints);
DO_TEST(constrained_numeric_overloads);
DO_TEST(bit_positions);
DO_TEST(dimensions_and_capacity);
DO_TEST(iteration_and_characters);
DO_TEST(memory_accounting);
DO_TEST(transfer_and_invariants);
DO_TEST(representation_records);
END_MAIN

/* Checked_Number class declaration.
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

#ifndef PPL_CHECKED_NUMBER_DEFS_HH
#define PPL_CHECKED_NUMBER_DEFS_HH 1

#include "Checked_Number_types.hh"
#include "checked_defs.hh"
#include "Slow_Copy.hh"
#include "Is_Native.hh"
#include <iosfwd>
#include <type_traits>

namespace Parma_Polyhedra_Library {

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000554 Supplies extended-value capabilities and
    NaN-class result handling without implicit conversion permission. */
struct Extended_Number_Policy {
  static constexpr bool check_overflow = true;
  static constexpr bool check_inf_add_inf = false;
  static constexpr bool check_inf_sub_inf = false;
  static constexpr bool check_inf_mul_zero = false;
  static constexpr bool check_div_zero = false;
  static constexpr bool check_inf_div_inf = false;
  static constexpr bool check_inf_mod = false;
  static constexpr bool check_sqrt_neg = false;
  static constexpr bool has_nan = true;
  static constexpr bool has_infinity = true;

  // `convertible' is intentionally not defined: the compile time
  // error on conversions is the expected behavior.

  static constexpr bool check_fpu_inexact = true;
  static constexpr bool check_fpu_nan_result = true;

  // ROUND_DEFAULT_CONSTRUCTOR is intentionally not defined.
  // ROUND_DEFAULT_OPERATOR is intentionally not defined.
  // ROUND_DEFAULT_FUNCTION is intentionally not defined.
  // ROUND_DEFAULT_INPUT is intentionally not defined.
  // ROUND_DEFAULT_OUTPUT is intentionally not defined.

  /*! \brief Throws for NaN-class outcomes and accepts other result classes.

    Delegate a NaN-class result to throw_result_exception(). A finite result
    or admitted infinity returns without further action; this policy does
    not turn every inexact or infinite outcome into an exception.

    @satisfies PPL-SPEC-000554

    \param r
    The arithmetic result or relation flags to inspect.
  */
  static void handle_result(Result r);
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! A policy checking for overflows.
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000553 Supplies checks for result-returning
    operations without defaults or automatic result handling. */
template <typename T>
struct Check_Overflow_Policy {
  static constexpr bool check_overflow = true;
  static constexpr bool check_inf_add_inf = false;
  static constexpr bool check_inf_sub_inf = false;
  static constexpr bool check_inf_mul_zero = false;
  static constexpr bool check_div_zero = false;
  static constexpr bool check_inf_div_inf = false;
  static constexpr bool check_inf_mod = false;
  static constexpr bool check_sqrt_neg = false;
  static constexpr bool has_nan = std::numeric_limits<T>::has_quiet_NaN;
  static constexpr bool has_infinity = std::numeric_limits<T>::has_infinity;
  static constexpr bool convertible = true;
  static constexpr bool check_fpu_inexact = true;
  static constexpr bool check_fpu_nan_result = true;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename T, typename Enable = void>
struct Native_Checked_From_Wrapper;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000558
*/
template <Native_Number T>
struct Native_Checked_From_Wrapper<T> {
  typedef Checked_Number_Transparent_Policy<T> Policy;
  /*!
    @satisfies PPL-SPEC-000558 */
  static const T& raw_value(const T& v) {
    return v;
  }
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000558
*/
template <typename T, typename P>
struct Native_Checked_From_Wrapper<Checked_Number<T, P> > {
  typedef P Policy;
  /*!
    @satisfies PPL-SPEC-000558 */
  static const T& raw_value(const Checked_Number<T, P>& v) {
    return v.raw_value();
  }
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <typename T, typename Enable = void>
struct Native_Checked_To_Wrapper;

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000161 Adapts native conversion destinations through checked overflow policy.
    @satisfies PPL-SPEC-000165 Enables result-returning range reports for native destinations. */
template <Native_Number T>
struct Native_Checked_To_Wrapper<T> {
  typedef Check_Overflow_Policy<T> Policy;
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Borrows a native destination through its checked
      overflow-conversion policy without changing the underlying scalar.
    \param v Raw scalar whose mutable storage is exposed.
    \return Reference to the raw scalar supplied by the caller.
    @satisfies PPL-SPEC-000161
    @satisfies PPL-SPEC-000165
  */
  #endif
  /* @satisfies PPL-SPEC-000161
     @satisfies PPL-SPEC-000165 */
  static T& raw_value(T& v) {
    return v;
  }
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000558
*/
template <typename T, typename P>
struct Native_Checked_To_Wrapper<Checked_Number<T, P> > {
  typedef P Policy;
  /*!
    @satisfies PPL-SPEC-000558 */
  static T& raw_value(Checked_Number<T, P>& v) {
    return v.raw_value();
  }
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000556
*/
template <typename T>
struct Is_Checked : public std::false_type {};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
  @satisfies PPL-SPEC-000556
*/
template <typename T, typename P>
struct Is_Checked<Checked_Number<T, P>> : public std::true_type {};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000556 */
template <typename T>
struct Is_Native_Or_Checked
  : public std::bool_constant<Is_Native<T>::value || Is_Checked<T>::value> {};

/*! @satisfies PPL-SPEC-000556 Classifies raw scalars and checked wrappers. */
template <typename T>
concept Native_Or_Checked_Number = bool(Is_Native_Or_Checked<T>::value);

/*! @satisfies PPL-SPEC-000844 Classifies typed special-value markers. */
template <typename T>
concept Special_Marker = bool(Is_Special<T>::value);

/*! \brief Dispatches raw-scalar and complete checked-wrapper construction.

  The checked specialization is a narrow friend of its exact wrapper type.
  No instance or per-object state is needed by this compile-time adapter.
*/
template <typename To>
struct Checked_Number_Construct;

//! A wrapper for numeric types implementing a given policy.
/*! \ingroup PPL_CXX_interface
  The wrapper and related functions implement an interface which is common
  to the supported scalar types. The second template parameter explicitly
  selects the checking, rounding and result-handling policy.
  @satisfies PPL-SPEC-000551 Requires only the policy capabilities used by
  each selected operation.
  @satisfies PPL-SPEC-000556 Owns independently copyable finite scalar storage.
*/
template <typename T, typename Policy>
class Checked_Number {
  // Conversion permission is a compile-time property. Keep this decision
  // in the checked class so a policy can grant it access to a private flag.
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Determines value-conversion availability from the selected policy
      compile-time permission flag.
    \return True exactly when the specified predicate holds.
    @satisfies PPL-SPEC-000558
  */
  #endif
  /* @satisfies PPL-SPEC-000558 */
  static consteval bool implicit_conversion_enabled() {
    if constexpr (requires {
      typename std::bool_constant<static_cast<bool>(Policy::convertible)>;
    }) {
      return static_cast<bool>(Policy::convertible);
    }
    else {
      return false;
    }
  }

public:

  //! \name Constructors
  //@{

  //! Default constructor.
  /*!
    @satisfies PPL-SPEC-000556 Initializes owned scalar storage to zero.
      @satisfies PPL-SPEC-000551 Requires no rounding default or handler. */
  Checked_Number();

  //! Copy constructor.
  /*!
    @satisfies PPL-SPEC-000556 Copies finite scalar ownership independently.
      @satisfies PPL-SPEC-000551 Copies without conversion-handler dispatch.
    @satisfies PPL-SPEC-000850 Copies admitted special values without policy conversion.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(const Checked_Number& y);

  /*! \brief Trivial value move for native integer storage; preserves the source.
      @satisfies PPL-SPEC-001639 */
  Checked_Number(Checked_Number&&)
    requires ((Is_Native<T>::value != 0) && std::is_integral_v<T>) = default;

  //! Direct initialization from a Checked_Number and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  template <typename From, typename From_Policy>
  Checked_Number(const Checked_Number<From, From_Policy>& y, Rounding_Dir dir);

  //! Direct initialization from a plain char and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(char y, Rounding_Dir dir);

  //! Direct initialization from a signed char and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(signed char y, Rounding_Dir dir);

  //! Direct initialization from a signed short and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(signed short y, Rounding_Dir dir);

  //! Direct initialization from a signed int and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(signed int y, Rounding_Dir dir);

  //! Direct initialization from a signed long and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(signed long y, Rounding_Dir dir);

  //! Direct initialization from a signed long long and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(signed long long y, Rounding_Dir dir);

  //! Direct initialization from an unsigned char and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(unsigned char y, Rounding_Dir dir);

  //! Direct initialization from an unsigned short and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(unsigned short y, Rounding_Dir dir);

  //! Direct initialization from an unsigned int and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(unsigned int y, Rounding_Dir dir);

  //! Direct initialization from an unsigned long and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(unsigned long y, Rounding_Dir dir);

  //! Direct initialization from an unsigned long long and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(unsigned long long y, Rounding_Dir dir);

#if PPL_SUPPORTED_FLOAT
  //! Direct initialization from a float and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy. */
  Checked_Number(float y, Rounding_Dir dir);
#endif

#if PPL_SUPPORTED_DOUBLE
  //! Direct initialization from a double and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy. */
  Checked_Number(double y, Rounding_Dir dir);
#endif

#if PPL_SUPPORTED_LONG_DOUBLE
  //! Direct initialization from a long double and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy. */
  Checked_Number(long double y, Rounding_Dir dir);
#endif

  //! Direct initialization from a rational and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(const mpq_class& y, Rounding_Dir dir);

  //! Direct initialization from an unbounded integer and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(const mpz_class& y, Rounding_Dir dir);

  //! Direct initialization from a C string and rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
    \param dir
    The rounding direction and associated checking flags.
  */
  Checked_Number(const char* y, Rounding_Dir dir);

  //! Direct initialization from special and rounding mode.
  /*!
    @satisfies PPL-SPEC-000848 Assigns a typed special marker and
      dispatches the result through the constructor policy.

    \param dir
    The rounding direction and associated checking flags.
    \param ignored
    An overload-selection argument whose value is ignored.
  */
  template <Special_Marker From>
  Checked_Number(const From&, Rounding_Dir dir, bool ignored = false);

  //! Direct initialization from a Checked_Number, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  template <typename From, typename From_Policy>
  explicit Checked_Number(const Checked_Number<From, From_Policy>& y);

  //! Direct initialization from a plain char, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(char y);

  //! Direct initialization from a signed char, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(signed char y);

  //! Direct initialization from a signed short, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(signed short y);

  //! Direct initialization from a signed int, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(signed int y);

  //! Direct initialization from a signed long, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(signed long y);

  //! Direct initialization from a signed long long, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(signed long long y);

  //! Direct initialization from an unsigned char, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(unsigned char y);

  //! Direct initialization from an unsigned short, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(unsigned short y);

  //! Direct initialization from an unsigned int, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(unsigned int y);

  //! Direct initialization from an unsigned long, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(unsigned long y);

  //! Direct initialization from an unsigned long long, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(unsigned long long y);

  //! Direct initialization from a float, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(float y);

  //! Direct initialization from a double, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(double y);

  //! Direct initialization from a long double, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(long double y);

  //! Direct initialization from a rational, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(const mpq_class& y);

  //! Direct initialization from an unbounded integer, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(const mpz_class& y);

  //! Direct initialization from a C string, default rounding mode.
  /*!
    @satisfies PPL-SPEC-000557 Converts finite source values and dispatches
      the result through the selected constructor policy.

    \param y
    The source value used to initialize this object.
  */
  Checked_Number(const char* y);

  //! Direct initialization from special, default rounding mode
  /*!
    @satisfies PPL-SPEC-000848 Assigns a typed special marker and
      dispatches the result through the constructor policy.

    \param ignored
    An overload-selection argument whose value is ignored.
  */
  template <Special_Marker From>
  Checked_Number(const From&, bool ignored = false);

  //@} // Constructors

  //! \name Accessors and Conversions
  //@{

  //! Conversion operator: returns a copy of the underlying numeric value.
  /*!
    @satisfies PPL-SPEC-000558 Returns an independent scalar copy when the
      policy permits conversion. */
  operator T() const requires (implicit_conversion_enabled());

  /*! \brief
    Borrows the owned mutable scalar without conversion or policy dispatch.

    The reference stays bound to the same subobject until owner destruction.
    Raw mutation must preserve its scalar representation and policy
    prerequisites.

    @satisfies PPL-SPEC-000051
    @satisfies PPL-SPEC-000558

    \return
    The raw value of the selected object.
  */
  T& raw_value();

  /*! \brief
    Borrows the owned read-only scalar without conversion or policy
    dispatch.

    The reference does not extend the owner lifetime and is not an
    independent value copy.

    @satisfies PPL-SPEC-000051
    @satisfies PPL-SPEC-000558

    \return
    The raw value of the selected object.
  */
  const T& raw_value() const;

  //@} // Accessors and Conversions

  /*! \brief Returns true without validating the underlying payload.

    This compatibility hook performs no structural or numerical checks.
    Callers must maintain the selected scalar representation and policy
    prerequisites, including canonical rational form where required.

    \return
    True without validating the underlying payload.
  @satisfies PPL-SPEC-001633
  */
  bool OK() const;

  //! Classifies *this.
  /*!
    Returns the appropriate Result characterizing:
    - whether \p *this is NaN,
      if \p nan is <CODE>true</CODE>;
    - whether \p *this is a (positive or negative) infinity,
      if \p inf is <CODE>true</CODE>;
    - the sign of \p *this,
      if \p sign is <CODE>true</CODE>.
    @satisfies PPL-SPEC-000322 Classifies admitted native floating-point values.
    @satisfies PPL-SPEC-000846 Selectively classifies native integer values.
    @satisfies PPL-SPEC-000847 Selectively classifies GMP integer and rational values.

    \param nan
    Whether to report NaN classification.
    \param inf
    Whether to report infinity classification.
    \param sign
    Whether to report the sign of a finite value.
    \return
    The appropriate Result characterizing: - whether \p *this is NaN, if \p
    nan is <CODE>true</CODE>; - whether \p *this is a (positive or negative)
    infinity, if \p inf is <CODE>true</CODE>; - the sign of \p *this, if \p
    sign is <CODE>true</CODE>.
  */
  Result classify(bool nan = true, bool inf = true, bool sign = true) const;

  //! \name Assignment Operators
  //@{

  /*! \brief
    Copies the same-type scalar value and returns this wrapper.

    Admit self-assignment. No converting-rounding default or policy handler
    is used; the selected scalar copy preserves admitted special values.

    @satisfies PPL-SPEC-000556
    @satisfies PPL-SPEC-000850

    \param y
    The checked number operand.
    \return
    A reference to \p *this after the update.
  */
  Checked_Number& operator=(const Checked_Number& y);

  /*! \brief
    Converts y with operator-default rounding and dispatches its result
    once.

    Return this wrapper if the handler returns normally. A handler exception
    does not imply rollback; retain the delegated assignment's destination
    guarantee.

    @satisfies PPL-SPEC-000557
    @satisfies PPL-SPEC-000848

    \param y
    The other input value.
    \return
    This wrapper if the handler returns normally. A handler exception does
    not imply rollback; retain the delegated assignment's destination
    guarantee.
  */
  template <typename From>
  Checked_Number& operator=(const From& y);

  //! Add and assign operator.
  /*!
    \param y
    The checked number operand.
    \return
    A reference to \p *this after the update.
  */
  template <typename From_Policy>
  Checked_Number& operator+=(const Checked_Number<T, From_Policy>& y);

  //! Add and assign operator.
  /*!
    @satisfies PPL-SPEC-000903 Applies same-storage arithmetic and one result-policy decision.

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  Checked_Number& operator+=(const T& y);

  //! Add and assign operator.
  /*!
    @satisfies PPL-SPEC-000905 Converts a different-storage operand before arithmetic.

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  template <Native_Or_Checked_Number From>
  Checked_Number<T, Policy>&
  operator+=(const From& y);

  //! Subtract and assign operator.
  /*!
    \param y
    The checked number operand.
    \return
    A reference to \p *this after the update.
  */
  template <typename From_Policy>
  Checked_Number& operator-=(const Checked_Number<T, From_Policy>& y);

  //! Subtract and assign operator.
  /*!
    @satisfies PPL-SPEC-000903 Applies same-storage arithmetic and one result-policy decision.

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  Checked_Number& operator-=(const T& y);

  //! Subtract and assign operator.
  /*!
    @satisfies PPL-SPEC-000905 Converts a different-storage operand before arithmetic.

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  template <Native_Or_Checked_Number From>
  Checked_Number<T, Policy>&
  operator-=(const From& y);

  //! Multiply and assign operator.
  /*!
    \param y
    The checked number operand.
    \return
    A reference to \p *this after the update.
  */
  template <typename From_Policy>
  Checked_Number& operator*=(const Checked_Number<T, From_Policy>& y);

  //! Multiply and assign operator.
  /*!
    @satisfies PPL-SPEC-000903 Applies same-storage arithmetic and one result-policy decision.

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  Checked_Number& operator*=(const T& y);

  //! Multiply and assign operator.
  /*!
    @satisfies PPL-SPEC-000905 Converts a different-storage operand before arithmetic.

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  template <Native_Or_Checked_Number From>
  Checked_Number<T, Policy>&
  operator*=(const From& y);

  //! Divide and assign operator.
  /*!
    \param y
    The checked number operand.
    \return
    A reference to \p *this after the update.
  */
  template <typename From_Policy>
  Checked_Number& operator/=(const Checked_Number<T, From_Policy>& y);

  //! Divide and assign operator.
  /*!
    @satisfies PPL-SPEC-000903 Applies same-storage arithmetic and one result-policy decision.

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  Checked_Number& operator/=(const T& y);

  //! Divide and assign operator.
  /*!
    @satisfies PPL-SPEC-000905 Converts a different-storage operand before arithmetic.

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  template <Native_Or_Checked_Number From>
  Checked_Number<T, Policy>&
  operator/=(const From& y);

  //! Compute remainder and assign operator.
  /*!
    \param y
    The checked number operand.
    \return
    A reference to \p *this after the update.
  */
  template <typename From_Policy>
  Checked_Number& operator%=(const Checked_Number<T, From_Policy>& y);

  //! Compute remainder and assign operator.
  /*!
    @satisfies PPL-SPEC-000903 Applies same-storage arithmetic and one result-policy decision.

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  Checked_Number& operator%=(const T& y);

  //! Compute remainder and assign operator.
  /*!
    @satisfies PPL-SPEC-000905 Converts a different-storage operand before arithmetic.

    \param y
    The other input value.
    \return
    A reference to \p *this after the update.
  */
  template <Native_Or_Checked_Number From>
  Checked_Number<T, Policy>&
  operator%=(const From& y);

  //@} // Assignment Operators


  //! \name Increment and Decrement Operators
  //@{

  //! Pre-increment operator.
  /*!
    @satisfies PPL-SPEC-000906 Mutates by one using the operator result policy.

    \return
    A reference to the updated iterator.
  */
  Checked_Number& operator++();

  /*! \brief Returns an owned entry snapshot and increments \c *this once.

      \return An owned copy of the entry value.

      @satisfies PPL-SPEC-001195
  */
  Checked_Number  operator++(int);

  //! Pre-decrement operator.
  /*!
    @satisfies PPL-SPEC-000906 Mutates by one using the operator result policy.

    \return
    A reference to the updated iterator.
  */
  Checked_Number& operator--();

  /*! \brief Returns an owned entry snapshot and decrements \c *this once.

      \return An owned copy of the entry value.

      @satisfies PPL-SPEC-001195
  */
  Checked_Number  operator--(int);

  //@} // Increment and Decrement Operators

private:
  friend struct Checked_Number_Construct<Checked_Number<T, Policy>>;
  /*!
    @satisfies PPL-SPEC-001197
  */
  struct Construct_Tag {};

  /*!
    @satisfies PPL-SPEC-000578
  */
  struct Representation_Tag {};

  /*! \brief Copies an admitted floating representation without arithmetic.
      @satisfies PPL-SPEC-000578 */
  Checked_Number(Representation_Tag, const T& source)
    requires std::is_floating_point_v<T>;

  /*! \brief Initializes owned scalar storage and converts without a handler.

    The source \p x is a live admitted source or a typed special marker.
    The request \p dir selects the conversion rounding mode.
    The output \p result receives the checked status on completion.

    No constructor rounding default or result handler is required. The scalar
    member is initialized before conversion accesses it during construction.
    See the definition for its complete-wrapper construction contract.
  */
  template <typename From>
  Checked_Number(Construct_Tag, const From& x, Rounding_Dir dir,
                 Result& result);

  //! The underlying numeric value.
  T v;
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \ingroup PPL_CXX_interface */
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000892 */
template <typename T, typename P>
struct Slow_Copy<Checked_Number<T, P>>
  : public std::bool_constant<Slow_Copy<T>::value> {};

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000321 Recognizes native floating-point NaNs.
    @satisfies PPL-SPEC-000846 Classifies policy-dependent native integer special values.
    @satisfies PPL-SPEC-000847 Classifies admitted GMP integer and rational special values. */
template <Native_Or_Checked_Number T>
bool
is_not_a_number(const T& x);

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000321 Recognizes native negative infinity.
    @satisfies PPL-SPEC-000846 Classifies policy-dependent native integer special values.
    @satisfies PPL-SPEC-000847 Classifies admitted GMP integer and rational special values. */
template <Native_Or_Checked_Number T>
bool
is_minus_infinity(const T& x);

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000321 Recognizes native positive infinity.
    @satisfies PPL-SPEC-000846 Classifies policy-dependent native integer special values.
    @satisfies PPL-SPEC-000847 Classifies admitted GMP integer and rational special values. */
template <Native_Or_Checked_Number T>
bool
is_plus_infinity(const T& x);

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000321 Returns the sign of a native floating-point infinity.
    @satisfies PPL-SPEC-000846 Classifies policy-dependent native integer special values.
    @satisfies PPL-SPEC-000847 Classifies admitted GMP integer and rational special values. */
template <Native_Or_Checked_Number T>
int
infinity_sign(const T& x);

/*! \relates Parma_Polyhedra_Library::Checked_Number
    Returns whether the value belongs to the extended integral domain:
    finite integers and admitted signed infinities are accepted; NaN is rejected.
    Finite integer membership additionally requires excluding both infinities.
    @satisfies PPL-SPEC-000323 Classifies native floating-point extended integrality.
    @satisfies PPL-SPEC-000846 Classifies native integer extended integrality.
    @satisfies PPL-SPEC-000847 Classifies GMP integer and rational extended integrality.

  \param x
  The first input value.
  \return
  Whether the value belongs to the extended integral domain: finite integers
  and admitted signed infinities are accepted; NaN is rejected. Finite
  integer membership additionally requires excluding both infinities.
*/
template <Native_Or_Checked_Number T>
bool
is_integer(const T& x);

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000849 Begins a native scalar lifetime with typed special assignment.
    @satisfies PPL-SPEC-001197 Begins a complete checked-wrapper lifetime without a result handler. */
template <Native_Or_Checked_Number To, Special_Marker From>
Result
construct(To& to, const From& x, Rounding_Dir dir);

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000324 Assigns a typed marker to native floating-point storage.
    @satisfies PPL-SPEC-000844 Assigns a typed special marker to native integer storage.
    @satisfies PPL-SPEC-000845 Assigns a typed special marker to GMP scalar storage. */
template <Native_Or_Checked_Number To, Special_Marker From>
Result
assign_r(To& to, const From& x, Rounding_Dir dir);

/*! \relates Parma_Polyhedra_Library::Checked_Number

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
@satisfies PPL-SPEC-000525
  @satisfies PPL-SPEC-000526
*/
template <Native_Or_Checked_Number To>
Result
assign_r(To& to, const char* x, Rounding_Dir dir);

/*! \relates Parma_Polyhedra_Library::Checked_Number

  \param to
  The destination value, updated by the operation.
  \param x
  The first input value.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
@satisfies PPL-SPEC-000525
  @satisfies PPL-SPEC-000526
*/
template <Native_Or_Checked_Number To, typename To_Policy>
Result
assign_r(To& to, char* x, Rounding_Dir dir);

#define PPL_DECLARE_FUNC1_A(name)                                              \
template <Native_Or_Checked_Number To, Native_Or_Checked_Number From>          \
Result                                                                         \
 PPL_U(name)(To& to, const From& x, Rounding_Dir dir);

/*!
  @satisfies PPL-SPEC-000091 Assigns a rational or integral source exactly to rational storage.
    @satisfies PPL-SPEC-000092 Assigns a finite floating-point source exactly to rational storage.
    @satisfies PPL-SPEC-000261 Assigns native or unbounded integer sources exactly to mpz storage.
    @satisfies PPL-SPEC-000341 Converts native integral sources to floating storage.
    @satisfies PPL-SPEC-000342 Delegates native integral floating conversions.
    @satisfies PPL-SPEC-000343 Assigns exact same-format or widening native values.
    @satisfies PPL-SPEC-000344 Computes directed native narrowing bounds.
    @satisfies PPL-SPEC-000345 Delegates native floating-point narrowing.
    @satisfies PPL-SPEC-000346 Converts finite native values at floating range limits. */
PPL_DECLARE_FUNC1_A(assign_r)
/*!
  @satisfies PPL-SPEC-000325 Assigns the exact finite native floor value.
    @satisfies PPL-SPEC-000511 Preserves an unbounded integral floor value.
    @satisfies PPL-SPEC-000835 Preserves finite same-storage native integer values. */
PPL_DECLARE_FUNC1_A(floor_assign_r)
/*!
  @satisfies PPL-SPEC-000325 Assigns the exact finite native ceiling value.
    @satisfies PPL-SPEC-000511 Preserves an unbounded integral ceiling value.
    @satisfies PPL-SPEC-000835 Preserves finite same-storage native integer values. */
PPL_DECLARE_FUNC1_A(ceil_assign_r)
/*!
  @satisfies PPL-SPEC-000325 Assigns exact finite native truncation.
    @satisfies PPL-SPEC-000511 Preserves an unbounded integral truncation value.
    @satisfies PPL-SPEC-000835 Preserves finite same-storage native integer values. */
PPL_DECLARE_FUNC1_A(trunc_assign_r)
/*!
  @satisfies PPL-SPEC-000326 Assigns exact finite native negation.
    @satisfies PPL-SPEC-000511 Assigns exact unbounded integer negation.
    @satisfies PPL-SPEC-000836 Assigns native integer negation or absolute value with range outcomes. */
PPL_DECLARE_FUNC1_A(neg_assign_r)
/*!
  @satisfies PPL-SPEC-000326 Assigns the exact finite native absolute value.
    @satisfies PPL-SPEC-000511 Assigns exact unbounded integer absolute value.
    @satisfies PPL-SPEC-000836 Assigns native integer negation or absolute value with range outcomes. */
PPL_DECLARE_FUNC1_A(abs_assign_r)
/*!
  @satisfies PPL-SPEC-000501 Assigns a rounded nonnegative native square root.
    @satisfies PPL-SPEC-000502 Assigns a rational precision-grid square-root bound.
    @satisfies PPL-SPEC-000519 Assigns a directed unbounded integer root.
    @satisfies PPL-SPEC-000840 Assigns a directed same-storage native integer square root. */
PPL_DECLARE_FUNC1_A(sqrt_assign_r)

#undef PPL_DECLARE_FUNC1_A

#define PPL_DECLARE_FUNC1_B(name)                                              \
template <Native_Or_Checked_Number To, Native_Or_Checked_Number From>          \
Result                                                                         \
 PPL_U(name)(To& to, const From& x, unsigned int exp, Rounding_Dir dir);

/*!
  @satisfies PPL-SPEC-000504 Adds an exact native power of two.
    @satisfies PPL-SPEC-000515 Adds an unbounded integer power of two.
    @satisfies PPL-SPEC-000837 Assigns same-storage native integer dyadic arithmetic. */
PPL_DECLARE_FUNC1_B(add_2exp_assign_r)
/*!
  @satisfies PPL-SPEC-000504 Subtracts an exact native power of two.
    @satisfies PPL-SPEC-000515 Subtracts an unbounded integer power of two.
    @satisfies PPL-SPEC-000837 Assigns same-storage native integer dyadic arithmetic. */
PPL_DECLARE_FUNC1_B(sub_2exp_assign_r)
/*!
  @satisfies PPL-SPEC-000505 Scales by an exact native power of two.
    @satisfies PPL-SPEC-000515 Scales an unbounded integer exactly.
    @satisfies PPL-SPEC-000837 Assigns same-storage native integer dyadic arithmetic. */
PPL_DECLARE_FUNC1_B(mul_2exp_assign_r)
/*!
  @satisfies PPL-SPEC-000505 Divides by an exact native power of two.
    @satisfies PPL-SPEC-000515 Rounds unbounded integer power-of-two division.
    @satisfies PPL-SPEC-000838 Assigns a directed same-storage native integer dyadic quotient. */
PPL_DECLARE_FUNC1_B(div_2exp_assign_r)
/*!
  @satisfies PPL-SPEC-000508 Assigns the exact centered native dyadic residue.
    @satisfies PPL-SPEC-000516 Assigns the centered unbounded dyadic residue.
    @satisfies PPL-SPEC-000839 Assigns a same-storage native integer dyadic residue. */
PPL_DECLARE_FUNC1_B(smod_2exp_assign_r)
/*!
  @satisfies PPL-SPEC-000509 Bounds the nonnegative native dyadic residue.
    @satisfies PPL-SPEC-000516 Assigns the nonnegative unbounded dyadic residue.
    @satisfies PPL-SPEC-000839 Assigns a same-storage native integer dyadic residue. */
PPL_DECLARE_FUNC1_B(umod_2exp_assign_r)

#undef PPL_DECLARE_FUNC1_B

#define PPL_DECLARE_FUNC2(name)                                                \
template <Native_Or_Checked_Number To,                                         \
          Native_Or_Checked_Number From1,                                      \
          Native_Or_Checked_Number From2>                                      \
Result                                                                         \
 PPL_U(name)(To& to, const From1& x, const From2& y, Rounding_Dir dir);

/*!
  @satisfies PPL-SPEC-000481 Assigns finite native floating-point addition.
    @satisfies PPL-SPEC-000484 Returns native arithmetic rounding outcomes.
    @satisfies PPL-SPEC-000511 Assigns the exact unbounded integer sum.
    @satisfies PPL-SPEC-000831 Assigns exact same-storage native integer arithmetic.
    @satisfies PPL-SPEC-000834 Reports native integer finite-range outcomes. */
PPL_DECLARE_FUNC2(add_assign_r)
/*!
  @satisfies PPL-SPEC-000481 Assigns finite native floating-point subtraction.
    @satisfies PPL-SPEC-000484 Returns native arithmetic rounding outcomes.
    @satisfies PPL-SPEC-000511 Assigns the exact unbounded integer difference.
    @satisfies PPL-SPEC-000831 Assigns exact same-storage native integer arithmetic.
    @satisfies PPL-SPEC-000834 Reports native integer finite-range outcomes. */
PPL_DECLARE_FUNC2(sub_assign_r)
/*!
  @satisfies PPL-SPEC-000482 Assigns finite native floating-point multiplication.
    @satisfies PPL-SPEC-000484 Returns native arithmetic rounding outcomes.
    @satisfies PPL-SPEC-000511 Assigns the exact unbounded integer product.
    @satisfies PPL-SPEC-000831 Assigns exact same-storage native integer arithmetic.
    @satisfies PPL-SPEC-000834 Reports native integer finite-range outcomes. */
PPL_DECLARE_FUNC2(mul_assign_r)
/*!
  @satisfies PPL-SPEC-000483 Assigns finite native floating-point division.
    @satisfies PPL-SPEC-000484 Returns native arithmetic rounding outcomes.
    @satisfies PPL-SPEC-000513 Assigns a directed unbounded integer quotient.
    @satisfies PPL-SPEC-000832 Assigns a directed native integer quotient.
    @satisfies PPL-SPEC-000834 Reports native integer quotient range outcomes. */
PPL_DECLARE_FUNC2(div_assign_r)
/*!
  @satisfies PPL-SPEC-000506 Rounds the exact truncated native quotient.
    @satisfies PPL-SPEC-000514 Assigns the exact truncated unbounded quotient.
    @satisfies PPL-SPEC-000833 Assigns an exact native integer truncated quotient or remainder.
    @satisfies PPL-SPEC-000834 Reports native integer quotient range outcomes. */
PPL_DECLARE_FUNC2(idiv_assign_r)
/*! @satisfies PPL-SPEC-000053 Computes the bounded remainder for named assignment.
  @satisfies PPL-SPEC-000507 Assigns the exact finite native remainder.
  @satisfies PPL-SPEC-000514 Assigns the exact signed unbounded remainder.
  @satisfies PPL-SPEC-000833 Assigns an exact native integer quotient or remainder.
  @satisfies PPL-SPEC-001654 Handles a policy-admitted infinite divisor.
*/
PPL_DECLARE_FUNC2(rem_assign_r)
/*! \brief Assigns the nonnegative gcd with policy-admitted infinities.

  Infinity is greatest for magnitude divisibility, above zero. Its sign
  does not matter: gcd(infinity, a) is abs(a), and two infinities give
  positive infinity. Finite operands retain the selected gcd prerequisites.
  A source-policy NaN takes precedence over infinity handling.

  \param to Destination; it may alias either source.
  \param x First source, interpreted using its own policy.
  \param y Second source, interpreted using its own policy.
  \param dir Rounding request for the selected numerical operation.
  \return The numerical outcome, including destination-policy rejection
  of an unsupported special value. A rejected payload has no value promise.

  @satisfies PPL-SPEC-000517 Assigns the nonnegative unbounded gcd.
  @satisfies PPL-SPEC-000841 Assigns a same-storage native integer gcd or lcm.
  @satisfies PPL-SPEC-001660 Implements the extended divisibility convention.
*/
PPL_DECLARE_FUNC2(gcd_assign_r)
/*! \brief Assigns the nonnegative lcm with policy-admitted infinities.

  Either infinity makes the result positive infinity, including when the
  other operand is zero. This is the join for magnitude divisibility with
  infinity above zero, rather than a rule for multiplying extended reals.
  Finite operands retain the selected lcm prerequisites; a source-policy
  NaN takes precedence over infinity handling.

  \param to Destination; it may alias either source.
  \param x First source, interpreted using its own policy.
  \param y Second source, interpreted using its own policy.
  \param dir Rounding request for the selected numerical operation.
  \return The numerical outcome, including destination-policy rejection
  of an unsupported special value. A rejected payload has no value promise.

  @satisfies PPL-SPEC-000517 Assigns the nonnegative unbounded lcm.
  @satisfies PPL-SPEC-000841 Assigns a same-storage native integer gcd or lcm.
  @satisfies PPL-SPEC-001660 Implements the extended divisibility convention.
*/
PPL_DECLARE_FUNC2(lcm_assign_r)
/*!
  @satisfies PPL-SPEC-000512 Accumulates an exact unbounded integer product.
    @satisfies PPL-SPEC-000521 Bounds the complete native accumulated sum.
    @satisfies PPL-SPEC-000523 Applies configured native accumulation precision.
    @satisfies PPL-SPEC-000842 Accumulates a native integer product with truthful intermediate outcomes. */
PPL_DECLARE_FUNC2(add_mul_assign_r)
/*!
  @satisfies PPL-SPEC-000512 Subtracts an exact unbounded integer product.
    @satisfies PPL-SPEC-000522 Bounds the complete native accumulated difference.
    @satisfies PPL-SPEC-000523 Applies configured native accumulation precision.
    @satisfies PPL-SPEC-000842 Accumulates a native integer product with truthful intermediate outcomes. */
PPL_DECLARE_FUNC2(sub_mul_assign_r)

#undef PPL_DECLARE_FUNC2

#define PPL_DECLARE_FUNC4(name)                                                \
template <Native_Or_Checked_Number To1,                                        \
          Native_Or_Checked_Number To2,                                        \
          Native_Or_Checked_Number To3,                                        \
          Native_Or_Checked_Number From1,                                      \
          Native_Or_Checked_Number From2>                                      \
Result                                                                         \
 PPL_U(name)(To1& to, To2& s, To3& t,                                          \
     const From1& x, const From2& y,                                           \
     Rounding_Dir dir);

/*! \brief
  Assigns a nonnegative gcd and Bezout coefficients for finite inputs.

  Successful finite computation gives to = s*x + t*y; the coefficient pair
  need not be unique. The selected finite implementation's input and
  intermediate representability requirements apply. Native floating storage
  requires integral sources and exactly representable magnitudes, Euclidean
  integer quotients, remainders and coefficient intermediates.

  Either source's admitted NaN or infinity requests NaN assignment to to,
  leaving s and t unchanged. Divisibility conventions at infinity do not
  extend the finite Bezout identity. Outputs must be pairwise distinct and
  separate from both sources, which may be the same object.

  \param to Gcd output, or the destination-policy NaN outcome on rejection.
  \param s Coefficient of x.
  \param t Coefficient of y.
  \param x First source, interpreted using its own policy.
  \param y Second source, interpreted using its own policy.
  \param dir Rounding request; ROUND_NOT_NEEDED requires valid finite input.
  \return The numerical outcome; unsupported NaN adds V_UNREPRESENTABLE
  without promising a value in to. No result handler is invoked.

  @satisfies PPL-SPEC-000518 Assigns an unbounded gcd and Bezout coefficients.
  @satisfies PPL-SPEC-000843 Assigns bounded gcd and Bezout coefficients.
  @satisfies PPL-SPEC-001661 Computes finite integral floating Bezout outputs.
  @satisfies PPL-SPEC-001662 Rejects specials before coefficient updates.
*/
PPL_DECLARE_FUNC4(gcdext_assign_r)

#undef PPL_DECLARE_FUNC4

//! \name Accessor Functions
//@{

//@} // Accessor Functions

//! \name Memory Size Inspection Functions
//@{

//! Returns the total size in bytes of the memory occupied by \p x.
/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000560 Reports the owned scalar total-size metric.

  \param x
  The checked number operand.
  \return
  The total size in bytes of the memory occupied by \p x.
*/
template <typename T, typename Policy>
memory_size_type
total_memory_in_bytes(const Checked_Number<T, Policy>& x);

//! Returns the size in bytes of the memory managed by \p x.
/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000560 Reports the owned scalar allocation metric.

  \param x
  The checked number operand.
  \return
  The size in bytes of the memory managed by \p x.
*/
template <typename T, typename Policy>
memory_size_type
external_memory_in_bytes(const Checked_Number<T, Policy>& x);

//@} // Memory Size Inspection Functions

//! \name Arithmetic Operators
//@{

//! Unary plus operator.
/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000906 Copies the value without a result-policy callback.

  \param x
  The checked number operand.
  \return
  The sum.
*/
template <typename T, typename Policy>
Checked_Number<T, Policy>
operator+(const Checked_Number<T, Policy>& x);

//! Unary minus operator.
/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000906 Returns numerical negation using the operator result policy.

  \param x
  The checked number operand.
  \return
  The negated operand.
*/
template <typename T, typename Policy>
Checked_Number<T, Policy>
operator-(const Checked_Number<T, Policy>& x);

//! Assigns to \p x largest integral value not greater than \p x.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000907 Applies the named transformation through the function result policy.

  \param x
  The checked number operand.
*/
template <typename T, typename Policy>
void
floor_assign(Checked_Number<T, Policy>& x);

//! Assigns to \p x largest integral value not greater than \p y.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000907 Applies the named transformation through the function result policy.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
*/
template <typename T, typename Policy>
void
floor_assign(Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y);

//! Assigns to \p x smallest integral value not less than \p x.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000907 Applies the named transformation through the function result policy.

  \param x
  The checked number operand.
*/
template <typename T, typename Policy>
void
ceil_assign(Checked_Number<T, Policy>& x);

//! Assigns to \p x smallest integral value not less than \p y.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000907 Applies the named transformation through the function result policy.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
*/
template <typename T, typename Policy>
void
ceil_assign(Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y);

//! Round \p x to the nearest integer not larger in absolute value.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000907 Applies the named transformation through the function result policy.

  \param x
  The checked number operand.
*/
template <typename T, typename Policy>
void
trunc_assign(Checked_Number<T, Policy>& x);

//! Assigns to \p x the value of \p y rounded to the nearest integer not larger in absolute value.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000907 Applies the named transformation through the function result policy.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
*/
template <typename T, typename Policy>
void
trunc_assign(Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y);

//! Assigns to \p x its negation.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000052 Assigns the mathematical integer negation.
  @satisfies PPL-SPEC-000907 Applies the named transformation through the function result policy.

  \param x
  The checked number operand.
*/
template <typename T, typename Policy>
void
neg_assign(Checked_Number<T, Policy>& x);

//! Assigns to \p x the negation of \p y.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000052 Assigns the mathematical integer negation.
  @satisfies PPL-SPEC-000907 Applies the named transformation through the function result policy.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
*/
template <typename T, typename Policy>
void
neg_assign(Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y);

//! Assigns to \p x its absolute value.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000052 Assigns the mathematical integer absolute value.
  @satisfies PPL-SPEC-000907 Applies the named transformation through the function result policy.

  \param x
  The checked number operand.
*/
template <typename T, typename Policy>
void
abs_assign(Checked_Number<T, Policy>& x);

//! Assigns to \p x the absolute value of \p y.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000052 Assigns the mathematical integer absolute value.
  @satisfies PPL-SPEC-000907 Applies the named transformation through the function result policy.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
*/
template <typename T, typename Policy>
void
abs_assign(Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y);

//! Assigns to \p x the value <CODE>x + y * z</CODE>.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000056 Adds an integral product to the entry destination value.
  @satisfies PPL-SPEC-000910 Accumulates the product using the function result policy.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \param z
  The checked number operand.
*/
template <typename T, typename Policy>
void
add_mul_assign(Checked_Number<T, Policy>& x,
               const Checked_Number<T, Policy>& y,
               const Checked_Number<T, Policy>& z);

//! Assigns to \p x the value <CODE>x - y * z</CODE>.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000056 Subtracts an integral product from the entry destination value.
  @satisfies PPL-SPEC-000910 Subtracts the product using the function result policy.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \param z
  The checked number operand.
*/
template <typename T, typename Policy>
void
sub_mul_assign(Checked_Number<T, Policy>& x,
               const Checked_Number<T, Policy>& y,
               const Checked_Number<T, Policy>& z);

//! Assigns to \p x the greatest common divisor of \p y and \p z.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000054 Assigns the nonnegative integral greatest common divisor.
  @satisfies PPL-SPEC-000909 Applies the integral divisor function through one result-policy decision.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \param z
  The checked number operand.
*/
template <typename T, typename Policy>
void
gcd_assign(Checked_Number<T, Policy>& x,
           const Checked_Number<T, Policy>& y,
           const Checked_Number<T, Policy>& z);

/*! \brief
  Assigns to \p x the greatest common divisor of \p y and \p z,
  setting \p s and \p t such that s*y + t*z = x = gcd(y, z).

  \param x
  The checked number operand.
  \param s
  Receives the Bezout coefficient of the first operand.
  \param t
  Receives the Bezout coefficient of the second operand.
  \param y
  The checked number operand.
  \param z
  The checked number operand.
*/
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000055 Assigns the greatest common divisor and Bezout coefficients.
  @satisfies PPL-SPEC-000909 Reports the completed Bezout outputs through one result-policy decision.
*/
template <typename T, typename Policy>
void
gcdext_assign(Checked_Number<T, Policy>& x,
              Checked_Number<T, Policy>& s,
              Checked_Number<T, Policy>& t,
              const Checked_Number<T, Policy>& y,
              const Checked_Number<T, Policy>& z);

//! Assigns to \p x the least common multiple of \p y and \p z.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000054 Assigns the nonnegative integral least common multiple.
  @satisfies PPL-SPEC-000909 Applies the integral divisor function through one result-policy decision.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \param z
  The checked number operand.
*/
template <typename T, typename Policy>
void
lcm_assign(Checked_Number<T, Policy>& x,
           const Checked_Number<T, Policy>& y,
           const Checked_Number<T, Policy>& z);

//! Assigns to \p x the value \f$ y \cdot 2^\mathtt{exp} \f$.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000911 Scales by a power of two using the function result policy.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \param exp
  The exponent of the power of two.
*/
template <typename T, typename Policy>
void
mul_2exp_assign(Checked_Number<T, Policy>& x,
                const Checked_Number<T, Policy>& y,
                unsigned int exp);

//! Assigns to \p x the value \f$ y / 2^\mathtt{exp} \f$.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000911 Divides by a power of two using the function result policy.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \param exp
  The exponent of the power of two.
*/
template <typename T, typename Policy>
void
div_2exp_assign(Checked_Number<T, Policy>& x,
                const Checked_Number<T, Policy>& y,
                unsigned int exp);

/*! \brief
  If \p z divides \p y, assigns to \p x the quotient of the integer
  division of \p y and \p z.

  \relates Parma_Polyhedra_Library::Checked_Number
  The behavior is undefined if \p z does not divide \p y.
  @satisfies PPL-SPEC-000053 Assigns the exact integral quotient.
  @satisfies PPL-SPEC-000908 Reports the exact quotient through one result-policy decision.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \param z
  The checked number operand.
*/
template <typename T, typename Policy>
void
exact_div_assign(Checked_Number<T, Policy>& x,
                 const Checked_Number<T, Policy>& y,
                 const Checked_Number<T, Policy>& z);

//! Assigns to \p x the integer square root of \p y.
/*! \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000057 Assigns the nonnegative floor square root.
  @satisfies PPL-SPEC-000912 Reports the nonnegative root through the function result policy.

  \param x
  The checked number operand.
  \param y
  The checked number operand.
*/
template <typename T, typename Policy>
void sqrt_assign(Checked_Number<T, Policy>& x,
                 const Checked_Number<T, Policy>& y);

//@} // Arithmetic Operators


//! \name Relational Operators and Comparison Functions
//@{

//! Equality operator.
/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000328 Compares finite native floating-point operands.
    @satisfies PPL-SPEC-000575 Compares exact integer and rational scalar values.
    @satisfies PPL-SPEC-000576 Compares mixed finite floating and exact values.
    @satisfies PPL-SPEC-000920 Applies extended ordering and unordered Boolean semantics.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare equal; \c false otherwise.
*/
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>
  requires ((Is_Checked<T1>::value || Is_Checked<T2>::value))
inline bool
operator==(const T1& x, const T2& y);

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000328 Compares finite native floating-point operands.
    @satisfies PPL-SPEC-000575 Compares exact integer and rational scalar values.
    @satisfies PPL-SPEC-000576 Compares mixed finite floating and exact values.
    @satisfies PPL-SPEC-000920 Applies extended ordering and unordered Boolean semantics. */
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>
inline bool
equal(const T1& x, const T2& y);

//! Disequality operator.
/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000328 Compares finite native floating-point operands.
    @satisfies PPL-SPEC-000575 Compares exact integer and rational scalar values.
    @satisfies PPL-SPEC-000576 Compares mixed finite floating and exact values.
    @satisfies PPL-SPEC-000920 Applies extended ordering and unordered Boolean semantics.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare unequal; \c false otherwise.
*/
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>
  requires ((Is_Checked<T1>::value || Is_Checked<T2>::value))
inline bool
operator!=(const T1& x, const T2& y);

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000328 Compares finite native floating-point operands.
    @satisfies PPL-SPEC-000575 Compares exact integer and rational scalar values.
    @satisfies PPL-SPEC-000576 Compares mixed finite floating and exact values.
    @satisfies PPL-SPEC-000920 Applies extended ordering and unordered Boolean semantics. */
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>
inline bool
not_equal(const T1& x, const T2& y);

//! Greater than or equal to operator.
/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000328 Compares finite native floating-point operands.
    @satisfies PPL-SPEC-000575 Compares exact integer and rational scalar values.
    @satisfies PPL-SPEC-000576 Compares mixed finite floating and exact values.
    @satisfies PPL-SPEC-000920 Applies extended ordering and unordered Boolean semantics.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare in nonincreasing order; \c false
  otherwise.
*/
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>
  requires ((Is_Checked<T1>::value || Is_Checked<T2>::value))
inline bool
operator>=(const T1& x, const T2& y);

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000328 Compares finite native floating-point operands.
    @satisfies PPL-SPEC-000575 Compares exact integer and rational scalar values.
    @satisfies PPL-SPEC-000576 Compares mixed finite floating and exact values.
    @satisfies PPL-SPEC-000920 Applies extended ordering and unordered Boolean semantics. */
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>
inline bool
greater_or_equal(const T1& x, const T2& y);

//! Greater than operator.
/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000328 Compares finite native floating-point operands.
    @satisfies PPL-SPEC-000575 Compares exact integer and rational scalar values.
    @satisfies PPL-SPEC-000576 Compares mixed finite floating and exact values.
    @satisfies PPL-SPEC-000920 Applies extended ordering and unordered Boolean semantics.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare in strictly decreasing order; \c false
  otherwise.
*/
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>
  requires ((Is_Checked<T1>::value || Is_Checked<T2>::value))
inline bool
operator>(const T1& x, const T2& y);

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000328 Compares finite native floating-point operands.
    @satisfies PPL-SPEC-000575 Compares exact integer and rational scalar values.
    @satisfies PPL-SPEC-000576 Compares mixed finite floating and exact values.
    @satisfies PPL-SPEC-000920 Applies extended ordering and unordered Boolean semantics. */
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>
inline bool
greater_than(const T1& x, const T2& y);

//! Less than or equal to operator.
/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000328 Compares finite native floating-point operands.
    @satisfies PPL-SPEC-000575 Compares exact integer and rational scalar values.
    @satisfies PPL-SPEC-000576 Compares mixed finite floating and exact values.
    @satisfies PPL-SPEC-000920 Applies extended ordering and unordered Boolean semantics.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare in nondecreasing order; \c false
  otherwise.
*/
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>
  requires ((Is_Checked<T1>::value || Is_Checked<T2>::value))
inline bool
operator<=(const T1& x, const T2& y);

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000328 Compares finite native floating-point operands.
    @satisfies PPL-SPEC-000575 Compares exact integer and rational scalar values.
    @satisfies PPL-SPEC-000576 Compares mixed finite floating and exact values.
    @satisfies PPL-SPEC-000920 Applies extended ordering and unordered Boolean semantics. */
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>
inline bool
less_or_equal(const T1& x, const T2& y);

//! Less than operator.
/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000328 Compares finite native floating-point operands.
    @satisfies PPL-SPEC-000575 Compares exact integer and rational scalar values.
    @satisfies PPL-SPEC-000576 Compares mixed finite floating and exact values.
    @satisfies PPL-SPEC-000920 Applies extended ordering and unordered Boolean semantics.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  \c true if the operands compare in strictly increasing order; \c false
  otherwise.
*/
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>
  requires ((Is_Checked<T1>::value || Is_Checked<T2>::value))
inline bool
operator<(const T1& x, const T2& y);

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000328 Compares finite native floating-point operands.
    @satisfies PPL-SPEC-000575 Compares exact integer and rational scalar values.
    @satisfies PPL-SPEC-000576 Compares mixed finite floating and exact values.
    @satisfies PPL-SPEC-000920 Applies extended ordering and unordered Boolean semantics. */
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>
inline bool
less_than(const T1& x, const T2& y);

/*! \brief
  Returns \f$-1\f$, \f$0\f$ or \f$1\f$ depending on whether the value
  of \p x is negative, zero or positive, respectively.

  Require an ordered value/pair. An unordered NaN relation throws the
  integer value zero; no policy result handler is dispatched.

  \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000051 Returns the sign of a finite integral coefficient.
  @satisfies PPL-SPEC-000099 Reports the sign of a finite canonical rational.
  @satisfies PPL-SPEC-000327 Reports the sign of a finite native floating-point value.
  @satisfies PPL-SPEC-000575 Reports the mathematical sign of exact scalar values.
  @satisfies PPL-SPEC-000920 Reports the sign of an admitted infinity.

  \param x
  The first input value.
  \return
  \f$-1\f$, \f$0\f$ or \f$1\f$ depending on whether the value of \p x is
  negative, zero or positive, respectively.
*/
template <Native_Or_Checked_Number From>
inline int
sgn(const From& x);

/*! \brief
  Returns a negative, zero or positive value depending on whether
  \p x is lower than, equal to or greater than \p y, respectively.

  Require an ordered value/pair. An unordered NaN relation throws the
  integer value zero; no policy result handler is dispatched.

  \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000051 Compares finite integral coefficient values.
  @satisfies PPL-SPEC-000099 Compares finite canonical rational values.
  @satisfies PPL-SPEC-000328 Compares finite native floating-point values.
  @satisfies PPL-SPEC-000575 Orders exact integer and rational scalar values.
  @satisfies PPL-SPEC-000576 Orders mixed finite floating and exact values.
  @satisfies PPL-SPEC-000920 Orders admitted non-NaN extended values.

  \param x
  The first input value.
  \param y
  The other input value.
  \return
  A negative, zero or positive value depending on whether \p x is lower
  than, equal to or greater than \p y, respectively.
*/
template <Native_Or_Checked_Number From1, Native_Or_Checked_Number From2>
inline int
cmp(const From1& x, const From2& y);

//@} // Relational Operators and Comparison Functions

//! \name Input-Output Operators
//@{

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000529 Writes mathematical numeric text without source mutation. */
template <Native_Or_Checked_Number T>
Result
output(std::ostream& os, const T& x, const Numeric_Format& format,
       Rounding_Dir dir);

//! Output operator.
/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000530 Integrates numeric output with the checked policy.

  \param os
  The stream to which the representation is written.
  \param x
  The checked number operand.
  \return
  The output stream, after insertion.
*/
template <typename T, typename Policy>
std::ostream&
operator<<(std::ostream& os, const Checked_Number<T, Policy>& x);

/*! \brief
  Writes an ASCII machine dump of a native or checked number.

  Exact number types use their ordinary stream representation. Inexact
  types, including native floating point values and checked wrappers, use
  hexadecimal object bytes followed by a parenthesized readable value.
  The latter is a machine format for the same number type and ABI;
  use output() for mathematical text.
  \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000571 Emits exact scalar persistence records.
  @satisfies PPL-SPEC-000572 Emits byte-authoritative finite floating records.
  @satisfies PPL-SPEC-000574 Uses ordinary output stream delivery semantics.

  \param s
  The stream to which the representation is written.
  \param t
  The value whose representation is written.
*/
template <Native_Or_Checked_Number T>
void
ascii_dump(std::ostream& s, const T& t);

//! Input function.
/*!
  \relates Parma_Polyhedra_Library::Checked_Number

  \param is
  Input stream to read from;

  \param x
  Number (possibly extended) to assign to in case of successful reading;

  \param dir
  Rounding mode to be applied.

  \return
  Result of the input operation.  Success, success with imprecision,
  overflow, parsing error: all possibilities are taken into account,
  checked for, and properly reported.

  @satisfies PPL-SPEC-000525 Interprets finite numeric token syntax exactly.
  @satisfies PPL-SPEC-000526 Reports rational parsing and stream outcomes.
  @satisfies PPL-SPEC-000527 Converts parsed tokens into integral storage.
  @satisfies PPL-SPEC-000528 Converts parsed tokens into native floating storage.

  This function attempts reading a (possibly extended) number from the given
  stream \p is, possibly rounding as specified by \p dir, assigning the result
  to \p x upon success, and returning the appropriate Result.

  <B>Resource limit.</B> When exact rational expansion is needed,
  the bits added by uncancelled radix powers are bounded separately
  on the numerator and denominator. The allowance is \f$2^{26}\f$
  bits plus twice the combined bit budgets of the literal mantissa
  digits. A digit's bit budget is the ceiling of the binary logarithm
  of its radix. This counts zero digits written explicitly. An input
  exceeding this conservative allowance sets <CODE>failbit</CODE> on
  \p is and returns <CODE>V_CVT_STR_UNK</CODE>. Native destinations
  first classify magnitudes where possible without exact expansion.

  The input syntax allows the specification of:
  - plain base-10 integer numbers as <CODE>34976098</CODE>,
    <CODE>-77</CODE> and <CODE>+13</CODE>;
  - base-10 integer numbers in scientific notation as <CODE>15e2</CODE>
    and <CODE>15*^2</CODE> (both meaning \f$15 \cdot 10^2 = 1500\f$),
    <CODE>9200e-2</CODE> and <CODE>-18*^+11111111111111111</CODE>;
  - base-10 rational numbers in fraction notation as
    <CODE>15/3</CODE> and <CODE>15/-3</CODE>;
  - base-10 rational numbers in fraction/scientific notation as
    <CODE>15/30e-1</CODE> (meaning \f$5\f$) and <CODE>15*^-3/29e2</CODE>
    (meaning \f$3/580000\f$);
  - base-10 rational numbers in floating point notation as
    <CODE>71.3</CODE> (meaning \f$713/10\f$) and
    <CODE>-0.123456</CODE> (meaning \f$-1929/15625\f$);
  - base-10 rational numbers in floating point scientific notation as
    <CODE>2.2e-1</CODE> (meaning \f$11/50\f$) and <CODE>-2.20001*^+3</CODE>
    (meaning \f$-220001/100\f$);
  - integers and rationals (in fractional, floating point and scientific
    notations) specified by using Mathematica-style bases, in the range
    from 2 to 36, as
    <CODE>2^^11</CODE> (meaning \f$3\f$),
    <CODE>36^^z</CODE> (meaning \f$35\f$),
    <CODE>36^^xyz</CODE> (meaning \f$44027\f$),
    <CODE>2^^11.1</CODE> (meaning \f$7/2\f$),
    <CODE>10^^2e3</CODE> (meaning \f$2000\f$),
    <CODE>8^^2e3</CODE> (meaning \f$1024\f$),
    <CODE>8^^2.1e3</CODE> (meaning \f$1088\f$),
    <CODE>8^^20402543.120347e7</CODE> (meaning \f$9073863231288\f$),
    <CODE>8^^2.1</CODE> (meaning \f$17/8\f$);
    note that the base and the exponent are always written as plain
    base-10 integer numbers; also, when an ambiguity may arise, the
    character <CODE>e</CODE> is interpreted as a digit, so that
    <CODE>16^^1e2</CODE> (meaning \f$482\f$) is different from
    <CODE>16^^1*^2</CODE> (meaning \f$256\f$);
  - the C-style hexadecimal prefix <CODE>0x</CODE> is interpreted as
    the Mathematica-style prefix <CODE>16^^</CODE>;
  - the C-style binary exponent indicator <CODE>p</CODE> can only be used
    when base 16 has been specified; if used, the exponent will be
    applied to base 2 (instead of base 16, as is the case when the
    indicator <CODE>e</CODE> is used);
  - special values like <CODE>inf</CODE> and <CODE>+inf</CODE>
    (meaning \f$+\infty\f$), <CODE>-inf</CODE> (meaning \f$-\infty\f$),
    and <CODE>nan</CODE> (meaning "not a number").

  The rationale behind the accepted syntax can be summarized as follows:
  - if the syntax is accepted by Mathematica, then this function
    accepts it with the same semantics;
  - if the syntax is acceptable as standard C++ integer or floating point
    literal (except for octal notation and type suffixes, which are not
    supported), then this function accepts it with the same semantics;
  - natural extensions of the above are accepted with the natural
    extensions of the semantics;
  - special values are accepted.

  Valid syntax is more formally and completely specified by the
  following grammar, with the additional provisos that everything is
  <EM>case insensitive</EM>, that the syntactic category
  <CODE>BDIGIT</CODE> is further restricted by the current base
  and that for all bases above 14, any <CODE>e</CODE> is always
  interpreted as a digit and never as a delimiter for the exponent part
  (if such a delimiter is desired, it has to be written as <CODE>*^</CODE>).

\code
number  : NAN                                   INF     : 'inf'
        | SIGN INF                                      ;
        | INF
        | num                                   NAN     : 'nan'
        | num DIV num                                   ;
        ;
                                                SIGN    : '-'
num     : u_num                                         | '+'
        | SIGN u_num                                    ;

u_num   : u_num1                                EXP     : 'e'
        | HEX u_num1                                    | 'p'
        | base BASE u_num1                              | '*^'
        ;                                               ;
                                                POINT   : '.'
u_num1  : mantissa                                      ;
        | mantissa EXP exponent
        ;                                       DIV     : '/'
                                                        ;
mantissa: bdigits
        | POINT bdigits                         MINUS   : '-'
        | bdigits POINT                                 ;
        | bdigits POINT bdigits
        ;                                       PLUS    : '+'
                                                ;
exponent: SIGN digits
        | digits                                HEX     : '0x'
        ;                                       ;

bdigits : BDIGIT                                BASE    : '^^'
        | bdigits BDIGIT                                ;
        ;
                                                DIGIT   : '0' .. '9'
digits  : DIGIT                                         ;
        | digits DIGIT
        ;                                       BDIGIT  : '0' .. '9'
                                                        | 'a' .. 'z'
                                                        ;
\endcode
*/
template <Native_Or_Checked_Number T>
Result
input(T& x, std::istream& is, Rounding_Dir dir);

/*! \brief Reads with the policy input default and handles the numeric result.

  Accepts the syntax and applies the resource limit documented for input().
  Syntax rejection sets failbit without invoking the handler. Other returned
  numeric outcomes are dispatched once. Stream and handler exceptions
  propagate; neither implies destination rollback. Return the same stream.

  \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000530

  \param is
  The stream from which the representation is read.
  \param x
  The checked number operand.
  \return
  The input stream, after extraction.
*/
template <typename T, typename Policy>
std::istream&
operator>>(std::istream& is, Checked_Number<T, Policy>& x);

/*! \brief
  Loads the format written by ascii_dump().

  For the hexadecimal format used by inexact types, use the same number
  type and ABI. Its bytes are authoritative; the following parenthesized
  display token is discarded. Hexadecimal letters may use either case.

  Returns false if the record cannot be read. The destination and stream
  may already have been modified on failure; rollback is not guaranteed.
  \relates Parma_Polyhedra_Library::Checked_Number
  @satisfies PPL-SPEC-000571 Reloads compatible exact scalar records.
  @satisfies PPL-SPEC-000573 Decodes finite floating byte records and framing.
  @satisfies PPL-SPEC-000574 Reports extraction failures and permits reset/retry.

  \param s
  The stream from which the representation is read.
  \param t
  The destination value populated from the input stream.
  \return
  False if the record cannot be read. The destination and stream may already
  have been modified on failure; rollback is not guaranteed.
*/
template <Native_Or_Checked_Number T>
bool
ascii_load(std::istream& s, T& t);

//@} // Input-Output Operators

/*! \brief Always throws the standard exception selected by a result code.

  Ignore V_UNREPRESENTABLE for classification. Invalid operations and an
  empty relation produce std::domain_error; infinities and signed overflow
  diagnostics produce std::overflow_error. Other relation codes and unknown
  encodings produce std::logic_error, even if they describe a successful
  arithmetic result. No computation is retried and no library initialization
  is required.

  @satisfies PPL-SPEC-000128

  \param r
  The arithmetic result or relation flags to inspect.
*/
[[noreturn]] void throw_result_exception(Result r);

/*! \brief Constructs and returns a \c T from PLUS_INFINITY.

  For Checked_Number, the selected policy's default constructor rounding
  and result handler apply, including its compile-time restrictions.
  @satisfies PPL-SPEC-000916 Constructs the returned checked special through its constructor policy.

  \return
  The selected numeric type initialized from positive infinity.
*/
template <typename T>
T
plus_infinity();

/*! \brief Constructs and returns a \c T from MINUS_INFINITY.

  The conversion and policy requirements are the same as for plus_infinity().
  @satisfies PPL-SPEC-000916 Constructs the returned checked special through its constructor policy.

  \return
  The selected numeric type initialized from negative infinity.
*/
template <typename T>
T
minus_infinity();

/*! \brief Constructs and returns a \c T from NOT_A_NUMBER.

  For Checked_Number, the selected policy's default constructor rounding
  and result handler apply. Extended_Number_Policy::handle_result() throws
  for a NaN result even though that policy provides a NaN representation.
  @satisfies PPL-SPEC-000916 Constructs the returned checked special through its constructor policy.

  \return
  The selected numeric type initialized from the NaN sentinel.
*/
template <typename T>
T
not_a_number();

//! Swaps \p x with \p y.
/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000559 Exchanges stored values without conversion.

  \param x
  The object whose value is exchanged with the other operand.
  \param y
  The object whose value is exchanged with the other operand.
*/
template <typename T, typename Policy>
void swap(Checked_Number<T, Policy>& x, Checked_Number<T, Policy>& y);

/*!
  @satisfies PPL-SPEC-000917 Forwards the underlying floating-related type constant. */
template <typename T, typename Policy>
struct FPU_Related<Checked_Number<T, Policy> > : public FPU_Related<T> {};

/*!
  @satisfies PPL-SPEC-000917 Selectively resets native inexact state by scalar type. */
template <typename T>
void maybe_reset_fpu_inexact();

/*!
  @satisfies PPL-SPEC-000917 Selectively queries native inexact state by scalar type. */
template <typename T>
int maybe_check_fpu_inexact();

} // namespace Parma_Polyhedra_Library

#include "Checked_Number_inlines.hh"
#include "Checked_Number_templates.hh"

#endif // !defined(PPL_CHECKED_NUMBER_DEFS_HH)

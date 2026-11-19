/* Checked_Number class implementation: inline functions.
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

/*! \file
    \brief Inline checked-scalar implementations and arithmetic operator generators.
*/

#ifndef PPL_CHECKED_NUMBER_INLINES_HH
#define PPL_CHECKED_NUMBER_INLINES_HH 1

#include "globals_defs.hh"
#include "Is_Native.hh"
#include <stdexcept>
#include <sstream>
#include <memory>
#include <new>
#include <cstring>
#include <type_traits>

namespace Parma_Polyhedra_Library {

#ifndef NDEBUG
#define DEBUG_ROUND_NOT_NEEDED
#endif

/*! @satisfies PPL-SPEC-000127 Translates a valid internal exactness request. */
inline Rounding_Dir
rounding_dir(const Rounding_Dir dir) {
  if (dir == ROUND_NOT_NEEDED) {
#ifdef DEBUG_ROUND_NOT_NEEDED
    return ROUND_CHECK;
#endif
  }
  return dir;
}

/*! @satisfies PPL-SPEC-000127 Preserves result codes and diagnoses
    reported relations that contradict the caller's exactness precondition.

  \param r
  The arithmetic result or relation flags to inspect.
  \param dir
  The rounding direction and associated checking flags.
  \return
  The result flags describing the numeric relation, value class and any
  exceptional arithmetic outcome.
*/
inline Result
check_result(const Result r, const Rounding_Dir dir) {
  if (dir == ROUND_NOT_NEEDED) {
#ifdef DEBUG_ROUND_NOT_NEEDED
    PPL_ASSERT((result_relation(r) & VR_EQ) != 0);
#endif
    return r;
  }
  return r;
}


template <typename T>
inline void
Checked_Number_Transparent_Policy<T>::handle_result(Result) {
}

inline void
Extended_Number_Policy::handle_result(const Result r) {
  if (result_class(r) == VC_NAN) {
    throw_result_exception(r);
  }
}

template <typename T, typename Policy>
inline
Checked_Number<T, Policy>::Checked_Number()
 : v(0) {
}

/*! @satisfies PPL-SPEC-000578 */
template <typename T, typename Policy>
inline
Checked_Number<T, Policy>
::Checked_Number(Representation_Tag, const T& source)
  requires std::is_floating_point_v<T> {
  std::memcpy(&v, &source, sizeof(T));
}

// Native scalar default-initialization does no work. Initialized GMP storage
// supports policy-aware copying (including integer special encodings) and
// conversion with ordinary cleanup if conversion or its handler throws.
// Direct GMP copying also allocates storage for zero-valued integers.
template <typename T, typename Policy>
inline
Checked_Number<T, Policy>::Checked_Number(const Checked_Number& y) {
  Checked::copy<Policy, Policy>(v, y.raw_value());
}

template <typename T, typename Policy>
template <typename From, typename From_Policy>
inline
Checked_Number<T, Policy>
::Checked_Number(const Checked_Number<From, From_Policy>& y,
                 Rounding_Dir dir) {
  Policy::handle_result(check_result(Checked::assign_ext<Policy, From_Policy>
                                     (v,
                                      y.raw_value(),
                                      rounding_dir(dir)),
                                     dir)
                        );
}

template <typename T, typename Policy>
template <typename From, typename From_Policy>
inline
Checked_Number<T, Policy>
::Checked_Number(const Checked_Number<From, From_Policy>& y) {
  Rounding_Dir dir = Policy::ROUND_DEFAULT_CONSTRUCTOR;
  Policy::handle_result(check_result(Checked::assign_ext<Policy, From_Policy>
                                     (v,
                                      y.raw_value(),
                                      rounding_dir(dir)),
                                     dir));
}

#define PPL_DEFINE_CTOR(type) \
template <typename T, typename Policy> \
inline \
Checked_Number<T, Policy>::Checked_Number(const type y, Rounding_Dir dir) { \
  Policy::handle_result(check_result(Checked::assign_ext<Policy,        \
                                     Checked_Number_Transparent_Policy<PPL_U(type)> > \
                                     (v, y, rounding_dir(dir)),         \
                                     dir));                             \
}                                                                       \
template <typename T, typename Policy>                                  \
inline                                                                  \
Checked_Number<T, Policy>::Checked_Number(const type y) {               \
  Rounding_Dir dir = Policy::ROUND_DEFAULT_CONSTRUCTOR;                 \
  Policy::handle_result(check_result(Checked::assign_ext<Policy,        \
                                     Checked_Number_Transparent_Policy<PPL_U(type)> > \
                                     (v, y, rounding_dir(dir)),         \
                                     dir));                             \
}

PPL_DEFINE_CTOR(char)
PPL_DEFINE_CTOR(signed char)
PPL_DEFINE_CTOR(signed short)
PPL_DEFINE_CTOR(signed int)
PPL_DEFINE_CTOR(signed long)
PPL_DEFINE_CTOR(signed long long)
PPL_DEFINE_CTOR(unsigned char)
PPL_DEFINE_CTOR(unsigned short)
PPL_DEFINE_CTOR(unsigned int)
PPL_DEFINE_CTOR(unsigned long)
PPL_DEFINE_CTOR(unsigned long long)
#if PPL_SUPPORTED_FLOAT
PPL_DEFINE_CTOR(float)
#endif
#if PPL_SUPPORTED_DOUBLE
PPL_DEFINE_CTOR(double)
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
PPL_DEFINE_CTOR(long double)
#endif
PPL_DEFINE_CTOR(mpq_class&)
PPL_DEFINE_CTOR(mpz_class&)

#undef PPL_DEFINE_CTOR


template <typename T, typename Policy>
inline
Checked_Number<T, Policy>::Checked_Number(const char* y, Rounding_Dir dir) {
  std::istringstream s(y);
  Policy::handle_result(check_result(Checked::input<Policy>(v,
                                                            s,
                                                            rounding_dir(dir)),
                                     dir));
}

template <typename T, typename Policy>
inline
Checked_Number<T, Policy>::Checked_Number(const char* y) {
  std::istringstream s(y);
  Rounding_Dir dir = Policy::ROUND_DEFAULT_CONSTRUCTOR;
  Policy::handle_result(check_result(Checked::input<Policy>(v,
                                                            s,
                                                            rounding_dir(dir)),
                                     dir));
}

template <typename T, typename Policy>
template <Special_Marker From>
inline Checked_Number<T, Policy>::Checked_Number(
  const From&, Rounding_Dir dir,
  bool) {
  Policy::handle_result(check_result(Checked::assign_special<Policy>(v,
                                                                     From::vclass,
                                                                     rounding_dir(dir)),
                                     dir));
}

template <typename T, typename Policy>
template <Special_Marker From>
inline Checked_Number<T, Policy>::Checked_Number(
  const From&, bool) {
  Rounding_Dir dir = Policy::ROUND_DEFAULT_CONSTRUCTOR;
  Policy::handle_result(check_result(Checked::assign_special<Policy>(v,
                                                            From::vclass,
                                                            rounding_dir(dir)),
                                     dir));
}

/*! \brief Converts into the initialized scalar member during construction.

  \param x       A live admitted source or a typed special marker.
  \param dir     An admitted rounding request with its existing prerequisites.
  \param result  Receives the checked conversion status on normal completion.

  @satisfies PPL-SPEC-001197 Uses one request translation and one result check
  without a policy handler or constructor rounding default. Scalar member
  initialization precedes conversion access; successful constructor completion
  establishes the complete-wrapper lifetime. If conversion throws, an already
  initialized class scalar is destroyed by ordinary constructor unwinding.
  An unrepresentable status promises no otherwise undefined numerical payload.
*/
template <typename T, typename Policy>
template <typename From>
inline
Checked_Number<T, Policy>::Checked_Number(Construct_Tag, const From& x,
                                         Rounding_Dir dir, Result& result) {
  if constexpr (Is_Special<From>::value) {
    result = check_result(Checked::assign_special<Policy>
                          (v, From::vclass, rounding_dir(dir)), dir);
  }
  else {
    result = check_result(Checked::assign_ext<Policy,
                           typename Native_Checked_From_Wrapper<From>::Policy>
                          (v, Native_Checked_From_Wrapper<From>::raw_value(x),
                           rounding_dir(dir)), dir);
  }
}

/*! \brief Retains the selected raw native/GMP construction backend.

  This primary adapter is used for admitted raw destinations. The checked
  specialization below performs complete-wrapper placement construction.

  @satisfies PPL-SPEC-001636
*/
template <typename To>
struct Checked_Number_Construct {
  /*! \brief Constructs a raw scalar and returns its checked result.

    \param to   Suitably aligned unconstructed raw scalar storage.
    \param x    A live admitted numerical source or a typed special marker.
    \param dir  The admitted conversion rounding request.
    \return The selected raw backend status after one public result check.

    The scalar backend's lifetime, conversion and resource prerequisites apply.
  @satisfies PPL-SPEC-001636
  */
  template <typename From>
  static Result apply(To& to, const From& x, Rounding_Dir dir) {
    if constexpr (Is_Special<From>::value) {
      return check_result(Checked::construct_special<
                            typename Native_Checked_To_Wrapper<To>::Policy>
                           (Native_Checked_To_Wrapper<To>::raw_value(to),
                            From::vclass, rounding_dir(dir)), dir);
    }
    else {
      return check_result(Checked::construct_ext<
                            typename Native_Checked_To_Wrapper<To>::Policy,
                            typename Native_Checked_From_Wrapper<From>::Policy>
                           (Native_Checked_To_Wrapper<To>::raw_value(to),
                            Native_Checked_From_Wrapper<From>::raw_value(x),
                            rounding_dir(dir)), dir);
    }
  }
};

/*! \brief Provides exact-type access to private complete-wrapper construction.
  @satisfies PPL-SPEC-000578
  @satisfies PPL-SPEC-001197
*/
template <typename T, typename Policy>
struct Checked_Number_Construct<Checked_Number<T, Policy>> {
  /*! \brief Returns a directly constructed admitted floating representation.
      @satisfies PPL-SPEC-000578

    \param source
    The source object to copy or transfer.
    \return
    A directly constructed admitted floating representation.
  */
  static Checked_Number<T, Policy>
  from_representation(const T& source)
    requires std::is_floating_point_v<T> {
    return Checked_Number<T, Policy>(
      typename Checked_Number<T, Policy>::Representation_Tag{}, source);
  }

  /*! \brief Placement-constructs the exact complete checked destination.

    \param to   Suitably aligned storage with no live destination wrapper.
    \param x    A live non-overlapping numerical source or typed marker.
    \param dir  The admitted conversion request and existing prerequisites.
    \return The result returned through the private constructor's output.

    @satisfies PPL-SPEC-001197 Obtains only the destination storage address
    before placement construction. The private constructor accesses its scalar
    only after member initialization, without a policy handler or new default.
    Successful completion establishes the complete-wrapper lifetime; constructor
    failure supplies no complete destination for the caller to destroy.
  */
  template <typename From>
  static Result apply(Checked_Number<T, Policy>& to, const From& x,
                      Rounding_Dir dir) {
    Result result;
    ::new (static_cast<void*>(std::addressof(to)))
      Checked_Number<T, Policy>
        (typename Checked_Number<T, Policy>::Construct_Tag{}, x, dir, result);
    return result;
  }
};

/*! @satisfies PPL-SPEC-000844
    @satisfies PPL-SPEC-000845
    @satisfies PPL-SPEC-000324 */
template <Native_Or_Checked_Number To, Special_Marker From>
inline Result
assign_r(To& to, const From&, const Rounding_Dir dir) {
  return check_result(Checked::assign_special<typename Native_Checked_To_Wrapper<To>
                      ::Policy>(Native_Checked_To_Wrapper<To>::raw_value(to),
                                From::vclass,
                                rounding_dir(dir)),
                      dir);
}

/*! \brief Constructs an admitted scalar destination from a typed marker.

  \param to   Suitably aligned unconstructed destination storage.
  \param x    A supported typed special marker.
  \param dir  The admitted marker-conversion request.
  \return The checked special-assignment result for a checked wrapper, or the
          existing special-construction result for a raw scalar.

  Checked destinations are placement-constructed as
  complete wrappers without a conversion handler or rounding default. Raw
  destinations retain their own construction contract and prerequisites.
  @satisfies PPL-SPEC-000849
  @satisfies PPL-SPEC-001197
*/
template <Native_Or_Checked_Number To, Special_Marker From>
inline Result
construct(To& to, const From& x, Rounding_Dir dir) {
  return Checked_Number_Construct<To>::apply(to, x, dir);
}

/*! @satisfies PPL-SPEC-000846
    @satisfies PPL-SPEC-000847
    @satisfies PPL-SPEC-000321 */
template <Native_Or_Checked_Number T>
inline bool
is_minus_infinity(const T& x) {
  return Checked::is_minf<typename Native_Checked_From_Wrapper<T>
    ::Policy>(Native_Checked_From_Wrapper<T>::raw_value(x));
}

/*! @satisfies PPL-SPEC-000846
    @satisfies PPL-SPEC-000847
    @satisfies PPL-SPEC-000321 */
template <Native_Or_Checked_Number T>
inline bool
is_plus_infinity(const T& x) {
  return Checked::is_pinf<typename Native_Checked_From_Wrapper<T>
    ::Policy>(Native_Checked_From_Wrapper<T>::raw_value(x));
}

/*! @satisfies PPL-SPEC-000846
    @satisfies PPL-SPEC-000847
    @satisfies PPL-SPEC-000321 */
template <Native_Or_Checked_Number T>
inline int
infinity_sign(const T& x) {
  return is_minus_infinity(x) ? -1 : (is_plus_infinity(x) ? 1 : 0);
}

/*! @satisfies PPL-SPEC-000846
    @satisfies PPL-SPEC-000847
    @satisfies PPL-SPEC-000321 */
template <Native_Or_Checked_Number T>
inline bool
is_not_a_number(const T& x) {
  return Checked::is_nan<typename Native_Checked_From_Wrapper<T>
    ::Policy>(Native_Checked_From_Wrapper<T>::raw_value(x));
}

/*! @satisfies PPL-SPEC-000846
    @satisfies PPL-SPEC-000847
    @satisfies PPL-SPEC-000323 */
template <Native_Or_Checked_Number T>
inline bool
is_integer(const T& x) {
  return Checked::is_int<typename Native_Checked_From_Wrapper<T>
    ::Policy>(Native_Checked_From_Wrapper<T>::raw_value(x));
}

template <typename T, typename Policy>
inline
Checked_Number<T, Policy>::operator T() const
  requires (implicit_conversion_enabled()) {
  return v;
}

template <typename T, typename Policy>
inline T&
Checked_Number<T, Policy>::raw_value() {
  return v;
}

template <typename T, typename Policy>
inline const T&
Checked_Number<T, Policy>::raw_value() const {
  return v;
}

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000558 Returns the same const owned scalar reference. */
template <typename T, typename Policy>
inline const T&
raw_value(const Checked_Number<T, Policy>& x) {
  return x.raw_value();
}

/*! \relates Parma_Polyhedra_Library::Checked_Number
    @satisfies PPL-SPEC-000558 Returns the same mutable owned scalar reference. */
template <typename T, typename Policy>
inline T&
raw_value(Checked_Number<T, Policy>& x) {
  return x.raw_value();
}

template <typename T, typename Policy>
inline bool
Checked_Number<T, Policy>::OK() const {
  return true;
}

template <typename T, typename Policy>
inline Result
Checked_Number<T, Policy>::classify(bool nan, bool inf, bool sign) const {
  return Checked::classify<Policy>(v, nan, inf, sign);
}

/*! @satisfies PPL-SPEC-000846 Queries the checked native integer source policy.
    @satisfies PPL-SPEC-000847 Queries the checked GMP source policy.
    @satisfies PPL-SPEC-000321 */
template <typename T, typename Policy>
inline bool
is_not_a_number(const Checked_Number<T, Policy>& x) {
  return Checked::is_nan<Policy>(x.raw_value());
}

/*! @satisfies PPL-SPEC-000846 Queries the checked native integer source policy.
    @satisfies PPL-SPEC-000847 Queries the checked GMP source policy.
    @satisfies PPL-SPEC-000321 */
template <typename T, typename Policy>
inline bool
is_minus_infinity(const Checked_Number<T, Policy>& x) {
  return Checked::is_minf<Policy>(x.raw_value());
}

/*! @satisfies PPL-SPEC-000846 Queries the checked native integer source policy.
    @satisfies PPL-SPEC-000847 Queries the checked GMP source policy.
    @satisfies PPL-SPEC-000321 */
template <typename T, typename Policy>
inline bool
is_plus_infinity(const Checked_Number<T, Policy>& x) {
  return Checked::is_pinf<Policy>(x.raw_value());
}

/*! @satisfies PPL-SPEC-000560 */
// Reports the owned scalar total-size metric.
template <typename T, typename Policy>
inline memory_size_type
total_memory_in_bytes(const Checked_Number<T, Policy>& x) {
  return total_memory_in_bytes(x.raw_value());
}

/*! @satisfies PPL-SPEC-000560 */
// Reports the owned scalar allocation metric.
template <typename T, typename Policy>
inline memory_size_type
external_memory_in_bytes(const Checked_Number<T, Policy>& x) {
  return external_memory_in_bytes(x.raw_value());
}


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
*/
template <Native_Or_Checked_Number To>
inline Result
assign_r(To& to, const char* x, Rounding_Dir dir) {
  std::istringstream s(x);
  return check_result(Checked::input<typename Native_Checked_To_Wrapper<To>
                      ::Policy>(Native_Checked_To_Wrapper<To>::raw_value(to),
                                s,
                                rounding_dir(dir)),
                      dir);
}

#define PPL_DEFINE_FUNC1_A(name, func)                                         \
template <Native_Or_Checked_Number To, Native_Or_Checked_Number From>          \
inline Result                                                                  \
 PPL_U(name)(To& to, const From& x, Rounding_Dir dir) {                        \
  return                                                                       \
    check_result(Checked::func<typename Native_Checked_To_Wrapper<To>          \
                 ::Policy,                                                     \
                 typename Native_Checked_From_Wrapper<From>                    \
                 ::Policy>(Native_Checked_To_Wrapper<To>::raw_value(to),       \
                           Native_Checked_From_Wrapper<From>::raw_value(x),    \
                           rounding_dir(dir)), dir);                           \
}

/*! \brief Constructs an admitted scalar destination from a numerical source.

  \param to   Suitably aligned unconstructed destination storage.
  \param x    A live initialized source not overlapping that storage.
  \param dir  The admitted checked conversion request.
  \return The selected conversion result after the existing request/result
          adaptation, without invoking a policy handler.

  @satisfies PPL-SPEC-001197 Checked destinations begin complete-wrapper
  construction through the private no-handler entry. Raw native/GMP destinations
  retain their original backend. Deduced and explicit two-template calls use the
  same dispatch; the selected scalar and policy prerequisites still apply.
*/
template <Native_Or_Checked_Number To, Native_Or_Checked_Number From>
inline Result
construct(To& to, const From& x, Rounding_Dir dir) {
  return Checked_Number_Construct<To>::apply(to, x, dir);
}

PPL_DEFINE_FUNC1_A(assign_r, assign_ext)
PPL_DEFINE_FUNC1_A(floor_assign_r, floor_ext)
PPL_DEFINE_FUNC1_A(ceil_assign_r, ceil_ext)
PPL_DEFINE_FUNC1_A(trunc_assign_r, trunc_ext)
PPL_DEFINE_FUNC1_A(neg_assign_r, neg_ext)
PPL_DEFINE_FUNC1_A(abs_assign_r, abs_ext)
PPL_DEFINE_FUNC1_A(sqrt_assign_r, sqrt_ext)

#undef PPL_DEFINE_FUNC1_A

#define PPL_DEFINE_FUNC1_B(name, func)                                         \
template <Native_Or_Checked_Number To, Native_Or_Checked_Number From>          \
inline Result                                                                  \
 PPL_U(name)(To& to, const From& x, unsigned int exp, Rounding_Dir dir) {      \
  return                                                                       \
    check_result(Checked::func<typename Native_Checked_To_Wrapper<To>          \
                 ::Policy,                                                     \
                 typename Native_Checked_From_Wrapper<From>                    \
                 ::Policy>(Native_Checked_To_Wrapper<To>::raw_value(to),       \
                           Native_Checked_From_Wrapper<From>::raw_value(x),    \
                           exp,                                                \
                           rounding_dir(dir)),                                 \
                 dir);                                                         \
}

PPL_DEFINE_FUNC1_B(add_2exp_assign_r, add_2exp_ext)
PPL_DEFINE_FUNC1_B(sub_2exp_assign_r, sub_2exp_ext)
PPL_DEFINE_FUNC1_B(mul_2exp_assign_r, mul_2exp_ext)
PPL_DEFINE_FUNC1_B(div_2exp_assign_r, div_2exp_ext)
PPL_DEFINE_FUNC1_B(smod_2exp_assign_r, smod_2exp_ext)
PPL_DEFINE_FUNC1_B(umod_2exp_assign_r, umod_2exp_ext)

#undef PPL_DEFINE_FUNC1_B

#define PPL_DEFINE_FUNC2(name, func)                                           \
template <Native_Or_Checked_Number To,                                         \
          Native_Or_Checked_Number From1,                                      \
          Native_Or_Checked_Number From2>                                      \
inline Result                                                                  \
 PPL_U(name)(To& to, const From1& x, const From2& y, Rounding_Dir dir) {       \
  return                                                                       \
    check_result(Checked::func<typename Native_Checked_To_Wrapper<To>          \
                 ::Policy,                                                     \
                 typename Native_Checked_From_Wrapper<From1>                   \
                 ::Policy,                                                     \
                 typename Native_Checked_From_Wrapper<From2>                   \
                 ::Policy>(Native_Checked_To_Wrapper<To>::raw_value(to),       \
                           Native_Checked_From_Wrapper<From1>::raw_value(x),   \
                           Native_Checked_From_Wrapper<From2>::raw_value(y),   \
                           rounding_dir(dir)),                                 \
                 dir);                                                         \
}

PPL_DEFINE_FUNC2(add_assign_r, add_ext)
PPL_DEFINE_FUNC2(sub_assign_r, sub_ext)
PPL_DEFINE_FUNC2(mul_assign_r, mul_ext)
PPL_DEFINE_FUNC2(div_assign_r, div_ext)
PPL_DEFINE_FUNC2(idiv_assign_r, idiv_ext)
/*
  @satisfies PPL-SPEC-000053 Implements coefficient remainder assignment.
  @satisfies PPL-SPEC-000507 Dispatches exact native floating-point remainder.
  @satisfies PPL-SPEC-000514 Dispatches exact unbounded integer remainder.
  @satisfies PPL-SPEC-000833 Dispatches exact native integer remainder.
  @satisfies PPL-SPEC-001654 Handles a policy-admitted infinite divisor.
*/
PPL_DEFINE_FUNC2(rem_assign_r, rem_ext)
PPL_DEFINE_FUNC2(gcd_assign_r, gcd_ext)
PPL_DEFINE_FUNC2(lcm_assign_r, lcm_ext)
PPL_DEFINE_FUNC2(add_mul_assign_r, add_mul_ext)
PPL_DEFINE_FUNC2(sub_mul_assign_r, sub_mul_ext)

#undef PPL_DEFINE_FUNC2

#define PPL_DEFINE_FUNC4(name, func)                                           \
template <Native_Or_Checked_Number To1,                                        \
          Native_Or_Checked_Number To2,                                        \
          Native_Or_Checked_Number To3,                                        \
          Native_Or_Checked_Number From1,                                      \
          Native_Or_Checked_Number From2>                                      \
inline Result                                                                  \
 PPL_U(name)(To1& to, To2& s, To3& t, const From1& x, const From2& y,          \
     Rounding_Dir dir) {                                                       \
  return                                                                       \
    check_result(Checked::func<typename Native_Checked_To_Wrapper<To1>::Policy, \
                 typename Native_Checked_To_Wrapper<To2>::Policy,              \
                 typename Native_Checked_To_Wrapper<To3>::Policy,              \
                 typename Native_Checked_From_Wrapper<From1>::Policy,          \
                 typename Native_Checked_From_Wrapper<From2>::Policy>          \
                 (Native_Checked_To_Wrapper<To1>::raw_value(to),               \
                  Native_Checked_To_Wrapper<To2>::raw_value(s),                \
                  Native_Checked_To_Wrapper<To3>::raw_value(t),                \
                  Native_Checked_From_Wrapper<From1>::raw_value(x),            \
                  Native_Checked_From_Wrapper<From2>::raw_value(y),            \
                  rounding_dir(dir)),                                          \
                 dir);                                                         \
}

PPL_DEFINE_FUNC4(gcdext_assign_r, gcdext_ext)

#undef PPL_DEFINE_FUNC4

/*! \brief Defines prefix updates and postfix updates with an owned entry snapshot.

  \param f   The increment or decrement member-operator name.
  \param fun The checked add/subtract assignment used for the update.

  Each form dispatches one arithmetic update and one result-policy decision.
  The postfix form copies the entry value without a constructor rounding
  default or conversion handler.

  @satisfies PPL-SPEC-001195
*/
#define PPL_DEFINE_INCREMENT(f, fun) \
template <typename T, typename Policy> \
inline Checked_Number<T, Policy>& \
Checked_Number<T, Policy>::f() { \
  Policy::handle_result((fun)(*this, *this, T(1),             \
                            Policy::ROUND_DEFAULT_OPERATOR)); \
  return *this; \
} \
template <typename T, typename Policy> \
inline Checked_Number<T, Policy> \
Checked_Number<T, Policy>::f(int) {\
  Checked_Number r(*this);\
  Policy::handle_result((fun)(*this, *this, T(1),             \
                            Policy::ROUND_DEFAULT_OPERATOR)); \
  return r;\
}

PPL_DEFINE_INCREMENT(operator ++, add_assign_r)
PPL_DEFINE_INCREMENT(operator --, sub_assign_r)

#undef PPL_DEFINE_INCREMENT

template <typename T, typename Policy>
inline Checked_Number<T, Policy>&
Checked_Number<T, Policy>::operator=(const Checked_Number<T, Policy>& y) {
  Checked::copy<Policy, Policy>(v, y.raw_value());
  return *this;
}
/*! @satisfies PPL-SPEC-000557
    @satisfies PPL-SPEC-000848 */
template <typename T, typename Policy>
template <typename From>
inline Checked_Number<T, Policy>&
Checked_Number<T, Policy>::operator=(const From& y) {
  Policy::handle_result(assign_r(*this, y, Policy::ROUND_DEFAULT_OPERATOR));
  return *this;
}

/*! \brief Defines checked compound assignment for the admitted source forms.

  \param f   The compound-assignment member-operator name.
  \param fun The checked arithmetic assignment used for the update.

  Same-storage operands use their existing representations. Other scalar
  sources are converted to the destination wrapper before the update.
  The selected operation applies the operator rounding policy and handles
  its result once.

  @satisfies PPL-SPEC-000903
*/
#define PPL_DEFINE_BINARY_OP_ASSIGN(f, fun)                                    \
template <typename T, typename Policy> \
template <typename From_Policy>                                                \
inline Checked_Number<T, Policy>&                                              \
Checked_Number<T, Policy>::f(const Checked_Number<T, From_Policy>& y) {        \
  Policy::handle_result((fun)(*this, *this, y,                                 \
                            Policy::ROUND_DEFAULT_OPERATOR));                  \
  return *this;                                                                \
}                                                                              \
template <typename T, typename Policy>                                         \
inline Checked_Number<T, Policy>&                                              \
Checked_Number<T, Policy>::f(const T& y) {                                     \
  Policy::handle_result((fun)(*this, *this, y,                                 \
                            Policy::ROUND_DEFAULT_OPERATOR));                  \
  return *this;                                                                \
}                                                                              \
template <typename T, typename Policy>                                         \
template <Native_Or_Checked_Number From>                                       \
inline Checked_Number<T, Policy>&                                              \
Checked_Number<T, Policy>::f(const From& y) {                                  \
  Checked_Number<T, Policy> cy(y);                                             \
  Policy::handle_result((fun)(*this, *this, cy,                                \
                            Policy::ROUND_DEFAULT_OPERATOR));                  \
  return *this;                                                                \
}

/*! @satisfies PPL-SPEC-000903 */
PPL_DEFINE_BINARY_OP_ASSIGN(operator +=, add_assign_r)
/*! @satisfies PPL-SPEC-000903 */
PPL_DEFINE_BINARY_OP_ASSIGN(operator -=, sub_assign_r)
/*! @satisfies PPL-SPEC-000903 */
PPL_DEFINE_BINARY_OP_ASSIGN(operator *=, mul_assign_r)
/*! @satisfies PPL-SPEC-000903 */
PPL_DEFINE_BINARY_OP_ASSIGN(operator /=, div_assign_r)
/*! @satisfies PPL-SPEC-001654 */
PPL_DEFINE_BINARY_OP_ASSIGN(operator %=, rem_assign_r)

#undef PPL_DEFINE_BINARY_OP_ASSIGN

#define PPL_DEFINE_BINARY_OP(f, fun)                                           \
template <typename T, typename Policy>                                         \
inline Checked_Number<T, Policy>                                               \
 PPL_U(f)(const Checked_Number<T, Policy>& x,                                  \
         const Checked_Number<T, Policy>& y) {                                 \
  Checked_Number<T, Policy> r;                                                 \
  Policy::handle_result((fun)(r, x, y, Policy::ROUND_DEFAULT_OPERATOR));       \
  return r;                                                                    \
}                                                                              \
template <Native_Number Type, typename T, typename Policy>                     \
inline                                                                         \
Checked_Number<T, Policy>                                                      \
 PPL_U(f)(const Type& x, const Checked_Number<T, Policy>& y) {                 \
  Checked_Number<T, Policy> r(x);                                              \
  Policy::handle_result((fun)(r, r, y, Policy::ROUND_DEFAULT_OPERATOR));       \
  return r;                                                                    \
}                                                                              \
template <typename T, typename Policy, Native_Number Type>                     \
inline                                                                         \
Checked_Number<T, Policy>                                                      \
 PPL_U(f)(const Checked_Number<T, Policy>& x, const Type& y) {                 \
  Checked_Number<T, Policy> r(y);                                              \
  Policy::handle_result((fun)(r, x, r, Policy::ROUND_DEFAULT_OPERATOR));       \
  return r;                                                                    \
}

PPL_DEFINE_BINARY_OP(operator +, add_assign_r)
PPL_DEFINE_BINARY_OP(operator -, sub_assign_r)
PPL_DEFINE_BINARY_OP(operator *, mul_assign_r)
PPL_DEFINE_BINARY_OP(operator /, div_assign_r)
PPL_DEFINE_BINARY_OP(operator %, rem_assign_r)

#undef PPL_DEFINE_BINARY_OP

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator+(const Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y)
    @brief Checked arithmetic operator.

    Returns a same-policy checked arithmetic value.
    @satisfies PPL-SPEC-000904

  \param x
  The first input value.
  \param y
  The checked number operand.
  \return
  A same-policy checked arithmetic value.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator+(const Type& x, const Checked_Number<T, Policy>& y)
    @brief Checked arithmetic operator.

    Converts the native left operand before checked arithmetic.
    @satisfies PPL-SPEC-000905

  \param x
  The checked number operand.
  \param y
  The other input value.
  \return
  The sum.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator+(const Checked_Number<T, Policy>& x, const Type& y)
    @brief Checked arithmetic operator.

    Converts the native right operand before checked arithmetic.
    @satisfies PPL-SPEC-000905

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \return
  The sum.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator-(const Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y)
    @brief Checked arithmetic operator.

    Returns a same-policy checked arithmetic value.
    @satisfies PPL-SPEC-000904

  \param x
  The first input value.
  \param y
  The checked number operand.
  \return
  A same-policy checked arithmetic value.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator-(const Type& x, const Checked_Number<T, Policy>& y)
    @brief Checked arithmetic operator.

    Converts the native left operand before checked arithmetic.
    @satisfies PPL-SPEC-000905

  \param x
  The checked number operand.
  \param y
  The other input value.
  \return
  The difference.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator-(const Checked_Number<T, Policy>& x, const Type& y)
    @brief Checked arithmetic operator.

    Converts the native right operand before checked arithmetic.
    @satisfies PPL-SPEC-000905

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \return
  The difference.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator*(const Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y)
    @brief Checked arithmetic operator.

    Returns a same-policy checked arithmetic value.
    @satisfies PPL-SPEC-000904

  \param x
  The first input value.
  \param y
  The checked number operand.
  \return
  A same-policy checked arithmetic value.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator*(const Type& x, const Checked_Number<T, Policy>& y)
    @brief Checked arithmetic operator.

    Converts the native left operand before checked arithmetic.
    @satisfies PPL-SPEC-000905

  \param x
  The checked number operand.
  \param y
  The other input value.
  \return
  The product of the operands.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator*(const Checked_Number<T, Policy>& x, const Type& y)
    @brief Checked arithmetic operator.

    Converts the native right operand before checked arithmetic.
    @satisfies PPL-SPEC-000905

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \return
  The product of the operands.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator/(const Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y)
    @brief Checked arithmetic operator.

    Returns a same-policy checked arithmetic value.
    @satisfies PPL-SPEC-000904

  \param x
  The first input value.
  \param y
  The checked number operand.
  \return
  A same-policy checked arithmetic value.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator/(const Type& x, const Checked_Number<T, Policy>& y)
    @brief Checked arithmetic operator.

    Converts the native left operand before checked arithmetic.
    @satisfies PPL-SPEC-000905

  \param x
  The checked number operand.
  \param y
  The other input value.
  \return
  The quotient.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator/(const Checked_Number<T, Policy>& x, const Type& y)
    @brief Checked arithmetic operator.

    Converts the native right operand before checked arithmetic.
    @satisfies PPL-SPEC-000905

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \return
  The quotient.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator%(const Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y)
    @brief Checked arithmetic operator.

    Returns a same-policy checked arithmetic value.
    @satisfies PPL-SPEC-000904

  \param x
  The first input value.
  \param y
  The checked number operand.
  \return
  A same-policy checked arithmetic value.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator%(const Type& x, const Checked_Number<T, Policy>& y)
    @brief Checked arithmetic operator.

    Converts the native left operand before checked arithmetic.
    @satisfies PPL-SPEC-000905

  \param x
  The checked number operand.
  \param y
  The other input value.
  \return
  The remainder.
*/

/*! @fn Checked_Number<T, Policy> Parma_Polyhedra_Library::operator%(const Checked_Number<T, Policy>& x, const Type& y)
    @brief Checked arithmetic operator.

    Converts the native right operand before checked arithmetic.
    @satisfies PPL-SPEC-000905

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \return
  The remainder.
*/

#define PPL_DEFINE_COMPARE_OP(f, fun)                                          \
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>            \
  requires ((Is_Checked<T1>::value || Is_Checked<T2>::value))                  \
inline                                                                         \
bool                                                                           \
 PPL_U(f)(const T1& x, const T2& y) {                                          \
  return Checked::fun<typename Native_Checked_From_Wrapper<T1>::Policy,        \
                      typename Native_Checked_From_Wrapper<T2>::Policy>        \
    (Native_Checked_From_Wrapper<T1>::raw_value(x),                            \
     Native_Checked_From_Wrapper<T2>::raw_value(y));                           \
}

/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_DEFINE_COMPARE_OP(operator ==, eq_ext)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_DEFINE_COMPARE_OP(operator !=, ne_ext)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_DEFINE_COMPARE_OP(operator >=, ge_ext)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_DEFINE_COMPARE_OP(operator >, gt_ext)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_DEFINE_COMPARE_OP(operator <=, le_ext)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_DEFINE_COMPARE_OP(operator <, lt_ext)

#undef PPL_DEFINE_COMPARE_OP

#define PPL_DEFINE_COMPARE(f, fun)                                             \
template <Native_Or_Checked_Number T1, Native_Or_Checked_Number T2>            \
inline bool                                                                    \
 PPL_U(f)(const T1& x, const T2& y) {                                          \
  return Checked::fun<typename Native_Checked_From_Wrapper<T1>::Policy,        \
                      typename Native_Checked_From_Wrapper<T2>::Policy>        \
    (Native_Checked_From_Wrapper<T1>::raw_value(x),                            \
     Native_Checked_From_Wrapper<T2>::raw_value(y));                           \
}

/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_DEFINE_COMPARE(equal, eq_ext)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_DEFINE_COMPARE(not_equal, ne_ext)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_DEFINE_COMPARE(greater_or_equal, ge_ext)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_DEFINE_COMPARE(greater_than, gt_ext)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_DEFINE_COMPARE(less_or_equal, le_ext)
/*!
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
PPL_DEFINE_COMPARE(less_than, lt_ext)

#undef PPL_DEFINE_COMPARE

/*! @satisfies PPL-SPEC-000906 */
template <typename T, typename Policy>
inline Checked_Number<T, Policy>
operator+(const Checked_Number<T, Policy>& x) {
  return x;
}

/*! @satisfies PPL-SPEC-000906 */
template <typename T, typename Policy>
inline Checked_Number<T, Policy>
operator-(const Checked_Number<T, Policy>& x) {
  Checked_Number<T, Policy> r;
  Policy::handle_result(neg_assign_r(r, x, Policy::ROUND_DEFAULT_OPERATOR));
  return r;
}

#define PPL_DEFINE_ASSIGN_FUN2_1(f, fun) \
template <typename T, typename Policy> \
inline void \
 PPL_U(f)(Checked_Number<T, Policy>& x) {                               \
  Policy::handle_result((fun)(x, x, Policy::ROUND_DEFAULT_FUNCTION));   \
}

#define PPL_DEFINE_ASSIGN_FUN2_2(f, fun) \
template <typename T, typename Policy> \
inline void \
 PPL_U(f)(Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y) { \
  Policy::handle_result((fun)(x, y, Policy::ROUND_DEFAULT_FUNCTION)); \
}

#define PPL_DEFINE_ASSIGN_FUN3_3(f, fun) \
template <typename T, typename Policy> \
inline void \
 PPL_U(f)(Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y, \
  const Checked_Number<T, Policy>& z) { \
  Policy::handle_result((fun)(x, y, z, Policy::ROUND_DEFAULT_FUNCTION)); \
}

#define PPL_DEFINE_ASSIGN_FUN5_5(f, fun)                                        \
template <typename T, typename Policy>                                  \
inline void                                                             \
 PPL_U(f)(Checked_Number<T, Policy>& x,                                 \
  Checked_Number<T, Policy>& s, Checked_Number<T, Policy>& t,           \
  const Checked_Number<T, Policy>& y,                                   \
  const Checked_Number<T, Policy>& z) {                                 \
  Policy::handle_result((fun)(x, s, t, y, z, Policy::ROUND_DEFAULT_FUNCTION)); \
}

/*!
  @satisfies PPL-SPEC-000057
  @satisfies PPL-SPEC-000912
*/
PPL_DEFINE_ASSIGN_FUN2_2(sqrt_assign, sqrt_assign_r)

/*! @satisfies PPL-SPEC-000907 */
PPL_DEFINE_ASSIGN_FUN2_1(floor_assign, floor_assign_r)
/*! @satisfies PPL-SPEC-000907 */
PPL_DEFINE_ASSIGN_FUN2_2(floor_assign, floor_assign_r)

/*! @satisfies PPL-SPEC-000907 */
PPL_DEFINE_ASSIGN_FUN2_1(ceil_assign, ceil_assign_r)
/*! @satisfies PPL-SPEC-000907 */
PPL_DEFINE_ASSIGN_FUN2_2(ceil_assign, ceil_assign_r)

/*! @satisfies PPL-SPEC-000907 */
PPL_DEFINE_ASSIGN_FUN2_1(trunc_assign, trunc_assign_r)
/*! @satisfies PPL-SPEC-000907 */
PPL_DEFINE_ASSIGN_FUN2_2(trunc_assign, trunc_assign_r)

/*!
  @satisfies PPL-SPEC-000052
  @satisfies PPL-SPEC-000907
*/
PPL_DEFINE_ASSIGN_FUN2_1(neg_assign, neg_assign_r)
/*!
  @satisfies PPL-SPEC-000052
  @satisfies PPL-SPEC-000907
*/
PPL_DEFINE_ASSIGN_FUN2_2(neg_assign, neg_assign_r)

/*!
  @satisfies PPL-SPEC-000052
  @satisfies PPL-SPEC-000907
*/
PPL_DEFINE_ASSIGN_FUN2_1(abs_assign, abs_assign_r)
/*!
  @satisfies PPL-SPEC-000052
  @satisfies PPL-SPEC-000907
*/
PPL_DEFINE_ASSIGN_FUN2_2(abs_assign, abs_assign_r)

/*!
  @satisfies PPL-SPEC-000056
  @satisfies PPL-SPEC-000910
*/
PPL_DEFINE_ASSIGN_FUN3_3(add_mul_assign, add_mul_assign_r)

/*!
  @satisfies PPL-SPEC-000056
  @satisfies PPL-SPEC-000910
*/
PPL_DEFINE_ASSIGN_FUN3_3(sub_mul_assign, sub_mul_assign_r)

/*! @fn void Parma_Polyhedra_Library::rem_assign(Checked_Number<T, Policy>& x, const Checked_Number<T, Policy>& y, const Checked_Number<T, Policy>& z)
    @satisfies PPL-SPEC-000908 Reports the finite remainder through the function result policy. */
PPL_DEFINE_ASSIGN_FUN3_3(rem_assign, rem_assign_r)

/*!
  @satisfies PPL-SPEC-000054
  @satisfies PPL-SPEC-000909
*/
PPL_DEFINE_ASSIGN_FUN3_3(gcd_assign, gcd_assign_r)

/*!
  @satisfies PPL-SPEC-000055
  @satisfies PPL-SPEC-000909
*/
PPL_DEFINE_ASSIGN_FUN5_5(gcdext_assign, gcdext_assign_r)

/*!
  @satisfies PPL-SPEC-000054
  @satisfies PPL-SPEC-000909
*/
PPL_DEFINE_ASSIGN_FUN3_3(lcm_assign, lcm_assign_r)

#undef PPL_DEFINE_ASSIGN_FUN2_1
#undef PPL_DEFINE_ASSIGN_FUN2_2
#undef PPL_DEFINE_ASSIGN_FUN3_3
#undef PPL_DEFINE_ASSIGN_FUN5_5

#define PPL_DEFINE_ASSIGN_2EXP(f, fun)                                  \
template <typename T, typename Policy>                                  \
inline void                                                             \
 PPL_U(f)(Checked_Number<T, Policy>& x,                                 \
          const Checked_Number<T, Policy>& y, unsigned int exp) {       \
  Policy::handle_result((fun)(x, y, exp, Policy::ROUND_DEFAULT_FUNCTION)); \
}

/*! @satisfies PPL-SPEC-000911 */
PPL_DEFINE_ASSIGN_2EXP(mul_2exp_assign, mul_2exp_assign_r)
/*! @satisfies PPL-SPEC-000911 */
PPL_DEFINE_ASSIGN_2EXP(div_2exp_assign, div_2exp_assign_r)

/*! Delivers an exact quotient or range report to the policy handler. */
/*!
  @satisfies PPL-SPEC-000053
  @satisfies PPL-SPEC-000908

  \param x
  The checked number operand.
  \param y
  The checked number operand.
  \param z
  The checked number operand.
*/
template <typename T, typename Policy>
inline void
exact_div_assign(Checked_Number<T, Policy>& x,
                 const Checked_Number<T, Policy>& y,
                 const Checked_Number<T, Policy>& z) {
  const Result result = Checked::div_ext<Policy, Policy, Policy>
    (x.raw_value(), y.raw_value(), z.raw_value(),
     rounding_dir(ROUND_NOT_NEEDED));
  PPL_ASSERT(result_overflow(result) != 0 || result_relation(result) == VR_EQ);
  Policy::handle_result(result);
}

/*!
  @satisfies PPL-SPEC-000051
  @satisfies PPL-SPEC-000099
  @satisfies PPL-SPEC-000327
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000920
*/
// Returns the scalar sign without policy-handler dispatch.
template <Native_Or_Checked_Number From>
inline int
sgn(const From& x) {
  // Map a definite checked relation to the conventional integer sign.
  // An unordered result has no sign and follows the exceptional path.
  Result_Relation r
    = Checked::sgn_ext<typename Native_Checked_From_Wrapper<From>::Policy>
        (Native_Checked_From_Wrapper<From>::raw_value(x));
  switch (r) {
  case VR_LT:
    return -1;
  case VR_EQ:
    return 0;
  case VR_GT:
    return 1;
  default:
    throw(0);
  }
}

/*!
  @satisfies PPL-SPEC-000051
  @satisfies PPL-SPEC-000099
  @satisfies PPL-SPEC-000328
  @satisfies PPL-SPEC-000575
  @satisfies PPL-SPEC-000576
  @satisfies PPL-SPEC-000920
*/
// Returns mathematical scalar ordering without policy-handler dispatch.
template <Native_Or_Checked_Number From1, Native_Or_Checked_Number From2>
inline int
cmp(const From1& x, const From2& y) {
  // Map a definite checked comparison to negative, zero or positive.
  // An unordered result cannot be represented by that three-way interface.
  Result_Relation r
    = Checked::cmp_ext<typename Native_Checked_From_Wrapper<From1>::Policy,
                       typename Native_Checked_From_Wrapper<From2>::Policy>
                 (Native_Checked_From_Wrapper<From1>::raw_value(x),
                  Native_Checked_From_Wrapper<From2>::raw_value(y));
  switch (r) {
  case VR_LT:
    return -1;
  case VR_EQ:
    return 0;
  case VR_GT:
    return 1;
  default:
    throw(0);
  }
}

/*! @satisfies PPL-SPEC-000529 */
// Returns numeric output status separately from stream delivery.
template <Native_Or_Checked_Number T>
Result
output(std::ostream& os, const T& x, const Numeric_Format& format,
       Rounding_Dir dir) {
  return check_result(Checked::output_ext<typename Native_Checked_From_Wrapper<T>::Policy>
                      (os,
                       Native_Checked_From_Wrapper<T>::raw_value(x),
                       format,
                       rounding_dir(dir)),
                      dir);
}

/*! @satisfies PPL-SPEC-000530 */
// Dispatches a returned output result to the policy.
template <typename T, typename Policy>
inline std::ostream&
operator<<(std::ostream& os, const Checked_Number<T, Policy>& x) {
  Policy::handle_result(output(os, x, Numeric_Format(), ROUND_IGNORE));
  return os;
}

/*! @satisfies PPL-SPEC-000525
    @satisfies PPL-SPEC-000526
    @satisfies PPL-SPEC-000527
    @satisfies PPL-SPEC-000528 */
// Returns token, conversion, and stream outcomes.
template <Native_Or_Checked_Number T>
Result
input(T& x, std::istream& is, Rounding_Dir dir) {
  return check_result(Checked::input_ext<typename Native_Checked_To_Wrapper<T>::Policy>
                      (Native_Checked_To_Wrapper<T>::raw_value(x),
                       is,
                       rounding_dir(dir)),
                      dir);
}

/*! @satisfies PPL-SPEC-000530 */
// Separates syntax failure from policy result dispatch.
template <typename T, typename Policy>
inline std::istream& operator>>(std::istream& is,
                                Checked_Number<T, Policy>& x) {
  // Translate an unrecognized numeric token to stream failure; other
  // conversion outcomes are handled by the destination's numeric policy.
  Result r = input(x, is, Policy::ROUND_DEFAULT_INPUT);
  if (r == V_CVT_STR_UNK) {
    is.setstate(std::ios::failbit);
  }
  else {
    Policy::handle_result(r);
  }
  return is;
}

template <typename T>
inline T
plus_infinity() {
  return PLUS_INFINITY;
}

template <typename T>
inline T
minus_infinity() {
  return MINUS_INFINITY;
}

template <typename T>
inline T
not_a_number() {
  return NOT_A_NUMBER;
}

/*! @satisfies PPL-SPEC-000559 */
// Exchanges owned scalar values without numerical conversion.
template <typename T, typename Policy>
inline void
swap(Checked_Number<T, Policy>& x, Checked_Number<T, Policy>& y) {
  using std::swap;
  swap(x.raw_value(), y.raw_value());
}

template <typename T>
inline void
maybe_reset_fpu_inexact() {
  if constexpr (FPU_Related<T>::value) {
    return fpu_reset_inexact();
  }
}

template <typename T>
inline int
maybe_check_fpu_inexact() {
  if constexpr (FPU_Related<T>::value) {
    return fpu_check_inexact();
  }
  else {
    return 0;
  }
}

} // namespace Parma_Polyhedra_Library

#endif // !defined(PPL_CHECKED_NUMBER_INLINES_HH)

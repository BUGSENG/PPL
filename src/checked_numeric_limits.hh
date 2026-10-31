/* Specializations of std::numeric_limits for "checked" types.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
site: http://bugseng.com/products/ppl/ . */

#ifndef PPL_checked_numeric_limits_hh
#define PPL_checked_numeric_limits_hh 1

#include "Checked_Number_defs.hh"
#include "checked_int_inlines.hh"
#include <limits>

namespace std {

using namespace Parma_Polyhedra_Library;

/*! \brief Defines a checked native-format factory without policy conversion.

    \param name
    Name of the numeric_limits factory being defined.
    \param value
    The corresponding underlying native factory value, admitted by the
    checked policy. In particular, requested special values must be enabled.

    The checked object is default constructed, then receives the native
    representation directly. This consults no rounding default, invokes no
    result handler and preserves the native finite/special representation,
    including signaling NaN where supported. The returned object owns its
    value; copying/returning it has the existing checked-copy prerequisites.
    This helper performs no arithmetic and requires no library initialization
    or FPU direction setup. The macro is local to this header. */
#define PPL_CHECKED_LIMITS_FACTORY(name, value) \
    /*! @satisfies PPL-SPEC-000578 Returns an admitted native factory value as a checked object. */ \
    static Type name() {                       \
      Type result;                             \
      result.raw_value() = (value);             \
      return result;                           \
    }

#define PPL_SPECIALIZE_LIMITS_INT(T)                                    \
  /*! \brief Partial specialization of std::numeric_limits.             \
      @satisfies PPL-SPEC-000577 Exposes checked integer finite limits and typed factories. */ \
  template <typename Policy>                                            \
  class numeric_limits<Checked_Number<PPL_U(T), Policy> >              \
    : public numeric_limits<PPL_U(T)> {                                 \
  private:                                                              \
    typedef Checked_Number<PPL_U(T), Policy> Type;                      \
                                                                        \
  public:                                                               \
    static const bool has_infinity = Policy::has_infinity;              \
    static const bool has_quiet_NaN =  Policy::has_nan;                 \
                                                                        \
    static Type min() {                                                 \
      Type v;                                                           \
      v.raw_value() = Checked::Extended_Int<Policy, PPL_U(T)>::min;     \
      return v;                                                         \
    }                                                                   \
                                                                        \
    static Type max() {                                                 \
      Type v;                                                           \
      v.raw_value() = Checked::Extended_Int<Policy, PPL_U(T)>::max;     \
      return v;                                                         \
    }                                                                   \
                                                                        \
    /*! @satisfies PPL-SPEC-000577 Returns a checked finite factory value. */ \
    static Type lowest() { return min(); }                              \
    /*! @satisfies PPL-SPEC-000577 Returns a checked finite factory value. */ \
    static Type epsilon() { return Type(); }                            \
    /*! @satisfies PPL-SPEC-000577 Returns a checked finite factory value. */ \
    static Type round_error() { return Type(); }                        \
    /*! @satisfies PPL-SPEC-000577 Returns a checked finite factory value. */ \
    static Type denorm_min() { return Type(); }                         \
                                                                        \
    static Type infinity() {                                            \
      Type v;                                                           \
      Checked::assign_special<Policy>(v.raw_value(), VC_PLUS_INFINITY,  \
                                      ROUND_IGNORE);                    \
      return v;                                                         \
    }                                                                   \
                                                                        \
    static Type quiet_NaN() {                                           \
      Type v;                                                           \
      Checked::assign_special<Policy>(v.raw_value(), VC_NAN,            \
                                      ROUND_IGNORE);                    \
      return v;                                                         \
    }                                                                   \
  };

PPL_SPECIALIZE_LIMITS_INT(char)

PPL_SPECIALIZE_LIMITS_INT(signed char)
PPL_SPECIALIZE_LIMITS_INT(signed short)
PPL_SPECIALIZE_LIMITS_INT(signed int)
PPL_SPECIALIZE_LIMITS_INT(signed long)
PPL_SPECIALIZE_LIMITS_INT(signed long long)

PPL_SPECIALIZE_LIMITS_INT(unsigned char)
PPL_SPECIALIZE_LIMITS_INT(unsigned short)
PPL_SPECIALIZE_LIMITS_INT(unsigned int)
PPL_SPECIALIZE_LIMITS_INT(unsigned long)
PPL_SPECIALIZE_LIMITS_INT(unsigned long long)

#undef PPL_SPECIALIZE_LIMITS_INT

#define PPL_SPECIALIZE_LIMITS_FLOAT(T)                                  \
  /*! \brief Partial specialization of std::numeric_limits.             \
      @satisfies PPL-SPEC-000578 Exposes checked floating format limits and typed factories. */ \
  template <typename Policy>                                            \
  struct numeric_limits<Checked_Number<PPL_U(T), Policy> >              \
    : public numeric_limits<PPL_U(T)> {                                 \
    typedef Checked_Number<PPL_U(T), Policy> Type;                       \
    PPL_CHECKED_LIMITS_FACTORY(min, numeric_limits<PPL_U(T)>::min())      \
    PPL_CHECKED_LIMITS_FACTORY(max, numeric_limits<PPL_U(T)>::max())      \
    PPL_CHECKED_LIMITS_FACTORY(lowest, numeric_limits<PPL_U(T)>::lowest()) \
    PPL_CHECKED_LIMITS_FACTORY(epsilon, numeric_limits<PPL_U(T)>::epsilon()) \
    PPL_CHECKED_LIMITS_FACTORY(round_error, numeric_limits<PPL_U(T)>::round_error()) \
    PPL_CHECKED_LIMITS_FACTORY(denorm_min, numeric_limits<PPL_U(T)>::denorm_min()) \
    PPL_CHECKED_LIMITS_FACTORY(infinity, numeric_limits<PPL_U(T)>::infinity()) \
    PPL_CHECKED_LIMITS_FACTORY(quiet_NaN, numeric_limits<PPL_U(T)>::quiet_NaN()) \
    /*! @satisfies PPL-SPEC-000578 Preserves the native signaling payload. */ \
    static Type                                                        \
    signaling_NaN() {                                                   \
      static constexpr PPL_U(T) native                                  \
        = numeric_limits<PPL_U(T)>::signaling_NaN();                     \
      return Checked_Number_Construct<Type>::from_representation(native); \
    }                                                                  \
};

#if PPL_SUPPORTED_FLOAT
PPL_SPECIALIZE_LIMITS_FLOAT(float)
#endif
#if PPL_SUPPORTED_DOUBLE
PPL_SPECIALIZE_LIMITS_FLOAT(double)
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
PPL_SPECIALIZE_LIMITS_FLOAT(long double)
#endif

#undef PPL_SPECIALIZE_LIMITS_FLOAT

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Partial specialization of std::numeric_limits.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000579 Exposes checked unbounded scalar metadata
    typed zero placeholders and enabled extended-value factories. */
template <typename Policy>
class
numeric_limits<Checked_Number<mpz_class, Policy> >
  : public numeric_limits<mpz_class> {
private:
  typedef Checked_Number<mpz_class, Policy> Type;

public:
  static const bool has_infinity = Policy::has_infinity;
  static const bool has_quiet_NaN =  Policy::has_nan;

  /*! @satisfies PPL-SPEC-000579 Returns an owned checked zero placeholder. */
  static Type min() { return Type(); }
  /*! @satisfies PPL-SPEC-000579 Returns an owned checked zero placeholder. */
  static Type max() { return Type(); }
  /*! @satisfies PPL-SPEC-000579 Returns an owned checked zero placeholder. */
  static Type lowest() { return Type(); }
  /*! @satisfies PPL-SPEC-000579 Returns an owned checked zero placeholder. */
  static Type epsilon() { return Type(); }
  /*! @satisfies PPL-SPEC-000579 Returns an owned checked zero placeholder. */
  static Type round_error() { return Type(); }
  /*! @satisfies PPL-SPEC-000579 Returns an owned checked zero placeholder. */
  static Type denorm_min() { return Type(); }

  static Type infinity() {
    Type v;
    Checked::assign_special<Policy>(v.raw_value(), VC_PLUS_INFINITY,
                                    ROUND_IGNORE);
    return v;
  }

  static Type quiet_NaN() {
    Type v;
    Checked::assign_special<Policy>(v.raw_value(), VC_NAN, ROUND_IGNORE);
    return v;
  }
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Partial specialization of std::numeric_limits.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000579 Exposes checked unbounded scalar metadata
    typed zero placeholders and enabled extended-value factories. */
template <typename Policy>
class
numeric_limits<Checked_Number<mpq_class, Policy> >
: public numeric_limits<mpq_class> {
private:
  typedef Checked_Number<mpq_class, Policy> Type;

public:
  static const bool has_infinity = Policy::has_infinity;
  static const bool has_quiet_NaN =  Policy::has_nan;

  /*! @satisfies PPL-SPEC-000579 Returns an owned checked zero placeholder. */
  static Type min() { return Type(); }
  /*! @satisfies PPL-SPEC-000579 Returns an owned checked zero placeholder. */
  static Type max() { return Type(); }
  /*! @satisfies PPL-SPEC-000579 Returns an owned checked zero placeholder. */
  static Type lowest() { return Type(); }
  /*! @satisfies PPL-SPEC-000579 Returns an owned checked zero placeholder. */
  static Type epsilon() { return Type(); }
  /*! @satisfies PPL-SPEC-000579 Returns an owned checked zero placeholder. */
  static Type round_error() { return Type(); }
  /*! @satisfies PPL-SPEC-000579 Returns an owned checked zero placeholder. */
  static Type denorm_min() { return Type(); }

  static Type infinity() {
    Type v;
    Checked::assign_special<Policy>(v.raw_value(), VC_PLUS_INFINITY,
                                    ROUND_IGNORE);
    return v;
  }

  static Type quiet_NaN() {
    Type v;
    Checked::assign_special<Policy>(v.raw_value(), VC_NAN, ROUND_IGNORE);
    return v;
  }
};

#undef PPL_CHECKED_LIMITS_FACTORY

} // namespace std

#endif // !defined(PPL_checked_numeric_limits_hh)

/* Implementation of the C interface: declarations.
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
    \brief Common typed-handle conversions and generated C output wrappers.
*/

#ifndef PPL_ppl_c_implementation_common_defs_hh
#define PPL_ppl_c_implementation_common_defs_hh 1

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include <span>
#include "ppl.hh"
#include "interfaced_polyhedra.hh"
#include "ppl_c.h"
#include <memory>
#include <cerrno>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace Parma_Polyhedra_Library {

namespace Interfaces {

namespace C {

extern "C" /* @satisfies PPL-SPEC-001516 */ typedef void
(*error_handler_type)(enum ppl_enum_error_code code, const char* description);

extern PPL_C_TLS error_handler_type user_error_handler;

/*! @satisfies PPL-SPEC-001516 */
void notify_error(enum ppl_enum_error_code code, const char* description);

/*! Reports a directly detected C failure while preserving its errno detail.
    @satisfies PPL-SPEC-001516
*/
inline int
report_error(enum ppl_enum_error_code code, const char* description) {
  const int saved_errno = errno;
  notify_error(code, description);
  errno = saved_errno;
  return code;
}

/* @satisfies PPL-SPEC-001526
   @satisfies PPL-SPEC-001558 */
Relation_Symbol relation_symbol(enum ppl_enum_Constraint_Type t);

/* @satisfies PPL-SPEC-001564 */
Bounded_Integer_Type_Width
bounded_integer_type_width(enum ppl_enum_Bounded_Integer_Type_Width w);

/* @satisfies PPL-SPEC-001564 */
Bounded_Integer_Type_Representation
bounded_integer_type_representation(enum ppl_enum_Bounded_Integer_Type_Representation r);

/*! \brief
  A class to wrap an array of fixed length into a partial function interface
  suitable for the map_space_dimension() methods.

  @satisfies PPL-SPEC-001559
*/
class Array_Partial_Function_Wrapper {
public:
  /*! \brief
    Borrows the fixed mapping range \p v. The array must remain live
    and unchanged while the wrapper and its cached queries are used.

    @satisfies PPL-SPEC-001559
  */
  explicit Array_Partial_Function_Wrapper(std::span<const dimension_type> v);

  /*! \brief
    Returns <CODE>true</CODE> if and only if the represented partial
    function has an empty codomain (i.e., it is always undefined).

    @satisfies PPL-SPEC-001559
  */
  bool has_empty_codomain() const;

  /*! \brief
    Returns the maximum value that belongs to the codomain
    of the partial function.

    @satisfies PPL-SPEC-001559
  */
  dimension_type max_in_codomain() const;

  /*! \brief
    Assigns to \p j the value associated to \p i by \p *this, if any.

    Let \f$f\f$ be the function represented by \p *this and \f$k\f$ be
    the value of \p i.  If \f$f\f$ is defined in \f$k\f$, then
    \f$f(k)\f$ is assigned to \p j and <CODE>true</CODE> is returned.
    If \f$f\f$ is undefined in \f$k\f$, then <CODE>false</CODE> is
    returned.

    @satisfies PPL-SPEC-001559
  */
  bool maps(dimension_type i, dimension_type& j) const;

private:
  //! Borrows the read-only array implementing the map.
  std::span<const dimension_type> vec;

  //! Cache for computing the maximum dimension in the codomain.
  mutable dimension_type max_in_codomain_;

  //! Cache for computing emptiness:
  //! -1 if we still don't know, 0 if not empty, 1 if empty.
  mutable int empty;
};

/* @satisfies PPL-SPEC-001552 */
class timeout_exception : public Parma_Polyhedra_Library::Throwable {
public:
  void throw_me() const override;
  /* @satisfies PPL-SPEC-001552 */
  int priority() const {
    return 0;
  }
};

void reset_timeout();

/* @satisfies PPL-SPEC-001553 */
class deterministic_timeout_exception
  : public Parma_Polyhedra_Library::Throwable {
public:
  void throw_me() const override;
  /* @satisfies PPL-SPEC-001553 */
  int priority() const {
    return 0;
  }
};

void reset_deterministic_timeout();

} // namespace C

} // namespace Interfaces

} // namespace Parma_Polyhedra_Library


/*! @satisfies PPL-SPEC-001516 */
#define CATCH_STD_EXCEPTION(exception, code, return_failure) \
catch (const std::exception& e) {            \
  notify_error(code, e.what()); \
  return_failure(code); \
}

/*! @satisfies PPL-SPEC-001516 */
#define CATCH_ALL_IMPL(return_failure) \
CATCH_STD_EXCEPTION(bad_alloc, PPL_ERROR_OUT_OF_MEMORY, return_failure) \
CATCH_STD_EXCEPTION(invalid_argument, PPL_ERROR_INVALID_ARGUMENT,             \
                    return_failure)                                           \
CATCH_STD_EXCEPTION(domain_error, PPL_ERROR_DOMAIN_ERROR, return_failure) \
CATCH_STD_EXCEPTION(length_error, PPL_ERROR_LENGTH_ERROR, return_failure) \
CATCH_STD_EXCEPTION(logic_error, PPL_ERROR_LOGIC_ERROR, return_failure) \
CATCH_STD_EXCEPTION(overflow_error, PPL_ARITHMETIC_OVERFLOW, return_failure) \
CATCH_STD_EXCEPTION(runtime_error, PPL_ERROR_INTERNAL_ERROR, return_failure) \
CATCH_STD_EXCEPTION(exception, PPL_ERROR_UNKNOWN_STANDARD_EXCEPTION,          \
                    return_failure)                                           \
catch (timeout_exception&) { \
  reset_timeout(); \
  notify_error(PPL_TIMEOUT_EXCEPTION, "PPL timeout expired"); \
  return_failure(PPL_TIMEOUT_EXCEPTION); \
} \
catch (deterministic_timeout_exception&) { \
  reset_deterministic_timeout(); \
  notify_error(PPL_TIMEOUT_EXCEPTION, "PPL deterministic timeout expired"); \
  return_failure(PPL_TIMEOUT_EXCEPTION); \
} \
catch (...) { \
  notify_error(PPL_ERROR_UNEXPECTED_ERROR, \
               "completely unexpected error: a bug in the PPL"); \
  return_failure(PPL_ERROR_UNEXPECTED_ERROR); \
}

#define RETURN_C_ERROR(code) return code
#define RETURN_C_NULL(code) return nullptr
/*! @satisfies PPL-SPEC-001516 */
#define CATCH_ALL CATCH_ALL_IMPL(RETURN_C_ERROR)
#define CATCH_ALL_NULL CATCH_ALL_IMPL(RETURN_C_NULL)

#define DECLARE_CONVERSIONS(Type, CPP_Type)             \
  /*! @satisfies PPL-SPEC-001514 */ \
  /*! @satisfies PPL-SPEC-001565 Preserves C handle/native type correspondence. */ \
  inline const CPP_Type*                                \
  to_const(ppl_const_##Type##_t x) {                    \
    return reinterpret_cast<const CPP_Type*>(x);        \
  }                                                     \
                                                        \
  /*! @satisfies PPL-SPEC-001514 */ \
  /*! @satisfies PPL-SPEC-001565 Preserves C handle/native type correspondence. */ \
  inline CPP_Type*                                      \
  to_nonconst(ppl_##Type##_t x) {                       \
    return reinterpret_cast<CPP_Type*>(x);              \
  }                                                     \
                                                        \
  /*! @satisfies PPL-SPEC-001514 */ \
  /*! @satisfies PPL-SPEC-001565 Preserves C handle/native type correspondence. */ \
  inline ppl_const_##Type##_t                           \
  to_const(const CPP_Type* x) {                         \
    return reinterpret_cast<ppl_const_##Type##_t>(x);   \
  }                                                     \
                                                        \
  /*! @satisfies PPL-SPEC-001514 */ \
  /*! @satisfies PPL-SPEC-001565 Preserves C handle/native type correspondence. */ \
  inline ppl_##Type##_t                                 \
  to_nonconst(CPP_Type* x) {                            \
    return reinterpret_cast<ppl_##Type##_t>(x);         \
  }

/*! \brief Defines C wrappers for human-readable output to standard output, a file or a string.

    \param Type The suffix identifying the exported opaque-handle type.

    Translate stream failures and allocation failures through the C error protocol.
    @satisfies PPL-SPEC-001520
*/
#define DEFINE_PRINT_FUNCTIONS(Type)                                    \
  int                                                                   \
  ppl_io_print_##Type(ppl_const_##Type##_t x) try {                     \
    using namespace IO_Operators;                                       \
    stdiobuf sb(stdout);                                                \
    std::ostream os(&sb);                                               \
    os << *to_const(x);                                                 \
    if (!os) {                                                          \
      return report_error(PPL_STDIO_ERROR,                              \
                          "C input/output operation failed");           \
    }                                                                   \
    return 0;                                                           \
  }                                                                     \
  CATCH_ALL                                                             \
                                                                        \
  int                                                                   \
  ppl_io_fprint_##Type(FILE* file, ppl_const_##Type##_t x) try {        \
    using namespace IO_Operators;                                       \
    stdiobuf sb(file);                                                  \
    std::ostream os(&sb);                                               \
    os << *to_const(x);                                                 \
    if (!os) {                                                          \
      return report_error(PPL_STDIO_ERROR,                              \
                          "C input/output operation failed");           \
    }                                                                   \
    return 0;                                                           \
  }                                                                     \
  CATCH_ALL                                                             \
                                                                        \
  int                                                                   \
  ppl_io_asprint_##Type(char** strp, ppl_const_##Type##_t x) try {      \
    using namespace IO_Operators;                                       \
    std::ostringstream os;                                              \
    os << *to_const(x);                                                 \
    if (!os) {                                                          \
      return report_error(PPL_STDIO_ERROR,                              \
                          "C input/output operation failed");           \
    }                                                                   \
    *strp = strdup(os.str().c_str());                                   \
    if (*strp == nullptr) {                                             \
      return report_error(PPL_ERROR_OUT_OF_MEMORY,                      \
                          "C output buffer allocation failed");         \
    }                                                                   \
    return 0;                                                           \
  }                                                                     \
  CATCH_ALL

/*! \brief Defines C wrappers for ASCII export and replacement loading.

    \param Type The suffix identifying the exported opaque-handle type.

    Translate stream failures and library exceptions through the C error protocol.
    @satisfies PPL-SPEC-001522
*/
#define DEFINE_ASCII_DUMP_FUNCTIONS(Type)                               \
  int                                                                   \
  ppl_##Type##_ascii_dump(ppl_const_##Type##_t x, FILE* file) try {     \
    stdiobuf sb(file);                                                  \
    std::ostream os(&sb);                                               \
    to_const(x)->ascii_dump(os);                                        \
    if (!os) {                                                          \
      return report_error(PPL_STDIO_ERROR,                              \
                          "C input/output operation failed");           \
    }                                                                   \
    return 0;                                                           \
  }                                                                     \
  CATCH_ALL

#define DEFINE_ASCII_LOAD_FUNCTIONS(Type)                               \
  int                                                                   \
  ppl_##Type##_ascii_load(ppl_##Type##_t x, FILE* file) try {           \
    stdiobuf sb(file);                                                  \
    std::istream is(&sb);                                               \
    if (!to_nonconst(x)->ascii_load(is)) {                              \
      return report_error(PPL_STDIO_ERROR,                              \
                          "C input/output operation failed");           \
    }                                                                   \
    return 0;                                                           \
  }                                                                     \
  CATCH_ALL

#define DEFINE_ASCII_DUMP_LOAD_FUNCTIONS(Type)  \
  DEFINE_ASCII_DUMP_FUNCTIONS(Type)             \
  DEFINE_ASCII_LOAD_FUNCTIONS(Type)

#define DEFINE_OUTPUT_FUNCTIONS(Type)           \
  DEFINE_PRINT_FUNCTIONS(Type)                  \
  DEFINE_ASCII_DUMP_LOAD_FUNCTIONS(Type)

#include "ppl_c_implementation_common_inlines.hh"

#endif // !defined(PPL_ppl_c_implementation_common_defs_hh)

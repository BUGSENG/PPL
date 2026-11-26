/* Declarations of global objects.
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

#ifndef PPL_GLOBALS_DEFS_HH
#define PPL_GLOBALS_DEFS_HH 1

#include "globals_types.hh"
#include "Handler_types.hh"
#include "C_Integer.hh"
#include "Slow_Copy.hh"
#include "Temp_defs.hh"
#include "Is_Native.hh"
#include <exception>
#include <type_traits>
#include <utility>
#include <gmpxx.h>

#ifdef PPL_THREAD_SAFE
#include <atomic>
#endif

#ifndef PPL_PROFILE_ADD_WEIGHT
#define PPL_PROFILE_ADD_WEIGHT 0
#endif

#if defined(NDEBUG)

#if PPL_PROFILE_ADD_WEIGHT

/*! @satisfies PPL-SPEC-001598 */
#define WEIGHT_BEGIN() Weight_Profiler::begin()

/*! @satisfies PPL-SPEC-001598 Shared profiling points require serialized use. */
#define WEIGHT_ADD(delta)                                     \
  do {                                                        \
    static Weight_Profiler ppl_weight_profiler_local(__FILE__, __LINE__, delta);   \
    ppl_weight_profiler_local.end();                                               \
  } while (false)

/*! @satisfies PPL-SPEC-001598 Shared profiling points require serialized use. */
#define WEIGHT_ADD_MUL(delta, factor)                                   \
  do {                                                                  \
    static Weight_Profiler ppl_weight_profiler_local(__FILE__, __LINE__, delta);             \
    ppl_weight_profiler_local.end(factor);                                                   \
  } while (false)

#else // !PPL_PROFILE_ADD_WEIGHT

/*! @satisfies PPL-SPEC-000867 */
#define WEIGHT_BEGIN()                          \
  do {                                          \
  } while (false)

/*! @satisfies PPL-SPEC-000867 */
#define WEIGHT_ADD(delta)                       \
  do {                                          \
    Weightwatch_Traits::weight += (delta);      \
  } while (false)

/*! @satisfies PPL-SPEC-000867 */
#define WEIGHT_ADD_MUL(delta, factor)                   \
  do {                                                  \
    Weightwatch_Traits::weight += (delta)*(factor);     \
  } while (false)

#endif // !PPL_PROFILE_ADD_WEIGHT

#else // !defined(NDEBUG)

/*! @satisfies PPL-SPEC-000867 */
#define WEIGHT_BEGIN()

/*! @satisfies PPL-SPEC-000867 */
#define WEIGHT_ADD(delta)                       \
  do {                                          \
    if (!In_Assert::asserting()) {              \
      Weightwatch_Traits::weight += delta;      \
    }                                           \
  } while (false)

/*! @satisfies PPL-SPEC-000867 */
#define WEIGHT_ADD_MUL(delta, factor)                   \
  do {                                                  \
    if (!In_Assert::asserting()) {                      \
      Weightwatch_Traits::weight += (delta) * (factor); \
    }                                                   \
  } while (false)

#endif // !defined(NDEBUG)


namespace Parma_Polyhedra_Library {

//! Returns a value that does not designate a valid dimension.
/*! @satisfies PPL-SPEC-000011 Returns the reserved maximum index value.

  \return
  A value that does not designate a valid dimension.
*/
dimension_type
not_a_dimension();

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Returns the hash code for space dimension \p dim.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
int32_t
hash_code_from_dimension(dimension_type dim);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  Make sure swap() is specialized when needed.

  This will cause a compile-time error whenever a specialization for \p T
  is beneficial but missing.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*!
    @satisfies PPL-SPEC-001633
*/
template <typename T>
  requires Slow_Copy<T>::value
inline void
swap(T&, T&) {
  static_assert(!Slow_Copy<T>::value, "missing swap specialization");
}

/*! \brief
  Declare a local variable named \p id, of type Coefficient, and containing
  an unknown initial value.

  Use of this macro to declare temporaries of type Coefficient results
  in decreased memory allocation overhead and in better locality.
*/
#define PPL_DIRTY_TEMP_COEFFICIENT(id) \
PPL_DIRTY_TEMP(Parma_Polyhedra_Library::Coefficient, id)

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Speculative allocation function.
/*!
  \return
  The actual capacity to be allocated.

  \param requested_size
  The number of elements we need.

  \param maximum_size
  The maximum number of elements to be allocated. It is assumed
  to be no less than \p requested_size.

  Computes a capacity given a requested size.
  Allows for speculative allocation aimed at reducing the number of
  reallocations enough to guarantee amortized constant insertion time
  for our vector-like data structures. In all cases, the speculative
  allocation will not exceed \p maximum_size.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
dimension_type
compute_capacity(dimension_type requested_size,
                 dimension_type maximum_size);


#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Traits class for the deterministic timeout mechanism.
/*! \ingroup PPL_CXX_interface
  This abstract base class should be instantiated by those users
  willing to provide a polynomial upper bound to the time spent
  by any invocation of a library operator.

  In a thread-safe build, computational weight, its threshold queue and
  checking function belong to the calling thread. Watcher construction,
  checking and destruction stay in that thread; other threads can use
  their own independent computational budgets.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
/*! @satisfies PPL-SPEC-000863
    @satisfies PPL-SPEC-000866 Supplies the computational-weight backend and its admitted circular ordering domain. */
struct Weightwatch_Traits {
  //! Select per-thread threshold queues in a thread-safe build.
  static constexpr bool thread_local_queue = true;

  //! The type used to specify thresholds for computational weight.
  typedef unsigned long long Threshold;

  //! The type used to specify increments of computational weight.
  typedef unsigned long long Delta;

  //! Returns the current computational weight.
  /*!
    In a thread-safe build, the returned reference denotes the calling
    thread's weight. Use it only in that thread, before the thread exits.
  */
  /*! @satisfies PPL-SPEC-000863 Borrows the configured current computational-weight counter. */
  static const Threshold& get();

  //! Compares the two weights \p a and \p b.
  /*! @satisfies PPL-SPEC-000866 Compares circularly ordered computational weights. */
  static bool less_than(const Threshold& a, const Threshold& b);

  //! Computes a \c Delta value from \p unscaled and \p scale.
  /*!
    \return
    \f$u \cdot 2^s\f$, where \f$u\f$ is the value of \p unscaled and
    \f$s\f$ is the value of \p scale.

    \param unscaled
    The value of delta before scaling.

    \param scale
    The scaling to be applied to \p unscaled.

    If \p unscaled is zero, the result is zero for every value of \p scale.

    \exception std::invalid_argument
    Thrown if the scaled value cannot be represented by \c Delta.
  */
  /*! @satisfies PPL-SPEC-000864 Converts a scaled increment with exact representability checks. */
  static Delta compute_delta(unsigned long unscaled, unsigned scale);

  //! Sets \p threshold to be \p delta units bigger than the current weight.
  /*! @satisfies PPL-SPEC-000865 Forms the modular absolute threshold. */
  static void from_delta(Threshold& threshold, const Delta& delta);

  //! The current computational weight, per thread in a thread-safe build.
  static PPL_TLS constinit Threshold weight;

  /*! \brief
    A pointer to the function that has to be called when checking
    the reaching of thresholds.

    This slot is thread-local in a thread-safe build and can be null if
    no thresholds are set. It must not be replaced while that thread has
    pending threshold events. Its proxy retains value-like function-pointer
    assignment and conversion, including independent copied snapshots.
    It does not provide a function-pointer lvalue or mixed-binary compatibility
    with the former shared field. Clients must use matching library headers.
  */
#ifdef PPL_THREAD_SAFE
  static PPL_TLS Implementation::Watchdog::Checkpoint_Hook check_function;
#else // !defined(PPL_THREAD_SAFE)
  static void (*check_function)(void);
#endif // !defined(PPL_THREAD_SAFE)
};


#ifndef NDEBUG

/*! @satisfies PPL-SPEC-000868 Suppresses instrumentation and abandonment within balanced diagnostic scopes. */
class In_Assert {
private:
  //! Nonzero during evaluation of assertions in the calling thread.
  static PPL_TLS constinit unsigned int count;
public:
  /* @satisfies PPL-SPEC-000868 */
  In_Assert() {
    ++count;
  }
  /* @satisfies PPL-SPEC-000868 */
  ~In_Assert() {
    --count;
  }
  /* @satisfies PPL-SPEC-000868 */
  static bool asserting() {
    return count != 0;
  }
};

#endif


//! User objects the PPL can throw.
/*! \ingroup PPL_CXX_interface
  This abstract base class should be instantiated by those users
  willing to provide a polynomial upper bound to the time spent
  by any invocation of a library operator.
*/
/*! @satisfies PPL-SPEC-000869 Provides a caller-owned polymorphic interruption action and virtual cleanup. */
class Throwable {
public:
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Defines the borrowed polymorphic abandonment exception protocol
      without transferring its ownership.
    @satisfies PPL-SPEC-000869
  */
  #endif
  /* @satisfies PPL-SPEC-000869 */
  Throwable() = default;
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Defines the borrowed polymorphic abandonment exception protocol
      without transferring its ownership.
    @satisfies PPL-SPEC-000869
  */
  #endif
  /* @satisfies PPL-SPEC-000869 */
  Throwable(const Throwable&) = default;
  #ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
  /*!
    \brief Defines the borrowed polymorphic abandonment exception protocol
      without transferring its ownership.
    \return Reference to the updated left operand.
    @satisfies PPL-SPEC-000869
  */
  #endif
  /* @satisfies PPL-SPEC-000869 */
  Throwable& operator=(const Throwable&) = default;

  //! Throws the user defined exception object.
  /* @satisfies PPL-SPEC-000869 */
  virtual void throw_me() const = 0;

  //! Virtual destructor.
  virtual ~Throwable();
};

#ifdef PPL_THREAD_SAFE
/*! @satisfies PPL-SPEC-000863 */
typedef std::atomic<const Throwable*> abandon_type;
#else // !defined(PPL_THREAD_SAFE)
#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*!
  \brief Selects the shared borrowed abandonment-request pointer type.
  @satisfies PPL-SPEC-000869
*/
#endif
/* @satisfies PPL-SPEC-000869 */
typedef const Throwable* volatile abandon_type;
#endif // !defined(PPL_THREAD_SAFE)

/*! \brief
  A pointer to an exception object.

  \ingroup PPL_CXX_interface
  This pointer, which is initialized to zero, is repeatedly checked
  along any super-linear (i.e., computationally expensive) computation
  path in the library.
  When it is found nonzero the exception it points to is thrown.
  In other words, making this pointer point to an exception (and
  leaving it in this state) ensures that the library will return
  control to the client application, possibly by throwing the given
  exception, within a time that is a linear function of the size
  of the representation of the biggest object (powerset of polyhedra,
  polyhedron, system of constraints or generators) on which the library
  is operating upon.

  \note
  The only sensible way to assign to this pointer is from within a
  signal handler or from a parallel thread.  For this reason, the
  library, apart from ensuring that the pointer is initially set to zero,
  never assigns to it.  In particular, it does not zero it again when
  the exception is thrown: it is the client's responsibility to do so.
*/
/*! @satisfies PPL-SPEC-000869 Retains a borrowed persistent request in the configured thread-specific slot. */
extern PPL_TLS abandon_type abandon_expensive_computations;

#ifdef PPL_THREAD_SAFE
namespace Implementation {

// Requests published through interrupt_thread() belong to its registration.
/*! @satisfies PPL-SPEC-001733 */
extern PPL_TLS constinit abandon_type interruptible_request;

} // namespace Implementation
#endif // defined(PPL_THREAD_SAFE)

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  If the pointer abandon_expensive_computations is found
  to be nonzero, the exception it points to is thrown.

  \relates Throwable
*/
#endif
/*! @satisfies PPL-SPEC-000868
    @satisfies PPL-SPEC-000870 Checks thresholds before the current caller request outside assertion evaluation. */
void
maybe_abandon();

//! A tag class.
/*! \ingroup PPL_CXX_interface
  Tag class to distinguish those constructors that recycle the data
  structures of their arguments, instead of taking a copy.
  @satisfies PPL-SPEC-000409
*/
struct Recycle_Input {
};

// Turn s into a string: PPL_STR(x + y) => "x + y".
#define PPL_STR(s) #s
// Turn the expansion of s into a string: PPL_XSTR(x) => "x expanded".
#define PPL_XSTR(s) PPL_STR(s)

#define PPL_OUTPUT_DECLARATIONS                                         \
  /*! \brief Writes to \c std::cerr an ASCII representation of \p *this. */ \
  void ascii_dump() const;                                              \
  /*! \brief Writes to \p s an ASCII representation of \p *this. \param s The destination stream. */     \
  void ascii_dump(std::ostream& s) const;                               \
  /*! \brief Prints \p *this to \c std::cerr using \c operator<<. */    \
  void print() const;

#define PPL_OUTPUT_DEFINITIONS(class_name)                      \
  void                                                          \
  Parma_Polyhedra_Library::class_name::ascii_dump() const {     \
    ascii_dump(std::cerr);                                      \
  }                                                             \
                                                                \
  void                                                          \
  Parma_Polyhedra_Library::class_name::print() const {          \
    using IO_Operators::operator<<;                             \
    std::cerr << *this;                                         \
  }

/*! @satisfies PPL-SPEC-001605 Supplies the polyhedron status stderr helpers.
    @satisfies PPL-SPEC-001610 Supplies the grid status stderr helpers. */
#define PPL_OUTPUT_DEFINITIONS_ASCII_ONLY(class_name)                   \
  void                                                                  \
  Parma_Polyhedra_Library::class_name::ascii_dump() const {             \
    ascii_dump(std::cerr);                                              \
  }                                                                     \
                                                                        \
  void                                                                  \
  Parma_Polyhedra_Library::class_name::print() const {                  \
    std::cerr << "No user level output operator defined "               \
              << "for class " PPL_XSTR(class_name) << "." << std::endl; \
  }

/*! \brief Defines stderr output helpers for a one-parameter class template.
    @satisfies PPL-SPEC-000937 Provides the linear-form record helper's stderr delegation.
    @satisfies PPL-SPEC-000938 Provides the linear-form print helper's stream delegation.
    @satisfies PPL-SPEC-000969 Provides the Box print helper's stream delegation.
    @satisfies PPL-SPEC-000970 Provides the Box record helper's stderr delegation.
    @satisfies PPL-SPEC-001227 Provides the Octagonal_Shape record helper's stderr delegation. @satisfies PPL-SPEC-001234 Provides its readable print delegation.
*/
#define PPL_OUTPUT_TEMPLATE_DEFINITIONS(type_symbol, class_prefix)      \
  template <typename type_symbol>                                       \
  void                                                                  \
  class_prefix::ascii_dump() const {                             \
    ascii_dump(std::cerr);                                              \
  }                                                                     \
                                                                        \
  template <typename type_symbol>                                       \
  void                                                                  \
  class_prefix::print() const {                                  \
    using IO_Operators::operator<<;                                     \
    std::cerr << *this;                                                 \
  }

#define PPL_OUTPUT_2_PARAM_TEMPLATE_DEFINITIONS(type_symbol1,           \
                                                type_symbol2,           \
                                                class_prefix)           \
  template <typename type_symbol1, typename type_symbol2>               \
  void                                                                  \
  PPL_U(class_prefix)<PPL_U(type_symbol1), PPL_U(type_symbol2)>         \
  ::ascii_dump() const {                                                \
    ascii_dump(std::cerr);                                              \
  }                                                                     \
                                                                        \
  template <typename type_symbol1, typename type_symbol2>               \
  void                                                                  \
  PPL_U(class_prefix)<PPL_U(type_symbol1), PPL_U(type_symbol2)>         \
  ::print() const {                                                     \
    using IO_Operators::operator<<;                                     \
    std::cerr << *this;                                                 \
  }

#define PPL_OUTPUT_3_PARAM_TEMPLATE_DEFINITIONS(type_symbol1,           \
                                                type_symbol2,           \
                                                type_symbol3,           \
                                                class_prefix)           \
  template <typename type_symbol1, typename type_symbol2,               \
            typename type_symbol3>                                      \
  void                                                                  \
  PPL_U(class_prefix)<PPL_U(type_symbol1), type_symbol2,                \
                      PPL_U(type_symbol3)>::ascii_dump()                \
    const {                                                             \
    ascii_dump(std::cerr);                                              \
  }                                                                     \
                                                                        \
    template <typename type_symbol1, typename type_symbol2,             \
              typename type_symbol3>                                    \
    void                                                                \
    PPL_U(class_prefix)<PPL_U(type_symbol1), type_symbol2,              \
                        PPL_U(type_symbol3)>::print()                   \
      const {                                                           \
      using IO_Operators::operator<<;                                   \
      std::cerr << *this;                                               \
    }

/*! @satisfies PPL-SPEC-001615 Supplies the BD status stderr helpers.
    @satisfies PPL-SPEC-000674 Supplies the nested box status ASCII-to-cerr forwarding and fallback print diagnostic. */
#define PPL_OUTPUT_TEMPLATE_DEFINITIONS_ASCII_ONLY(type_symbol, class_prefix) \
  template <typename type_symbol>                                       \
  void                                                                  \
  class_prefix::ascii_dump() const {                                    \
    ascii_dump(std::cerr);                                              \
  }                                                                     \
                                                                        \
  template <typename type_symbol>                                       \
  void                                                                  \
  class_prefix::print() const {                                         \
    std::cerr << "No user level output operator defined "               \
              << "for " PPL_XSTR(class_prefix) << "." << std::endl;     \
  }

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Returns <CODE>true</CODE> if \p c is any kind of space character.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
bool is_space(char c);

/*!
  @satisfies PPL-SPEC-001709
*/
template <typename T, long long v, typename Enable = void>
struct Fit : public std::false_type {};

/*!
  @satisfies PPL-SPEC-001709
*/
template <C_Integer_Type T, long long v>
struct Fit<T, v> {
  //! Integer type with the same range as T, accepted by std::in_range.
  using range_type = std::conditional_t<std::is_signed_v<T>,
                                        std::make_signed_t<T>,
                                        std::make_unsigned_t<T>>;
  static constexpr bool value = std::in_range<range_type>(v);
};

/*!
  @satisfies PPL-SPEC-001709
*/
template <typename T, long long v, bool prefer_signed = true,
          typename Enable = void>
struct Constant_ : public std::integral_constant<T, v> {
};

//! \cond
// The recursive constant selectors are implementation details.

/*!
  @satisfies PPL-SPEC-001709
*/
template <typename T, long long v, bool prefer_signed>
  requires (Fit<typename C_Integer<T>::smaller_signed_type, v>::value &&
            (prefer_signed ||
             !Fit<typename C_Integer<T>::smaller_unsigned_type, v>::value))
struct Constant_<T, v, prefer_signed>
  : public Constant_<typename C_Integer<T>::smaller_signed_type, v,
                      prefer_signed> {};

/*!
  @satisfies PPL-SPEC-001709
*/
template <typename T, long long v, bool prefer_signed>
  requires (Fit<typename C_Integer<T>::smaller_unsigned_type, v>::value &&
            (!prefer_signed ||
             !Fit<typename C_Integer<T>::smaller_signed_type, v>::value))
struct Constant_<T, v, prefer_signed>
  : public Constant_<typename C_Integer<T>::smaller_unsigned_type, v,
                      prefer_signed> {};

//! \endcond

/*!
  @satisfies PPL-SPEC-001709
*/
template <long long v, bool prefer_signed = true>
struct Constant : public Constant_<long long, v, prefer_signed> {
};

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! \name Memory Size Inspection Functions
//@{
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  For native types, returns the total size in bytes of the memory
  occupied by the type T of the (unused) parameter, i.e., sizeof(T).
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <Native_Number T>
memory_size_type
total_memory_in_bytes(const T&);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
/*! \brief
  For native types, returns the size in bytes of the memory managed
  by the type of the (unused) parameter, i.e., 0.
*/
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
template <Native_Number T>
memory_size_type
external_memory_in_bytes(const T&);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Returns the total size in bytes of the memory occupied by \p x.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
memory_size_type
total_memory_in_bytes(const mpz_class& x);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Returns the size in bytes of the memory managed by \p x.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
memory_size_type
external_memory_in_bytes(const mpz_class& x);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Returns the total size in bytes of the memory occupied by \p x.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
memory_size_type
total_memory_in_bytes(const mpq_class& x);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//! Returns the size in bytes of the memory managed by \p x.
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)
memory_size_type
external_memory_in_bytes(const mpq_class& x);

#ifdef PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS
//@} // Memory Size Inspection Functions
#endif // defined(PPL_DOXYGEN_INCLUDE_IMPLEMENTATION_DETAILS)

/*!
  @satisfies PPL-SPEC-001633
*/
template <typename T, typename Enable = void>
struct Has_OK : public std::false_type {};

/*!
  @satisfies PPL-SPEC-001633
*/
template <typename T>
  requires requires {
    typename std::integral_constant<bool (T::*)() const, &T::OK>;
  }
struct Has_OK<T> : public std::true_type {};

/*!
    @satisfies PPL-SPEC-001633
*/
template <typename T>
  requires Has_OK<T>::value
inline bool
f_OK(const T& to) {
  return to.OK();
}

#define FOK(T) inline bool f_OK(const T&) { return true; }

/* @satisfies PPL-SPEC-001633 */
FOK(char)
/* @satisfies PPL-SPEC-001633 */
FOK(signed char)
/* @satisfies PPL-SPEC-001633 */
FOK(unsigned char)
/* @satisfies PPL-SPEC-001633 */
FOK(signed short)
/* @satisfies PPL-SPEC-001633 */
FOK(unsigned short)
/* @satisfies PPL-SPEC-001633 */
FOK(signed int)
/* @satisfies PPL-SPEC-001633 */
FOK(unsigned int)
/* @satisfies PPL-SPEC-001633 */
FOK(signed long)
/* @satisfies PPL-SPEC-001633 */
FOK(unsigned long)
/* @satisfies PPL-SPEC-001633 */
FOK(signed long long)
/* @satisfies PPL-SPEC-001633 */
FOK(unsigned long long)
/* @satisfies PPL-SPEC-001633 */
FOK(float)
/* @satisfies PPL-SPEC-001633 */
FOK(double)
/* @satisfies PPL-SPEC-001633 */
FOK(long double)
/* @satisfies PPL-SPEC-001633 */
FOK(mpz_class)
/* @satisfies PPL-SPEC-001633 */
FOK(mpq_class)

void ascii_dump(std::ostream& s, Representation r);
bool ascii_load(std::istream& s, Representation& r);

dimension_type
check_space_dimension_overflow(dimension_type dim,
                               dimension_type max,
                               const char* domain,
                               const char* method,
                               const char* reason);

template <typename RA_Container>
typename RA_Container::iterator
nth_iter(RA_Container& cont, dimension_type n);

template <typename RA_Container>
typename RA_Container::const_iterator
nth_iter(const RA_Container& cont, dimension_type n);

dimension_type
least_significant_one_mask(dimension_type i);

} // namespace Parma_Polyhedra_Library

// By default, use sparse matrices both for MIP_Problem and PIP_Problem.
#ifndef PPL_USE_SPARSE_MATRIX
#define PPL_USE_SPARSE_MATRIX 1
#endif

#if defined(NDEBUG) && PPL_PROFILE_ADD_WEIGHT
#include "Weight_Profiler_defs.hh"
#endif

#include "globals_inlines.hh"

#endif // !defined(PPL_GLOBALS_DEFS_HH)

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

#include "ppl-config.h"
#include "fpu_defs.hh"

#if PPL_CAN_CONTROL_FPU
namespace {

/*!
  @verifies PPL-SPEC-000126
*/
constexpr auto platform_up =
  static_cast<Parma_Polyhedra_Library::fpu_rounding_direction_type>(
    PPL_FPU_UPWARD);
/*!
  @verifies PPL-SPEC-000126
*/
constexpr auto platform_down =
  static_cast<Parma_Polyhedra_Library::fpu_rounding_direction_type>(
    PPL_FPU_DOWNWARD);
} // namespace
#endif

#include "Checked_Number_defs.hh"
#include <array>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <type_traits>
#if !defined(NDEBUG) && (defined(__unix__) || defined(__APPLE__))
#include <cerrno>
#include <csignal>
#include <sys/wait.h>
#include <unistd.h>
#endif

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000122
  @verifies PPL-SPEC-000123
  @verifies PPL-SPEC-000127
  @verifies PPL-SPEC-000128
*/
struct Outcome {
  Result value;
  Result_Class value_class;
  Result_Relation relation;
  int overflow;
  unsigned exception_category;
};

/*!
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000122
  @verifies PPL-SPEC-000123
  @verifies PPL-SPEC-000127
  @verifies PPL-SPEC-000128
*/
constexpr Outcome outcomes[] = {
  {V_EMPTY, VC_NORMAL, VR_EMPTY, 0, 0},
  {V_EQ, VC_NORMAL, VR_EQ, 0, 1},
  {V_LT, VC_NORMAL, VR_LT, 0, 1},
  {V_GT, VC_NORMAL, VR_GT, 0, 1},
  {V_NE, VC_NORMAL, VR_NE, 0, 1},
  {V_LE, VC_NORMAL, VR_LE, 0, 1},
  {V_GE, VC_NORMAL, VR_GE, 0, 1},
  {V_LGE, VC_NORMAL, VR_LGE, 0, 1},
  {V_LT_INF, VC_NORMAL, VR_LT, -1, 2},
  {V_GT_SUP, VC_NORMAL, VR_GT, 1, 2},
  {V_LT_PLUS_INFINITY, VC_PLUS_INFINITY, VR_LT, 1, 2},
  {V_GT_MINUS_INFINITY, VC_MINUS_INFINITY, VR_GT, -1, 2},
  {V_EQ_MINUS_INFINITY, VC_MINUS_INFINITY, VR_EQ, -1, 2},
  {V_EQ_PLUS_INFINITY, VC_PLUS_INFINITY, VR_EQ, 1, 2},
  {V_NAN, VC_NAN, VR_EMPTY, 0, 0},
  {V_CVT_STR_UNK, VC_NAN, VR_EMPTY, 0, 0},
  {V_DIV_ZERO, VC_NAN, VR_EMPTY, 0, 0},
  {V_INF_ADD_INF, VC_NAN, VR_EMPTY, 0, 0},
  {V_INF_DIV_INF, VC_NAN, VR_EMPTY, 0, 0},
  {V_INF_MOD, VC_NAN, VR_EMPTY, 0, 0},
  {V_INF_MUL_ZERO, VC_NAN, VR_EMPTY, 0, 0},
  {V_INF_SUB_INF, VC_NAN, VR_EMPTY, 0, 0},
  {V_MOD_ZERO, VC_NAN, VR_EMPTY, 0, 0},
  {V_SQRT_NEG, VC_NAN, VR_EMPTY, 0, 0},
  {V_UNKNOWN_NEG_OVERFLOW, VC_NAN, VR_EMPTY, 0, 2},
  {V_UNKNOWN_POS_OVERFLOW, VC_NAN, VR_EMPTY, 0, 2}};

/*!
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000122
*/
constexpr unsigned
bits(Result value) {
  return static_cast<unsigned>(value);
}

/*!
  @verifies PPL-SPEC-000124
*/
constexpr unsigned
bits(Rounding_Dir value) {
  return static_cast<unsigned>(value);
}

/*! @verifies PPL-SPEC-000121 Checks literal code-field meanings,
    disjoint masks, relation unions and distinct diagnostic payloads. */
constexpr bool
result_codes() {
  static_assert(VC_NORMAL == 0 && VC_MINUS_INFINITY == 16 &&
                VC_PLUS_INFINITY == 32 && VC_NAN == 48 && VC_MASK == 48);
  static_assert(VR_EMPTY == 0 && VR_EQ == 1 && VR_LT == 2 && VR_GT == 4 &&
                VR_NE == 6 && VR_LE == 3 && VR_GE == 5 && VR_LGE == 7 &&
                VR_MASK == 7);
  static_assert((static_cast<unsigned>(VC_MASK) & VR_MASK) == 0);
  static_assert((bits(V_UNREPRESENTABLE) & static_cast<unsigned>(VC_MASK)) ==
                0);
  // Fixed independent bit positions distinguish storage and range
  // annotations.
  if (bits(V_OVERFLOW) != 64 || bits(V_UNREPRESENTABLE) != 128) {
    return false;
  }
  for (const Outcome& item : outcomes) {
    const unsigned value = bits(item.value);
    if ((value & 48U) != static_cast<unsigned>(item.value_class) ||
        (value & 7U) != static_cast<unsigned>(item.relation)) {
      return false;
    }
    for (const Outcome& other : outcomes) {
      if (&item != &other && item.value == other.value) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000122 Checks bit-set composition, flag clearing,
    exact extraction return types, every class/relation combination and flags.
 */
constexpr bool
result_bits_and_fields() {
  static_assert(
    std::is_same<decltype(result_class(V_EQ)), Result_Class>::value);
  static_assert(
    std::is_same<decltype(result_relation(V_EQ)), Result_Relation>::value);
  static_assert(
    std::is_same<decltype(result_relation_class(V_EQ)), Result>::value);
  for (const Outcome& a : outcomes) {
    for (const Outcome& b : outcomes) {
      if (bits(a.value & b.value) != (bits(a.value) & bits(b.value)) ||
          bits(a.value | b.value) != (bits(a.value) | bits(b.value)) ||
          bits(a.value - b.value) != (bits(a.value) & ~bits(b.value))) {
        return false;
      }
    }
  }
  for (unsigned value_class : {0U, 16U, 32U, 48U}) {
    for (unsigned relation = 0; relation != 8; ++relation) {
      for (unsigned flags : {0U, 64U, 128U, 192U}) {
        const Result code =
          static_cast<Result>(value_class | relation | flags);
        if (static_cast<unsigned>(result_class(code)) != value_class ||
            static_cast<unsigned>(result_relation(code)) != relation ||
            bits(result_relation_class(code)) != (value_class | relation)) {
          return false;
        }
      }
    }
  }
  for (const Outcome& item : outcomes) {
    const Result flagged = item.value | V_UNREPRESENTABLE;
    if (result_class(flagged) != item.value_class ||
        result_relation(flagged) != item.relation ||
        bits(result_relation_class(flagged)) !=
          (static_cast<unsigned>(item.value_class) |
           static_cast<unsigned>(item.relation)) ||
        (flagged - V_UNREPRESENTABLE) != item.value) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-000123 Checks the literal overflow-sign table,
    independent storage flags and annotated infinity class preservation. */
constexpr bool
overflow_and_representability() {
  for (const Outcome& item : outcomes) {
    if (result_overflow(item.value) != item.overflow ||
        !result_representable(item.value) ||
        result_representable(item.value | V_UNREPRESENTABLE) ||
        !result_representable((item.value | V_UNREPRESENTABLE) -
                              V_UNREPRESENTABLE)) {
      return false;
    }
    const int annotated_sign = item.value_class == VC_PLUS_INFINITY    ? 1
                               : item.value_class == VC_MINUS_INFINITY ? -1
                                                                       : 0;
    if (result_overflow(item.value | V_UNREPRESENTABLE) != annotated_sign) {
      return false;
    }
  }
  if (result_overflow(V_OVERFLOW) != 0 ||
      result_overflow(V_UNREPRESENTABLE) != 0) {
    return false;
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000124
  @verifies PPL-SPEC-000127
*/
struct Direction {
  Rounding_Dir value;
  bool down, up, ignore, unnecessary;
};

/*!
  @verifies PPL-SPEC-000124
  @verifies PPL-SPEC-000127
*/
constexpr Direction base_directions[] = {
  {ROUND_DOWN, true, false, false, false},
  {ROUND_UP, false, true, false, false},
  {ROUND_IGNORE, false, false, true, false},
  {ROUND_NOT_NEEDED, false, false, false, true}};

/*! @verifies PPL-SPEC-000124 Checks all valid base/strict combinations,
    every direction predicate, bit operations and preservation of FPU state.
 */
bool
rounding_directions() {
  static_assert(ROUND_DOWN == 0 && ROUND_UP == 1 && ROUND_IGNORE == 6 &&
                ROUND_NOT_NEEDED == 7 && ROUND_DIR_MASK == 7 &&
                ROUND_STRICT_RELATION == 8);
  static_assert(ROUND_NATIVE == ROUND_IGNORE && ROUND_DIRECT == ROUND_UP &&
                ROUND_INVERSE == ROUND_DOWN);
  static_assert(
    std::is_same<decltype(round_dir(ROUND_DOWN)), Rounding_Dir>::value);
#if PPL_CAN_CONTROL_FPU
  const auto saved = fpu_get_rounding_direction();
#endif
  for (const Direction& item : base_directions) {
    for (bool strict : {false, true}) {
      const Rounding_Dir value =
        strict ? item.value | ROUND_STRICT_RELATION : item.value;
      if (round_dir(value) != item.value || round_down(value) != item.down ||
          round_up(value) != item.up || round_ignore(value) != item.ignore ||
          round_not_needed(value) != item.unnecessary ||
          round_not_requested(value) != (item.ignore || item.unnecessary) ||
          round_direct(value) != item.up ||
          round_inverse(value) != item.down ||
          round_strict_relation(value) != strict) {
        return false;
      }
      for (const Direction& other : base_directions) {
        if (bits(value & other.value) != (bits(value) & bits(other.value)) ||
            bits(value | other.value) != (bits(value) | bits(other.value))) {
          return false;
        }
      }
    }
  }
  if (ROUND_CHECK != (ROUND_UP | ROUND_STRICT_RELATION)) {
    return false;
  }
#if PPL_CAN_CONTROL_FPU
  return fpu_get_rounding_direction() == saved;
#else
  return true;
#endif
}

/*! @verifies PPL-SPEC-000125 Checks inverse direction values,
    strict-flag preservation and involution for every admitted input. */
bool
inverse_directions() {
  const Rounding_Dir inputs[] = {ROUND_DOWN, ROUND_UP, ROUND_IGNORE};
  const Rounding_Dir outputs[] = {ROUND_UP, ROUND_DOWN, ROUND_IGNORE};
#if PPL_CAN_CONTROL_FPU
  const auto saved = fpu_get_rounding_direction();
#endif
  for (unsigned i = 0; i != 3; ++i) {
    for (bool strict : {false, true}) {
      const Rounding_Dir input =
        strict ? inputs[i] | ROUND_STRICT_RELATION : inputs[i];
      const Rounding_Dir expected =
        strict ? outputs[i] | ROUND_STRICT_RELATION : outputs[i];
      if (inverse(input) != expected || inverse(inverse(input)) != input) {
        return false;
      }
    }
  }
#if PPL_CAN_CONTROL_FPU
  return fpu_get_rounding_direction() == saved;
#else
  return true;
#endif
}

#if PPL_CAN_CONTROL_FPU
/*! @verifies PPL-SPEC-000126 Compares bound mappings against the
    configured platform constants without changing the hardware state. */
bool
platform_rounding_encodings() {
  const auto saved = fpu_get_rounding_direction();
  return round_fpu_dir(ROUND_UP) == platform_up &&
         round_fpu_dir(ROUND_DOWN) == platform_down &&
         round_fpu_dir(ROUND_UP | ROUND_STRICT_RELATION) == platform_up &&
         round_fpu_dir(ROUND_DOWN | ROUND_STRICT_RELATION) == platform_down &&
         fpu_get_rounding_direction() == saved;
}
#endif

// These assertions exercise the public utility interface during translation.
static_assert(result_codes());
static_assert(result_bits_and_fields());
static_assert(overflow_and_representability());

/*! @verifies PPL-SPEC-000124 Checks every admitted constant request.
    @verifies PPL-SPEC-000125 Checks constant inversion and strict flags.
*/
constexpr bool
constant_rounding_requests() {
  for (const Direction& item : base_directions) {
    for (bool strict : {false, true}) {
      const auto request = strict ? item.value | ROUND_STRICT_RELATION
                                  : item.value;
      if (round_dir(request) != item.value ||
          round_down(request) != item.down || round_up(request) != item.up ||
          round_ignore(request) != item.ignore ||
          round_not_needed(request) != item.unnecessary ||
          round_not_requested(request) != (item.ignore || item.unnecessary) ||
          round_direct(request) != item.up ||
          round_inverse(request) != item.down ||
          round_strict_relation(request) != strict ||
          (request & ROUND_DIR_MASK) != item.value) {
        return false;
      }
      if (!item.unnecessary) {
        const auto reversed = inverse(request);
        if (inverse(reversed) != request ||
            round_up(reversed) != item.down ||
            round_down(reversed) != item.up ||
            round_ignore(reversed) != item.ignore ||
            round_strict_relation(reversed) != strict) {
          return false;
        }
      }
    }
  }
  return true;
}

static_assert(constant_rounding_requests());
#if PPL_CAN_CONTROL_FPU
static_assert(round_fpu_dir(ROUND_UP) == platform_up);
static_assert(round_fpu_dir(ROUND_DOWN) == platform_down);
static_assert(round_fpu_dir(ROUND_CHECK) == platform_up);
static_assert(round_fpu_dir(ROUND_DOWN | ROUND_STRICT_RELATION) == platform_down);
#endif

/*! @verifies PPL-SPEC-000127 Checks exact-request translation in both
    assertion modes, equality-containing weak relations and unchanged codes
    under valid checker use. */
bool
internal_exactness_checks() {
  for (const Direction& item : base_directions) {
    for (bool strict : {false, true}) {
      const Rounding_Dir direction =
        strict ? item.value | ROUND_STRICT_RELATION : item.value;
      Rounding_Dir expected = direction;
#ifndef NDEBUG
      if (direction == ROUND_NOT_NEEDED) {
        expected = ROUND_CHECK;
      }
#endif
      if (rounding_dir(direction) != expected) {
        return false;
      }
      for (const Outcome& outcome : outcomes) {
        if (direction == ROUND_NOT_NEEDED) {
          if ((outcome.relation & VR_EQ) == 0) {
            continue;
          }
          if (check_result(outcome.value, direction) != outcome.value) {
            return false;
          }
        } else if (check_result(outcome.value, direction) != outcome.value ||
                   check_result(outcome.value | V_UNREPRESENTABLE,
                                direction) !=
                     (outcome.value | V_UNREPRESENTABLE)) {
          return false;
        }
      }
    }
  }
  return true;
}

#if !defined(NDEBUG) && (defined(__unix__) || defined(__APPLE__))
template <typename Function>
bool
assertion_rejected(Function function) {
  const pid_t child = fork();
  if (child == -1) {
    return false;
  }
  if (child == 0) {
    close(STDERR_FILENO);
    try {
      function();
    } catch (...) {
      _exit(2);
    }
    _exit(0);
  }
  int status = 0;
  pid_t waited;
  do {
    waited = waitpid(child, &status, 0);
  } while (waited == -1 && errno == EINTR);
  return waited == child && WIFSIGNALED(status) &&
         WTERMSIG(status) == SIGABRT;
}

template <typename F>
bool
inexact_division_rejected() {
  // A nonzero dyadic cannot equal 1/3, so the exactness premise is false.
  // First require a strict reported relation: unavailable status is unknown.
  volatile F numerator = F(1), denominator = F(3);
  Checked_Number<F, Check_Overflow_Policy<F>> observed;
  const Result status =
    div_assign_r(observed, F(numerator), F(denominator), ROUND_CHECK);
  if ((result_relation(status) & VR_EQ) != 0) {
#if PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG
    return false;
#else
    return true;
#endif
  }
  return assertion_rejected([&] {
    Checked_Number<F, Check_Overflow_Policy<F>> value;
    (void)div_assign_r(value, F(numerator), F(denominator), ROUND_NOT_NEEDED);
  });
}
#endif

/*! @verifies PPL-SPEC-000127 Requires the debug checker to reject every
    relation excluding equality and observable inexact native division. */
bool
contradictory_exactness_diagnostics() {
#if !defined(NDEBUG) && (defined(__unix__) || defined(__APPLE__))
  for (Result result : {V_EMPTY, V_LT, V_GT, V_NE}) {
    if (!assertion_rejected([=] {
          (void)check_result(result, ROUND_NOT_NEEDED);
        })) {
      return false;
    }
  }
#if PPL_SUPPORTED_FLOAT
  if (!inexact_division_rejected<float>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_DOUBLE
  if (!inexact_division_rejected<double>()) {
    return false;
  }
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  if (!inexact_division_rejected<long double>()) {
    return false;
  }
#endif
#endif
  return true;
}

/*!
  @verifies PPL-SPEC-000128
*/
unsigned
exception_category(Result value) {
  try {
    throw_result_exception(value);
  } catch (const std::domain_error&) {
    return 0;
  } catch (const std::overflow_error&) {
    return 2;
  } catch (const std::logic_error&) {
    return 1;
  } catch (...) {
    return 3;
  }
  return 4;
}

/*! @verifies PPL-SPEC-000128 Checks every named result's exception
    category, unrepresentable-flag removal and the unrecognized-code default.
 */
bool
exception_dispatch() {
  for (const Outcome& item : outcomes) {
    if (exception_category(item.value) != item.exception_category ||
        exception_category(item.value | V_UNREPRESENTABLE) !=
          item.exception_category) {
      return false;
    }
  }
  return exception_category(V_EQ | V_OVERFLOW) == 1;
}

/*!
  \brief Run the numericprotocols1 contract controls and report their
    outcome.
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000122
  @verifies PPL-SPEC-000123
  @verifies PPL-SPEC-000124
  @verifies PPL-SPEC-000125
  @verifies PPL-SPEC-000126
  @verifies PPL-SPEC-000127
  @verifies PPL-SPEC-000128
*/
struct Test {
  const char* name;
  bool (*function)();
};

} // namespace

/*!
  \brief Run the numericprotocols1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000121
  @verifies PPL-SPEC-000122
  @verifies PPL-SPEC-000123
  @verifies PPL-SPEC-000124
  @verifies PPL-SPEC-000125
  @verifies PPL-SPEC-000126
  @verifies PPL-SPEC-000127
  @verifies PPL-SPEC-000128
*/
int
main() {
  const Test tests[] = {
    {"result_codes", result_codes},
    {"result_bits_and_fields", result_bits_and_fields},
    {"overflow_and_representability", overflow_and_representability},
    {"rounding_directions", rounding_directions},
    {"inverse_directions", inverse_directions},
#if PPL_CAN_CONTROL_FPU
    {"platform_rounding_encodings", platform_rounding_encodings},
#endif
    {"internal_exactness_checks", internal_exactness_checks},
    {"contradictory_exactness_diagnostics",
     contradictory_exactness_diagnostics},
    {"exception_dispatch", exception_dispatch},
  };
  bool all_succeeded = true;
  for (const Test& test : tests) {
    bool succeeded = false;
    try {
      succeeded = test.function();
    } catch (const std::exception& error) {
      std::cerr << test.name << ": " << error.what() << '\n';
    } catch (...) {
      std::cerr << test.name << ": unexpected exception\n";
    }
    if (!succeeded) {
      std::cerr << test.name << ": failed\n";
      all_succeeded = false;
    }
  }
  return all_succeeded ? 0 : 1;
}

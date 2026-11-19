/* Testing Linear_Expression's no-alias preconditions.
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
#include <array>
#include <type_traits>

#if defined(__unix__) || defined(__APPLE__)
#include <cerrno>
#include <csignal>
#include <string>
#include <sys/wait.h>
#include <unistd.h>
#endif // defined(__unix__) || defined(__APPLE__)

namespace {

#if !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))

void
assertion_abort(int) {
  // Avoid core files and desktop crash reports from these deliberate
  // failures.
  _exit(78);
}

template <typename Row>
void
violate_contract(unsigned which) {
  const Variable A(0);
  const Variable B(1);
  Linear_Expression_Impl<Row> x(Coefficient(2));
  x.set_space_dimension(2);
  x.set_coefficient(A, Coefficient(2));
  x.set_coefficient(B, Coefficient(4));
  Linear_Expression_Impl<Row> y(Coefficient(3));
  y.set_space_dimension(2);
  y.set_coefficient(A, Coefficient(1));
  const Coefficient one(1);
  const Coefficient two(2);
  const Coefficient zero(0);
  switch (which) {
  case 0:
    x.linear_combine(x, two, one);
    break;
  case 1:
    x.linear_combine_lax(x, two, zero);
    break;
  case 2:
    x.linear_combine(x, two, one, 1, 3);
    break;
  case 3:
    x.linear_combine_lax(x, zero, zero, 1, 3);
    break;
  case 4:
    x.linear_combine(x, A);
    break;
  case 5:
    x.add_mul_assign(zero, x);
    break;
  case 6:
    x.sub_mul_assign(zero, x);
    break;
  case 7:
    x.linear_combine(y, x.coefficient(A), one);
    break;
  case 8:
    x.linear_combine_lax(y, one, x.coefficient(A));
    break;
  case 9:
    x.linear_combine(y, x.coefficient(A), one, 1, 3);
    break;
  case 10:
    x.linear_combine_lax(y, one, x.coefficient(A), 1, 3);
    break;
  case 11:
    x *= x.coefficient(A);
    break;
  case 12:
    x /= x.coefficient(A);
    break;
  case 13:
    x.mul_assign(x.coefficient(A), 1, 3);
    break;
  case 14:
    x.exact_div_assign(x.coefficient(A), 1, 3);
    break;
  case 15:
    x.add_mul_assign(x.coefficient(A), y);
    break;
  case 16:
    x.sub_mul_assign(x.coefficient(A), y);
    break;
  case 17:
    x.add_mul_assign(x.coefficient(A), B);
    break;
  case 18:
    x.sub_mul_assign(x.coefficient(A), B);
    break;
  default:
    _exit(90);
  }
}

template <typename Row>
bool
contract_assertions() {
  const unsigned cases =
    std::is_reference<Coefficient_traits::const_reference>::value ? 19 : 7;
  for (unsigned which = 0; which != cases; ++which) {
    std::array<int, 2> descriptors;
    if (pipe(descriptors.data()) != 0) {
      return false;
    }
    std::cout.flush();
    std::cerr.flush();
    const pid_t child = fork();
    if (child == -1) {
      close(descriptors[0]);
      close(descriptors[1]);
      return false;
    }
    if (child == 0) {
      close(descriptors[0]);
      if (dup2(descriptors[1], STDERR_FILENO) == -1 ||
          std::signal(SIGABRT, assertion_abort) == SIG_ERR) {
        _exit(91);
      }
      close(descriptors[1]);
      alarm(5);
      try {
        violate_contract<Row>(which);
      } catch (...) {
        _exit(92);
      }
      _exit(93);
    }
    close(descriptors[1]);
    std::string diagnostic;
    std::array<char, 512> buffer;
    bool read_ok = true;
    for (;;) {
      const ssize_t count =
        read(descriptors[0], buffer.data(), buffer.size());
      if (count > 0) {
        diagnostic.append(buffer.data(), static_cast<size_t>(count));
      } else if (count == 0) {
        break;
      } else if (errno != EINTR) {
        read_ok = false;
        break;
      }
    }
    close(descriptors[0]);
    int status;
    pid_t waited;
    do {
      waited = waitpid(child, &status, 0);
    } while (waited == -1 && errno == EINTR);
    const char* expected =
      which < 7 ? "static_cast<const void*>" : "coefficient_is_owned";
    const bool ok = read_ok && waited == child && WIFEXITED(status) &&
                    WEXITSTATUS(status) == 78 &&
                    diagnostic.find(expected) != std::string::npos;
    nout << "no-alias assertion: case=" << which << "; checked=" << ok
         << '\n';
    if (!ok) {
      nout << diagnostic;
      return false;
    }
  }
  return true;
}

#endif // !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))

/* @verifies PPL-SPEC-000077
   @verifies PPL-SPEC-000078
   @verifies PPL-SPEC-001591 */
bool
debug_no_alias_contract() {
#if !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))
  return contract_assertions<Dense_Row>() &&
         contract_assertions<Sparse_Row>();
#else
  nout << "no-alias assertion subprocesses require assertions and POSIX.\n";
  return true;
#endif // !defined(PPL_NDEBUG) && (defined(__unix__) || defined(__APPLE__))
}

/*!
  \brief Check affine combination aliases retain exact entry-value semantics.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000079
*/
bool
bounded_different_dimensions() {
  // The unchanged implementation rejected this valid interval because
  // it required the whole dense destination to be as large as the source.
  const Variable A(0);
  const Variable C(2);
  for (bool lax : {false, true}) {
    Linear_Expression_Impl<Dense_Row> x(Coefficient(3));
    x.set_space_dimension(1);
    x.set_coefficient(A, Coefficient(2));
    Linear_Expression_Impl<Sparse_Row> y(Coefficient(4));
    y.set_space_dimension(3);
    y.set_coefficient(A, Coefficient(5));
    y.set_coefficient(C, Coefficient(7));
    if (lax) {
      x.linear_combine_lax(y, Coefficient(2), Coefficient(3), 0, 2);
    } else {
      x.linear_combine(y, Coefficient(2), Coefficient(3), 0, 2);
    }
    const bool ok = x.OK() && x.space_dimension() == 1 &&
                    x.inhomogeneous_term() == 18 && x.coefficient(A) == 19 &&
                    y.OK() && y.space_dimension() == 3 &&
                    y.inhomogeneous_term() == 4 && y.coefficient(A) == 5 &&
                    y.coefficient(C) == 7;
    nout << "bounded distinct dimensions: lax=" << lax << "; checked=" << ok
         << '\n';
    if (!ok) {
      return false;
    }
  }
  return true;
}

/*!
  \brief Check affine combination aliases retain exact entry-value semantics.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000079
*/
bool
bounded_sparse_intervals() {
  // A bounded merge can finish at the interval's upper bound before either
  // whole row ends. The old post-loop assertions rejected this valid case.
  const Variable A(0);
  const Variable C(2);
  for (int c2 : {1, -1, 3}) {
    for (bool lax : {false, true}) {
      Linear_Expression_Impl<Sparse_Row> x(Coefficient(3));
      x.set_space_dimension(3);
      x.set_coefficient(C, Coefficient(7));
      Linear_Expression_Impl<Sparse_Row> y(Coefficient(4));
      y.set_space_dimension(3);
      y.set_coefficient(A, Coefficient(5));
      y.set_coefficient(C, Coefficient(11));
      if (lax) {
        x.linear_combine_lax(y, Coefficient(2), Coefficient(c2), 0, 2);
      } else {
        x.linear_combine(y, Coefficient(2), Coefficient(c2), 0, 2);
      }
      const bool ok = x.OK() && x.space_dimension() == 3 &&
                      x.inhomogeneous_term() == 6 + 4 * c2 &&
                      x.coefficient(A) == 5 * c2 && x.coefficient(C) == 7 &&
                      y.OK() && y.space_dimension() == 3 &&
                      y.inhomogeneous_term() == 4 && y.coefficient(A) == 5 &&
                      y.coefficient(C) == 11;
      nout << "bounded sparse interval: c2=" << c2 << "; lax=" << lax
           << "; checked=" << ok << '\n';
      if (!ok) {
        return false;
      }
    }
  }
  return true;
}

// Exercise the diagnostic helpers' documented termination behavior directly.
// Each child catches SIGABRT only to avoid core files and desktop crash
// reports; it exits immediately, without invoking library cleanup or
// profile-flush hooks. Fatal child counters therefore need not appear in the
// parent's coverage file.
#if defined(__unix__) || defined(__APPLE__)

/* @verifies PPL-SPEC-000077
   @verifies PPL-SPEC-000078
   @verifies PPL-SPEC-001591 */
void
diagnostic_probe_abort(int) {
  _exit(78);
}

/*!
  \brief Check fatal unreachable and assertion diagnostics in isolated child
    processes.
  \tparam Action Callable type applying the selected operation or independent
    check.
  \param action Callable whose result or exception is observed.
  \param expected Independent expected value or diagnostic result.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001590
*/
template <typename Action>
bool
check_fatal_diagnostic(const Action& action, const std::string& expected) {
  std::array<int, 2> descriptors;
  if (pipe(descriptors.data()) != 0) {
    return false;
  }
  std::cout.flush();
  std::cerr.flush();
  const pid_t child = fork();
  if (child == -1) {
    close(descriptors.at(0));
    close(descriptors.at(1));
    return false;
  }
  if (child == 0) {
    close(descriptors.at(0));
    if (dup2(descriptors.at(1), STDERR_FILENO) == -1 ||
        std::signal(SIGABRT, diagnostic_probe_abort) == SIG_ERR) {
      _exit(91);
    }
    close(descriptors.at(1));
    alarm(5);
    action();
    _exit(93);
  }
  close(descriptors.at(1));
  bool read_ok = true;
  std::string actual;
  for (;;) {
    char next;
    const ssize_t count = read(descriptors.at(0), &next, 1);
    if (count == 1) {
      actual += next;
    } else if (count == 0) {
      break;
    } else if (errno != EINTR) {
      read_ok = false;
      break;
    }
  }
  close(descriptors.at(0));
  int status;
  pid_t waited;
  do {
    waited = waitpid(child, &status, 0);
  } while (waited == -1 && errno == EINTR);
  const bool ok = read_ok && waited == child && WIFEXITED(status) &&
                  WEXITSTATUS(status) == 78 && actual == expected;
  nout << "fatal diagnostic: termination and text checked=" << ok << '\n';
  if (!ok) {
    nout << "expected: " << expected << "actual: " << actual;
  }
  return ok;
}

#endif // defined(__unix__) || defined(__APPLE__)

/*!
  \brief Check fatal unreachable and assertion diagnostics in isolated child
    processes.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001590
*/
bool
unreachable_helper_terminates_without_diagnostic() {
#if defined(__unix__) || defined(__APPLE__)
  return check_fatal_diagnostic(
    [] {
      ppl_unreachable();
    },
    "");
#else
  nout << "fatal diagnostic subprocess requires POSIX.\n";
  return true;
#endif // defined(__unix__) || defined(__APPLE__)
}

/*!
  \brief Check fatal unreachable and assertion diagnostics in isolated child
    processes.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001590
*/
bool
unreachable_message_preserves_source_context() {
#if defined(__unix__) || defined(__APPLE__)
  return check_fatal_diagnostic(
    [] {
      ppl_unreachable_msg("diagnostic-token", "probe-source.cc", 123,
                          "probe_function");
    },
    "probe-source.cc:123: probe_function: Latent fault detected: "
    "diagnostic-token.\n");
#else
  nout << "fatal diagnostic subprocess requires POSIX.\n";
  return true;
#endif // defined(__unix__) || defined(__APPLE__)
}

/*!
  \brief Check fatal unreachable and assertion diagnostics in isolated child
    processes.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-001590
*/
bool
assertion_helper_preserves_expression_and_context() {
#if defined(__unix__) || defined(__APPLE__)
  return check_fatal_diagnostic(
    [] {
      ppl_assertion_failed("x == y", "probe-source.cc", 456,
                           "probe_function");
    },
    "probe-source.cc:456: probe_function: Assertion `x == y' failed.\n");
#else
  nout << "fatal diagnostic subprocess requires POSIX.\n";
  return true;
#endif // defined(__unix__) || defined(__APPLE__)
}

} // namespace

BEGIN_MAIN
DO_TEST(debug_no_alias_contract);
DO_TEST(bounded_different_dimensions);
DO_TEST(bounded_sparse_intervals);
DO_TEST(unreachable_helper_terminates_without_diagnostic);
DO_TEST(unreachable_message_preserves_source_context);
DO_TEST(assertion_helper_preserves_expression_and_context);
END_MAIN

/* Ownership-frontier checks for MIP construction.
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

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl_header.hh"
#include <ranges>
#include "boxallocationfixture.hh"
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <iterator>
#include <limits>
#include <optional>
#if defined(__unix__) || defined(__APPLE__)
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif
using namespace Parma_Polyhedra_Library;

namespace {

/* @verifies PPL-SPEC-001469
   @verifies PPL-SPEC-001470 */
struct Record {
  long sites = 0;
  bool completed = false, valid = false, injected = false;
};

/*!
  \brief Check check process pool cleanup.
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001470
*/
[[maybe_unused]] void
check_process_pool_cleanup() {
  if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
    std::fprintf(stderr,
                 "MIP constructor cleanup retained %zu observed bytes.\n",
                 Box_Allocation::live_bytes());
    std::_Exit(97);
  }
}

/* @verifies PPL-SPEC-001469
   @verifies PPL-SPEC-001470 */
bool
matches(const MIP_Problem& value, bool integer) {
  const Variable x(0), y(1);
  if (!value.OK() || value.space_dimension() != 2) {
    return false;
  }
  C_Polyhedron observed(2), expected(2);
  for (auto& constraint :
       std::ranges::subrange(value.constraints_begin(),
                             value.constraints_end())) {
    observed.add_constraint(constraint);
  }
  expected.add_constraint(2 * x == 1);
  expected.add_constraint(y >= 0);
  expected.add_constraint(y <= 3);
  return observed == expected && value.OK() && value.space_dimension() == 2 &&
         std::distance(value.constraints_begin(), value.constraints_end()) ==
           3 &&
         value.objective_function().is_equal_to(x + y) &&
         value.optimization_mode() == MAXIMIZATION &&
         value.integer_space_dimensions() ==
           (integer ? Variables_Set(x) : Variables_Set());
}

/* @verifies PPL-SPEC-001469
   @verifies PPL-SPEC-001470 */
[[maybe_unused]] Record
operation(unsigned form, bool observe, long position) {
  Record record;
  {
    const Variable x(0), y(1);
    Constraint_System cs;
    cs.insert(2 * x == 1);
    cs.insert(y >= 0);
    cs.insert(y <= 3);
    const MIP_Problem source(2, cs, x + y, MAXIMIZATION);
    const Variables_Set integers(x);
    std::optional<MIP_Problem> result;
    const auto construct = [&] {
      switch (form) {
      case 0:
        result.emplace(2, cs, x + y, MAXIMIZATION);
        break;
      case 1:
        result.emplace(source);
        break;
      case 2:
        result.emplace(2, cs.begin(), cs.end(), x + y, MAXIMIZATION);
        break;
      case 3:
        result.emplace(2, cs.begin(), cs.end(), integers, x + y,
                       MAXIMIZATION);
        break;
      default:
        throw std::logic_error("Unknown MIP constructor form.");
      }
    };
    {
      Box_Allocation::enabled = observe;
      Box_Allocation::fail_after = observe ? position : -1;
      try {
        // All value observers run after disabling injection. The complete
        // constructor remains the only injected operation.
        construct();
        record.completed = true;
      } catch (const std::bad_alloc&) {
      }
      record.injected = observe && Box_Allocation::fail_after < 0;
      if (observe && record.completed && !record.injected) {
        record.sites = position - Box_Allocation::fail_after;
      }
      Box_Allocation::fail_after = -1;
      Box_Allocation::enabled = false;
    }
    record.valid = matches(source, false) && cs.OK() &&
                   (!record.completed || matches(*result, form == 3));
    if (record.valid) {
      result.reset();
      construct();
      record.valid = matches(*result, form == 3) && matches(source, false);
    }
  }
  return record;
}
#if defined(__unix__) || defined(__APPLE__)
/* @verifies PPL-SPEC-001469
   @verifies PPL-SPEC-001470 */
bool
write_record(int fd, const Record& record) {
  const char* p = reinterpret_cast<const char*>(&record);
  std::size_t left = sizeof(record);
  while (left) {
    const auto n = write(fd, p, left);
    if (n < 0) {
      if (errno == EINTR) {
        continue;
      }
      return false;
    }
    p += n;
    left -= std::size_t(n);
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001470
*/
bool
child(const char* executable, unsigned form, long position, Record& record) {
  int pipefd[2];
  if (pipe(pipefd) != 0) {
    return false;
  }
  const pid_t pid = fork();
  if (pid < 0) {
    close(pipefd[0]);
    close(pipefd[1]);
    return false;
  }
  if (pid == 0) {
    close(pipefd[0]);
    char m[16], pos[48], fd[24];
    std::snprintf(m, sizeof(m), "%u", form);
    std::snprintf(pos, sizeof(pos), "%ld", position);
    std::snprintf(fd, sizeof(fd), "%d", pipefd[1]);
    execl(executable, executable, "--child", m, pos, fd,
          static_cast<char*>(nullptr));
    std::_Exit(96);
  }
  close(pipefd[1]);
  char* p = reinterpret_cast<char*>(&record);
  std::size_t left = sizeof(record);
  while (left) {
    const auto n = read(pipefd[0], p, left);
    if (n < 0 && errno == EINTR) {
      continue;
    }
    if (n <= 0) {
      break;
    }
    p += n;
    left -= std::size_t(n);
  }
  close(pipefd[0]);
  int status;
  while (waitpid(pid, &status, 0) < 0) {
    if (errno != EINTR) {
      return false;
    }
  }
  return !left && WIFEXITED(status) && WEXITSTATUS(status) == 0 &&
         record.valid;
}
#endif
// Each fresh child measures one complete constructor. Its source and result
// are destroyed before final library and shared-pool cleanup is inspected.
/*!
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001470
*/
[[maybe_unused]] bool
owned_constructor_failure_frontiers(const char* executable) {
#if defined(__unix__) || defined(__APPLE__)
  const long limit = std::numeric_limits<long>::max();
  for (unsigned form = 0; form != 4; ++form) {
    Record measured;
    if (!child(executable, form, limit, measured) || !measured.completed ||
        measured.injected || measured.sites >= limit) {
      return false;
    }
    std::fprintf(stderr, "constructor%u sites%ld\n", form, measured.sites);
    for (long position = 0; position <= measured.sites; ++position) {
      Record attempt;
      if (!child(executable, form, position, attempt) ||
          (position < measured.sites && !attempt.injected) ||
          (position == measured.sites &&
           (!attempt.completed || attempt.injected))) {
        return false;
      }
    }
  }
  return true;
#else
  (void)executable;
  return false;
#endif
}
} // namespace

/*!
  \brief Run the constructorownership1 contract controls and report their
    outcome.
  \param argc Number of command-line arguments.
  \param argv Command-line argument strings.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-001469
  @verifies PPL-SPEC-001470
*/
int
main(int argc, char** argv) {
#if !defined(__unix__) && !defined(__APPLE__)
  (void)argc;
  (void)argv;
  return 77;
#else
  if (argc == 5) {
    if (std::atexit(check_process_pool_cleanup) != 0) {
      return 2;
    }
    initialize();
    const unsigned form = unsigned(std::strtoul(argv[2], nullptr, 10));
    const long position = std::strtol(argv[3], nullptr, 10);
    const auto record = operation(form, true, position);
    finalize();
    return write_record(int(std::strtol(argv[4], nullptr, 10)), record) &&
               record.valid
             ? 0
             : 3;
  }
  return owned_constructor_failure_frontiers(argv[0]) ? 0 : 1;
#endif
}

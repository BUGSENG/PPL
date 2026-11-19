/* Allocation-failure checks for octagonal foundations.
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
#include "ppl_test.hh"
#include "octagonalshapevalueoracle.hh"
#include "boxallocationfixture.hh"
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <limits>
#if defined(__unix__) || defined(__APPLE__)
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif
namespace {

namespace O = Octagonal_Shape_Value_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
/* @verifies PPL-SPEC-001146
   @verifies PPL-SPEC-001147
   @verifies PPL-SPEC-001148
   @verifies PPL-SPEC-001149
   @verifies PPL-SPEC-001151
   @verifies PPL-SPEC-001152
   @verifies PPL-SPEC-001154
   @verifies PPL-SPEC-001155
   @verifies PPL-SPEC-001160 */
using B = Octagonal_Shape<mpq_class>;

/*!
  @verifies PPL-SPEC-001160
*/
struct Record {
  long sites;
  bool completed, valid, injected;
  std::size_t retained;
  long long microseconds;
};

/*!
  \brief Check check process pool cleanup.
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001147
  @verifies PPL-SPEC-001148
  @verifies PPL-SPEC-001149
  @verifies PPL-SPEC-001151
  @verifies PPL-SPEC-001152
  @verifies PPL-SPEC-001154
  @verifies PPL-SPEC-001155
  @verifies PPL-SPEC-001160
*/
[[maybe_unused]] void
check_process_pool_cleanup() {
  if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
    std::fputs("Octagonal process cleanup retained observed ownership.\n",
               stderr);
    std::_Exit(97);
  }
}

/* @verifies PPL-SPEC-001146
   @verifies PPL-SPEC-001147
   @verifies PPL-SPEC-001148
   @verifies PPL-SPEC-001149
   @verifies PPL-SPEC-001151
   @verifies PPL-SPEC-001152
   @verifies PPL-SPEC-001154
   @verifies PPL-SPEC-001155
   @verifies PPL-SPEC-001160 */
[[maybe_unused]] Record
operation(unsigned form, bool observe, long position) {
  const unsigned n = form == 4 || form == 9 ? 2 : 1;
  std::vector<O::Linear> rows{{std::vector<int>(n), -1, 0}};
  rows[0].a[0] = 2;
  if (n == 2) {
    rows.push_back({{0, 1}, 0, 0});
  }
  const auto expected = O::V::halfspaces(n, rows);
  const auto cs = O::constraints(n, rows);
  Congruence_System cgs;
  cgs.set_space_dimension(n);
  for (const auto& row : rows) {
    cgs.insert(O::congruence(row, 0));
  }
  const auto cs_before = C::record(cs), cgs_before = C::record(cgs);
  Record record{};
  {
    const B source(cs);
    const Octagonal_Shape<mpz_class> integral(cs);
    B receiver(n + 1, UNIVERSE);
    std::optional<B> result;
    std::optional<Constraint_System> exported;
    std::optional<Congruence_System> equalities;
    bool empty_result = true;
    const auto start = std::chrono::steady_clock::now();
    {
      std::optional<Box_Allocation::Observe> observation;
      if (observe) {
        observation.emplace();
      }
      Box_Allocation::fail_after = observe ? position : -1;
      try {
        switch (form) {
        case 0:
          result.emplace(3, UNIVERSE);
          break;
        case 1:
          result.emplace(cs);
          break;
        case 2:
          result.emplace(cgs);
          break;
        case 3:
          result.emplace(source);
          break;
        case 4:
          result.emplace(integral);
          break;
        case 5:
          receiver = source;
          break;
        case 6:
          exported.emplace(source.constraints());
          break;
        case 7:
          exported.emplace(source.minimized_constraints());
          break;
        case 8:
          equalities.emplace(source.congruences());
          break;
        case 9:
          empty_result = source.is_empty();
          break;
        default:
          throw std::logic_error("Unknown octagonal allocation form.");
        }
        record.completed = true;
      } catch (const std::bad_alloc&) {
      }
      record.injected = observe && Box_Allocation::fail_after < 0;
      if (observe && record.completed && !record.injected) {
        record.sites = position - Box_Allocation::fail_after;
      }
      Box_Allocation::fail_after = -1;
    }
    record.microseconds =
      std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now() - start)
        .count();
    record.valid = source.OK() && integral.OK() &&
                   O::matches(source, n, expected) &&
                   O::matches(integral, n, expected) &&
                   C::record(cs) == cs_before && C::record(cgs) == cgs_before;
    if (record.completed) {
      if (result) {
        record.valid &= O::matches(*result, form == 0 ? 3 : n,
                                   form == 0 ? O::Halfspaces{} : expected);
      }
      if (form == 5) {
        record.valid &= O::matches(receiver, n, expected);
      }
      if (exported) {
        record.valid &= O::same(n, C::observe(*exported), expected);
      }
      if (equalities) {
        record.valid &= O::matches(B(*equalities), n, expected);
      }
      if (form == 9) {
        record.valid &= !empty_result;
      }
    }
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}
#if defined(__unix__) || defined(__APPLE__)
/* @verifies PPL-SPEC-001146
   @verifies PPL-SPEC-001147
   @verifies PPL-SPEC-001148
   @verifies PPL-SPEC-001149
   @verifies PPL-SPEC-001151
   @verifies PPL-SPEC-001152
   @verifies PPL-SPEC-001154
   @verifies PPL-SPEC-001155
   @verifies PPL-SPEC-001160 */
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
  @verifies PPL-SPEC-001160
*/
bool
child(const char* executable, unsigned family, unsigned form, bool warm,
      long position, Record& record) {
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
    char f[16], m[16], w[16], pos[48], fd[24];
    std::snprintf(f, sizeof(f), "%u", family);
    std::snprintf(m, sizeof(m), "%u", form);
    std::snprintf(w, sizeof(w), "%u", unsigned(warm));
    std::snprintf(pos, sizeof(pos), "%ld", position);
    std::snprintf(fd, sizeof(fd), "%d", pipefd[1]);
    execl(executable, executable, "--child", f, m, w, pos, fd,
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
/* @verifies PPL-SPEC-001160 */
[[maybe_unused]] Record
witness_operation(unsigned form, bool observe, long position) {
  const unsigned n = form == 0 ? 1 : 2;
  std::vector<O::Linear> rows{{std::vector<int>(n), -1, 0}};
  rows[0].a[0] = 2;
  if (n == 2) {
    rows.push_back({{0, 1}, 0, 0});
  }
  const auto expected = O::V::halfspaces(n, rows);
  const auto cs = O::constraints(n, rows);
  const B source(cs);
  if (source.is_empty()) {
    throw std::logic_error("Unexpected empty optimizing source.");
  }
  Linear_Expression objective{Variable(0)};
  if (n == 2) {
    objective += Variable(1);
  }
  const Linear_Expression saved_objective(objective);
  Coefficient numerator(17), denominator(19);
  bool attained = false, found = false;
  Generator witness = point();
  Record record{};
  const auto start = std::chrono::steady_clock::now();
  {
    std::optional<Box_Allocation::Observe> observation;
    if (observe) {
      observation.emplace();
    }
    Box_Allocation::fail_after = observe ? position : -1;
    try {
      found =
        source.maximize(objective, numerator, denominator, attained, witness);
      record.completed = true;
    } catch (const std::bad_alloc&) {
    }
    record.injected = observe && Box_Allocation::fail_after < 0;
    if (observe && record.completed && !record.injected) {
      record.sites = position - Box_Allocation::fail_after;
    }
    Box_Allocation::fail_after = -1;
  }
  record.microseconds = std::chrono::duration_cast<std::chrono::microseconds>(
                          std::chrono::steady_clock::now() - start)
                          .count();
  record.valid = source.OK() && O::matches(source, n, expected) &&
                 objective.is_equal_to(saved_objective);
  if (record.completed) {
    record.valid = record.valid && found && attained && denominator > 0 &&
                   O::rational(numerator, denominator) == mpq_class(1, 2) &&
                   witness.is_point() && witness.space_dimension() == n;
    if (record.valid) {
      for (unsigned i = 0; i < n; ++i) {
        record.valid =
          record.valid &&
          O::rational(witness.coefficient(Variable(i)), witness.divisor()) ==
            (i == 0 ? mpq_class(1, 2) : mpq_class(0));
      }
    }
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}

/*! @verifies PPL-SPEC-001160 Checks measured optimizing-witness allocation
    frontiers, exact singleton coordinates and values on completion, source
    preservation and owned-resource cleanup after shared pools are destroyed.
 */
[[maybe_unused]] bool
optimizing_witness_constructor_failure_frontiers(const char* executable) {
#if defined(__unix__) || defined(__APPLE__)
  const long limit = std::numeric_limits<long>::max();
  for (unsigned form = 0; form != 2; ++form) {
    for (bool warm : {false, true}) {
      Record measured{};
      if (!child(executable, 1, form, warm, limit, measured) ||
          !measured.completed || measured.injected ||
          measured.sites >= limit) {
        return false;
      }
      std::fprintf(stderr, "witness%u warm%u sites%ld\n", form,
                   unsigned(warm), measured.sites);
      for (long position = 0; position <= measured.sites; ++position) {
        Record attempt{};
        if (!child(executable, 1, form, warm, position, attempt) ||
            (position < measured.sites && !attempt.injected) ||
            (position == measured.sites &&
             (!attempt.completed || attempt.injected))) {
          return false;
        }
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

/*! @verifies PPL-SPEC-001146
    @verifies PPL-SPEC-001147
    @verifies PPL-SPEC-001148
    @verifies PPL-SPEC-001149
    @verifies PPL-SPEC-001151
    @verifies PPL-SPEC-001152
    @verifies PPL-SPEC-001154
 Checks complete observed C++ allocation frontiers,
   surviving source denotations and cache-aware process cleanup. */
int
main(int argc, char** argv) {
#if !defined(__unix__) && !defined(__APPLE__)
  (void)argc;
  (void)argv;
  return 77;
#else
  if (argc == 7) {
    if (std::atexit(check_process_pool_cleanup) != 0) {
      return 2;
    }
    initialize();
    const unsigned family = unsigned(std::strtoul(argv[2], nullptr, 10));
    const auto selected_operation = [family](unsigned form, bool observe,
                                             long position) {
      return family == 1 ? witness_operation(form, observe, position)
                         : operation(form, observe, position);
    };
    const unsigned form = unsigned(std::strtoul(argv[3], nullptr, 10));
    const bool warm = std::strtoul(argv[4], nullptr, 10) != 0;
    const long position = std::strtol(argv[5], nullptr, 10);
    if (warm) {
      const auto prior = selected_operation(form, false, 0);
      if (!prior.valid || !prior.completed) {
        return 6;
      }
    }
    const auto record = selected_operation(form, true, position);
    finalize();
    const int fd = int(std::strtol(argv[6], nullptr, 10));
    return write_record(fd, record) && record.valid ? 0 : 3;
  }
  const bool measure_only = argc == 2 && std::string(argv[1]) == "--measure";
  const long limit = 1L << 28;
  for (unsigned form = 0; form < 10; ++form) {
    for (bool warm : {false, true}) {
      Record measured{};
      if (!child(argv[0], 0, form, warm, limit, measured) ||
          !measured.completed || measured.injected ||
          measured.sites >= limit) {
        return 4;
      }
      std::fprintf(stderr,
                   "form%u warm%u sites%ld retained%zu microseconds%lld\n",
                   form, unsigned(warm), measured.sites, measured.retained,
                   measured.microseconds);
      if (measure_only) {
        continue;
      }
      for (long position = 0; position <= measured.sites; ++position) {
        Record trial{};
        if (!child(argv[0], 0, form, warm, position, trial) ||
            (position == measured.sites &&
             (!trial.completed || trial.injected)) ||
            (position < measured.sites && !trial.injected)) {
          return 5;
        }
      }
    }
  }
  if (!optimizing_witness_constructor_failure_frontiers(argv[0])) {
    return 7;
  }
  return 0;
#endif
}

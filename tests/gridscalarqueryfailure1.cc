/* gridscalarqueryfailure1.cc checks for grid scalar queries.
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */

#define PPL_NO_AUTOMATIC_INITIALIZATION
#include "ppl_test.hh"
#include "gridvalueoracle.hh"
#include "boxallocationfixture.hh"
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <optional>
#if defined(__unix__) || defined(__APPLE__)
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif
namespace {

namespace O = Grid_Value_Oracle;

/* @verifies PPL-SPEC-001265
   @verifies PPL-SPEC-001266
   @verifies PPL-SPEC-001267
   @verifies PPL-SPEC-001268
   @verifies PPL-SPEC-001269
   @verifies PPL-SPEC-001270 */
struct Record {
  long sites;
  bool completed, valid, injected;
  std::size_t retained;
  long long microseconds;
};

/*!
  \brief Check check process pool cleanup.
  @verifies PPL-SPEC-001265
  @verifies PPL-SPEC-001266
  @verifies PPL-SPEC-001267
  @verifies PPL-SPEC-001268
  @verifies PPL-SPEC-001269
  @verifies PPL-SPEC-001270
*/
[[maybe_unused]] void
check_process_pool_cleanup() {
  if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
    std::fputs(
      "Grid scalar query process cleanup retained observed ownership.\n",
      stderr);
    std::_Exit(97);
  }
}

/* @verifies PPL-SPEC-001265
   @verifies PPL-SPEC-001266
   @verifies PPL-SPEC-001267
   @verifies PPL-SPEC-001268
   @verifies PPL-SPEC-001269
   @verifies PPL-SPEC-001270 */
[[maybe_unused]] Record
operation(unsigned form, bool observe, long position) {
  Record record{};
  {
    const Variable x(0), y(1);
    const unsigned query = form % 7;
    Congruence_System rows;
    rows.set_space_dimension(2);
    rows.insert((2 * x == 1) / 0);
    rows.insert((y %= 1) / 3);
    const Grid source = [&rows, form] {
      if (form < 7) {
        return Grid(rows);
      }
      const Grid row_grid(rows);
      return Grid(row_grid.grid_generators());
    }();
    const Linear_Expression expr = query == 6 ? x + y : x;
    const auto old_expr = O::record(expr), old_rows = O::record(rows);
    Coefficient n = 17, d = 19, vn = 23, vd = 29;
    bool attained = false;
    Generator witness = ray(y);
    bool answer = false, correct = false;
    const auto start = std::chrono::steady_clock::now();
    {
      std::optional<Box_Allocation::Observe> observation;
      if (observe) {
        observation.emplace();
      }
      Box_Allocation::fail_after = observe ? position : -1;
      try {
        switch (query) {
        case 0:
          answer = source.bounds_from_above(expr);
          break;
        case 1:
          answer = source.bounds_from_below(expr);
          break;
        case 2:
          answer = source.maximize(expr, n, d, attained);
          break;
        case 3:
          answer = source.minimize(expr, n, d, attained);
          break;
        case 4:
          answer = source.maximize(expr, n, d, attained, witness);
          break;
        case 5:
          answer = source.minimize(expr, n, d, attained, witness);
          break;
        case 6:
          answer = source.frequency(expr, n, d, vn, vd);
          break;
        }
        correct =
          answer &&
          (query < 2 || (query < 6 ? n == 1 && d == 2 && attained
                                   : n == 3 && d == 1 &&
                                       (vn == 3 || vn == -3) && vd == 2));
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
    record.valid = (!record.completed || correct) &&
                   O::record(expr) == old_expr && O::record(rows) == old_rows;
    // On an exceptional path the receiver is only destroyed; successful
    // queries preserve its set.
    if (record.completed) {
      record.valid = record.valid && source.OK() && source == Grid(rows);
      if (query == 4 || query == 5) {
        record.valid =
          record.valid && witness.is_point() &&
          source.relation_with(witness) == Poly_Gen_Relation::subsumes();
      }
    }
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}
#if defined(__unix__) || defined(__APPLE__)
/* @verifies PPL-SPEC-001265
   @verifies PPL-SPEC-001266
   @verifies PPL-SPEC-001267
   @verifies PPL-SPEC-001268
   @verifies PPL-SPEC-001269
   @verifies PPL-SPEC-001270 */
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

/* @verifies PPL-SPEC-001265
   @verifies PPL-SPEC-001266
   @verifies PPL-SPEC-001267
   @verifies PPL-SPEC-001268
   @verifies PPL-SPEC-001269
   @verifies PPL-SPEC-001270 */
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
} // namespace

/*!
 * @verifies PPL-SPEC-001265
 * @verifies PPL-SPEC-001266
 * @verifies PPL-SPEC-001267
 * @verifies PPL-SPEC-001268
 * @verifies PPL-SPEC-001269
 * @verifies PPL-SPEC-001270
 */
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
    (void)family;
    const unsigned form = unsigned(std::strtoul(argv[3], nullptr, 10));
    const bool warm = std::strtoul(argv[4], nullptr, 10) != 0;
    const long position = std::strtol(argv[5], nullptr, 10);
    if (warm) {
      const auto prior = operation(form, false, 0);
      if (!prior.valid || !prior.completed) {
        return 6;
      }
    }
    const auto record = operation(form, true, position);
    finalize();
    const int fd = int(std::strtol(argv[6], nullptr, 10));
    return write_record(fd, record) && record.valid ? 0 : 3;
  }
  const bool measure_only = argc == 2 && std::string(argv[1]) == "--measure";
  const long limit = 1L << 28;
  for (unsigned form = 0; form < 14; ++form) {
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
  return 0;
#endif
}

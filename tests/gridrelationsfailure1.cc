/* gridrelationsfailure1.cc checks for grid comparisons and relations.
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

/* @verifies PPL-SPEC-001251
   @verifies PPL-SPEC-001252
   @verifies PPL-SPEC-001253
   @verifies PPL-SPEC-001254
   @verifies PPL-SPEC-001255
   @verifies PPL-SPEC-001256
   @verifies PPL-SPEC-001257
   @verifies PPL-SPEC-001258
   @verifies PPL-SPEC-001259 */
struct Record {
  long sites;
  bool completed, valid, injected;
  std::size_t retained;
  long long microseconds;
};

/*!
  \brief Check check process pool cleanup.
  @verifies PPL-SPEC-001251
  @verifies PPL-SPEC-001252
  @verifies PPL-SPEC-001253
  @verifies PPL-SPEC-001254
  @verifies PPL-SPEC-001255
  @verifies PPL-SPEC-001256
  @verifies PPL-SPEC-001257
  @verifies PPL-SPEC-001258
  @verifies PPL-SPEC-001259
*/
[[maybe_unused]] void
check_process_pool_cleanup() {
  if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
    std::fputs("Grid relation process cleanup retained observed ownership.\n",
               stderr);
    std::_Exit(97);
  }
}

/* @verifies PPL-SPEC-001251
   @verifies PPL-SPEC-001252
   @verifies PPL-SPEC-001253
   @verifies PPL-SPEC-001254
   @verifies PPL-SPEC-001255
   @verifies PPL-SPEC-001256
   @verifies PPL-SPEC-001257
   @verifies PPL-SPEC-001258
   @verifies PPL-SPEC-001259 */
[[maybe_unused]] Record
operation(unsigned form, bool observe, long position) {
  const auto model = O::models()[7];
  Record record{};
  {
    auto cgs = O::congruences(model);
    auto gs = O::generators(model);
    const Variable x(0), y(1);
    const Grid source = form % 2 ? Grid(gs) : Grid(cgs);
    Congruence_System other_rows;
    other_rows.set_space_dimension(2);
    other_rows.insert((2 * x %= 3) / 4);
    const Grid other(other_rows);
    Congruence_System inconsistent;
    inconsistent.set_space_dimension(2);
    inconsistent.insert((x %= 0) / 2);
    inconsistent.insert((x %= 1) / 2);
    const Grid cold(inconsistent);
    const Congruence congruence = (2 * x %= 1) / 3;
    const Constraint constraint = x - y > 1;
    const Grid_Generator gg = form == 14 ? grid_point(x) : parameter(2 * x);
    const Generator pg = ray(y);
    const auto saved_cgs = O::record(cgs), saved_gs = O::record(gs);
    const auto saved_congruence = O::record(congruence),
               saved_constraint = O::record(constraint);
    const auto saved_gg = O::record(gg), saved_pg = O::record(pg);
    bool answer = false, correct = false;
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
        case 1:
          answer = source == other;
          break;
        case 2:
        case 3:
          answer = source.contains(other);
          break;
        case 4:
        case 5:
          answer = source.strictly_contains(other);
          break;
        case 6:
        case 7:
          answer = source.is_disjoint_from(other);
          break;
        case 8:
        case 9:
          answer = source.relation_with(congruence) ==
                   Poly_Con_Relation::strictly_intersects();
          break;
        case 10:
        case 11:
          answer = source.relation_with(constraint) ==
                   Poly_Con_Relation::strictly_intersects();
          break;
        case 12:
        case 13:
        case 14:
          answer = source.relation_with(gg) == Poly_Gen_Relation::subsumes();
          break;
        case 15:
          answer = source.relation_with(pg) == Poly_Gen_Relation::subsumes();
          break;
        case 16:
          answer =
            cold.relation_with(parameter(y)) == Poly_Gen_Relation::nothing();
          break;
        case 17:
          answer = cold.relation_with(pg) == Poly_Gen_Relation::nothing();
          break;
        }
        correct = answer == ((form >= 6 && form <= 13) || form >= 15);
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
    // Failed operations promise destruction safety, not queryable rollback.
    record.valid = (!record.completed || correct) &&
                   O::record(cgs) == saved_cgs && O::record(gs) == saved_gs &&
                   O::record(congruence) == saved_congruence &&
                   O::record(constraint) == saved_constraint &&
                   O::record(gg) == saved_gg && O::record(pg) == saved_pg;
    // A receiver affected by allocation failure is used only for destruction.
    if (record.completed) {
      record.valid = record.valid && source.OK() && other.OK() && cold.OK() &&
                     source == Grid(cgs) && other == Grid(other_rows) &&
                     cold.is_empty();
    }
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}
#if defined(__unix__) || defined(__APPLE__)
/* @verifies PPL-SPEC-001251
   @verifies PPL-SPEC-001252
   @verifies PPL-SPEC-001253
   @verifies PPL-SPEC-001254
   @verifies PPL-SPEC-001255
   @verifies PPL-SPEC-001256
   @verifies PPL-SPEC-001257
   @verifies PPL-SPEC-001258
   @verifies PPL-SPEC-001259 */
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

/* @verifies PPL-SPEC-001251
   @verifies PPL-SPEC-001252
   @verifies PPL-SPEC-001253
   @verifies PPL-SPEC-001254
   @verifies PPL-SPEC-001255
   @verifies PPL-SPEC-001256
   @verifies PPL-SPEC-001257
   @verifies PPL-SPEC-001258
   @verifies PPL-SPEC-001259 */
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
 * @verifies PPL-SPEC-001251
 * @verifies PPL-SPEC-001253
 * @verifies PPL-SPEC-001254
 * @verifies PPL-SPEC-001255
 * @verifies PPL-SPEC-001256
 * @verifies PPL-SPEC-001257
 * @verifies PPL-SPEC-001258
 * @verifies PPL-SPEC-001259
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
  for (unsigned form = 0; form < 18; ++form) {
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

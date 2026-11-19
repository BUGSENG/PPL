/* gridpersistencefailure1.cc checks for rational-grid text and ownership.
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
#include "gridpersistenceoracle.hh"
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

/* @verifies PPL-SPEC-001260
   @verifies PPL-SPEC-001261
   @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001263
   @verifies PPL-SPEC-001264 */
struct Record {
  long sites;
  bool completed, valid, injected;
  std::size_t retained;
  long long microseconds;
};

/*!
  \brief Check check process pool cleanup.
  @verifies PPL-SPEC-001260
  @verifies PPL-SPEC-001261
  @verifies PPL-SPEC-001262
  @verifies PPL-SPEC-001263
  @verifies PPL-SPEC-001264
*/
[[maybe_unused]] void
check_process_pool_cleanup() {
  if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
    std::fputs(
      "Grid persistence process cleanup retained observed ownership.\n",
      stderr);
    std::_Exit(97);
  }
}

/* @verifies PPL-SPEC-001260
   @verifies PPL-SPEC-001261
   @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001263
   @verifies PPL-SPEC-001264 */
[[maybe_unused]] Record
operation(unsigned form, bool observe, long position) {
  const auto model = O::models()[7];
  Record record{};
  {
    const Variable x(0), y(1);
    const Grid source =
      form % 2 ? Grid(O::generators(model)) : Grid(O::congruences(model));
    if (form == 2 || form == 8) {
      source.minimized_grid_generators();
    }
    std::string data = Grid_Persistence_Oracle::dump(source);
    if (form == 3) {
      data = Grid_Persistence_Oracle::dump(Grid(2, EMPTY));
    }
    if (form == 4) {
      data = Grid_Persistence_Oracle::dump(Grid());
    }
    if (form == 5) {
      data = Grid_Persistence_Oracle::invalid_records()[2].second;
    }
    const auto saved = Grid_Persistence_Oracle::dump(source);
    Grid target(1, EMPTY);
    std::istringstream input(data);
    std::ostringstream output;
    input.exceptions(std::ios::badbit);
    bool correct = false, accepted = false;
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
        case 2:
        case 3:
        case 4:
        case 5:
          accepted = target.ascii_load(input);
          correct = accepted == (form != 5);
          break;
        case 6:
          source.ascii_dump(output);
          correct = output.fail() || !output.str().empty();
          break;
        case 7:
          IO_Operators::operator<<(output, source);
          correct = output.fail() || !output.str().empty();
          break;
        case 8:
          correct = source.OK();
          break;
        case 9:
          correct = source.total_memory_in_bytes() ==
                    sizeof(Grid) + source.external_memory_in_bytes();
          break;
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
    // Failed operations promise destruction safety, not queryable rollback.
    record.valid =
      (!record.completed || correct) &&
      (form == 7 || Grid_Persistence_Oracle::dump(source) == saved);
    if (record.completed && form == 7) {
      record.valid = record.valid && O::classify(source, model);
    }
    if (record.completed && accepted) {
      record.valid = record.valid && target.OK();
    }
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}
#if defined(__unix__) || defined(__APPLE__)
/* @verifies PPL-SPEC-001260
   @verifies PPL-SPEC-001261
   @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001263
   @verifies PPL-SPEC-001264 */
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

/* @verifies PPL-SPEC-001260
   @verifies PPL-SPEC-001261
   @verifies PPL-SPEC-001262
   @verifies PPL-SPEC-001263
   @verifies PPL-SPEC-001264 */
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
 * @verifies PPL-SPEC-001260
 * @verifies PPL-SPEC-001261
 * @verifies PPL-SPEC-001262
 * @verifies PPL-SPEC-001263
 * @verifies PPL-SPEC-001264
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
  return 0;
#endif
}

/* gridinsertionfailure1.cc checks for bulk grid generator insertion.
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

/* @verifies PPL-SPEC-001271
   @verifies PPL-SPEC-001272
   @verifies PPL-SPEC-001273 */
struct Record {
  long sites;
  bool completed, valid, injected;
  std::size_t retained;
  long long microseconds;
};

/*!
  \brief Check check process pool cleanup.
  @verifies PPL-SPEC-001271
  @verifies PPL-SPEC-001272
  @verifies PPL-SPEC-001273
*/
[[maybe_unused]] void
check_process_pool_cleanup() {
  if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
    std::fputs(
      "Grid insertion process cleanup retained observed ownership.\n",
      stderr);
    std::_Exit(97);
  }
}

/* @verifies PPL-SPEC-001273 */
[[maybe_unused]] Record
single_operation(unsigned form, bool observe, long position) {
  Record record{};
  {
    const Variable x(0), y(1);
    const bool borrowed = form >= 3 && form < 6;
    const unsigned kind = form % 3;
    Grid_Generator_System rows;
    rows.insert(grid_point(x + 3 * y, 2));
    rows.insert(parameter(3 * x, 2));
    rows.insert(grid_line(y));
    Congruence_System inconsistent;
    inconsistent.set_space_dimension(2);
    inconsistent.insert((x %= 0) / 2);
    inconsistent.insert((x %= 1) / 2);
    Grid source = form == 6   ? Grid(inconsistent)
                  : form == 7 ? Grid(2, EMPTY)
                              : Grid(rows);
    const Grid_Generator supplied = form >= 6   ? grid_point(x + 3 * y, 2)
                                    : kind == 0 ? grid_point(3 * x + 2 * y, 3)
                                    : kind == 1 ? parameter(x, 2)
                                                : grid_line(x);
    const auto saved = O::record(supplied), saved_rows = O::record(rows);
    const Grid_Generator* argument = &supplied;
    if (borrowed) {
      const auto& gs = source.grid_generators();
      auto i = gs.begin();
      while (!(kind == 0   ? i->is_point()
               : kind == 1 ? i->is_parameter()
                           : i->is_line())) {
        ++i;
      }
      argument = &*i;
    }
    Congruence_System expected;
    expected.set_space_dimension(2);
    if (form >= 6) {
      expected.insert((2 * x == 1) / 0);
      expected.insert((2 * y == 3) / 0);
    } else if (borrowed) {
      expected.insert((2 * x %= 1) / 3);
    } else if (kind < 2) {
      expected.insert((2 * x %= 0) / 1);
    }
    const auto start = std::chrono::steady_clock::now();
    {
      std::optional<Box_Allocation::Observe> observation;
      if (observe) {
        observation.emplace();
      }
      Box_Allocation::fail_after = observe ? position : -1;
      try {
        source.add_grid_generator(*argument);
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
    record.valid =
      O::record(supplied) == saved && O::record(rows) == saved_rows;
    if (record.completed) {
      record.valid = record.valid && source.OK() && source == Grid(expected);
    }
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}

/* @verifies PPL-SPEC-001271
   @verifies PPL-SPEC-001272 */
[[maybe_unused]] Record
origin_operation(unsigned form, bool observe, long position) {
  Record record{};
  {
    const Variable x(0), y(1);
    Coefficient divisor = 2;
#if PPL_GMP_INTEGERS
    if (form % 2) {
      for (unsigned i = 0; i < 129; ++i) {
        divisor *= 2;
      }
    }
#endif
    Grid source(Grid_Generator_System(grid_point(x + 0 * y, divisor)));
    Grid_Generator_System origin(grid_point());
    const auto saved = O::record(origin);
    const bool recycled = form >= 2;
    Congruence_System expected;
    expected.set_space_dimension(2);
    expected.insert((divisor* x %= 0) / 1);
    expected.insert((y == 0) / 0);
    const auto start = std::chrono::steady_clock::now();
    {
      std::optional<Box_Allocation::Observe> observation;
      if (observe) {
        observation.emplace();
      }
      Box_Allocation::fail_after = observe ? position : -1;
      try {
        if (recycled) {
          source.add_recycled_grid_generators(origin);
        } else {
          source.add_grid_generators(origin);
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
    record.valid = recycled || O::record(origin) == saved;
    if (record.completed) {
      record.valid = record.valid && source.OK() && source == Grid(expected);
    }
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}

/* @verifies PPL-SPEC-001271
   @verifies PPL-SPEC-001272
   @verifies PPL-SPEC-001273 */
[[maybe_unused]] Record
operation(unsigned form, bool observe, long position) {
  if (form >= 20) {
    return origin_operation(form - 20, observe, position);
  }
  if (form >= 12) {
    return single_operation(form - 12, observe, position);
  }
  Record record{};
  {
    const Variable x(0), y(1);
    const unsigned kind = form % 6;
    const bool recycled = form >= 6;
    Congruence_System rows;
    rows.set_space_dimension(2);
    if (kind == 2) {
      rows.insert((x %= 0) / 2);
      rows.insert((x %= 1) / 2);
    } else {
      rows.insert((2 * x == 1) / 0);
      rows.insert((y %= 1) / 3);
    }
    Grid source = [&rows, kind] {
      if (kind == 1) {
        const Grid row_grid(rows);
        return Grid(row_grid.grid_generators());
      }
      return kind == 3 ? Grid(2, EMPTY) : Grid(rows);
    }();
    Grid_Generator_System input;
    if (kind < 4) {
      input.insert(grid_point(3 * x + 2 * y, 3));
      input.insert(parameter(x, 2));
    }
    if (kind < 5) {
      input.insert(grid_line(y));
    }
    const auto old_input = O::record(input), old_rows = O::record(rows);
    Congruence_System expected;
    expected.set_space_dimension(2);
    if (kind < 4) {
      expected.insert((2 * x %= 0) / 1);
    } else if (kind == 4) {
      expected.insert((2 * x == 1) / 0);
    } else {
      expected = rows;
    }
    const auto start = std::chrono::steady_clock::now();
    {
      std::optional<Box_Allocation::Observe> observation;
      if (observe) {
        observation.emplace();
      }
      Box_Allocation::fail_after = observe ? position : -1;
      try {
        if (recycled) {
          source.add_recycled_grid_generators(input);
        } else {
          source.add_grid_generators(input);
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
    record.valid = O::record(rows) == old_rows &&
                   (recycled || O::record(input) == old_input);
    // Exceptional receivers and recycled inputs are used only for
    // destruction.
    if (record.completed) {
      record.valid = record.valid && source.OK() && source == Grid(expected);
    }
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}
#if defined(__unix__) || defined(__APPLE__)
/* @verifies PPL-SPEC-001271
   @verifies PPL-SPEC-001272
   @verifies PPL-SPEC-001273 */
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

/* @verifies PPL-SPEC-001271
   @verifies PPL-SPEC-001272
   @verifies PPL-SPEC-001273 */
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

/*! @verifies PPL-SPEC-001271
 * @verifies PPL-SPEC-001272
 * @verifies PPL-SPEC-001273 */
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
  for (unsigned form = 0; form < 24; ++form) {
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

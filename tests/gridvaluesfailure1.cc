/* Allocation-failure checks for rational-grid foundations.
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
#include <utility>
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

/* @verifies PPL-SPEC-001242
   @verifies PPL-SPEC-001243
   @verifies PPL-SPEC-001244
   @verifies PPL-SPEC-001245
   @verifies PPL-SPEC-001246
   @verifies PPL-SPEC-001247
   @verifies PPL-SPEC-001250 */
struct Record {
  long sites;
  bool completed, valid, injected;
  std::size_t retained;
  long long microseconds;
};

/*!
  \brief Check check process pool cleanup.
  @verifies PPL-SPEC-001242
  @verifies PPL-SPEC-001243
  @verifies PPL-SPEC-001244
  @verifies PPL-SPEC-001245
  @verifies PPL-SPEC-001246
  @verifies PPL-SPEC-001247
  @verifies PPL-SPEC-001250
*/
[[maybe_unused]] void
check_process_pool_cleanup() {
  if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
    std::fputs("Grid process cleanup retained observed ownership.\n", stderr);
    std::_Exit(97);
  }
}

/* @verifies PPL-SPEC-001242
   @verifies PPL-SPEC-001243
   @verifies PPL-SPEC-001244
   @verifies PPL-SPEC-001245
   @verifies PPL-SPEC-001246
   @verifies PPL-SPEC-001247
   @verifies PPL-SPEC-001250 */
[[maybe_unused]] Record
operation(unsigned form, bool observe, long position) {
  const auto model = O::models()[7];
  Record record{};
  {
    auto cgs = O::congruences(model);
    auto gs = O::generators(model);
    Constraint_System cs;
    cs.insert(2 * Variable(0) - Variable(1) == 1);
    if (form >= 16) {
      cs.insert(Variable(0) + 2 * Variable(1) == 3);
      const NNC_Polyhedron ph(cs);
      cs = Constraint_System(ph.constraints(), form == 16 ? DENSE : SPARSE);
    }
    Grid source =
      form == 9 || form == 12 || form == 15 ? Grid(gs) : Grid(cgs);
    const auto saved_cgs = O::record(cgs), saved_gs = O::record(gs),
               saved_cs = O::record(cs);
    const Grid empty_source(2, EMPTY);
    Grid receiver(4, UNIVERSE);
    std::optional<Grid> result;
    std::optional<Congruence_System> rows;
    std::optional<Grid_Generator_System> points;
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
          result.emplace(static_cast<const Congruence_System&>(cgs));
          break;
        case 2:
          result.emplace(std::move(cgs));
          break;
        case 3:
          result.emplace(static_cast<const Grid_Generator_System&>(gs));
          break;
        case 4:
          result.emplace(std::move(gs));
          break;
        case 5:
          result.emplace(static_cast<const Constraint_System&>(cs));
          break;
        case 6:
        case 16:
        case 17:
          result.emplace(std::move(cs));
          break;
        case 7:
          result.emplace(source);
          break;
        case 8:
          receiver = source;
          break;
        case 9:
          rows.emplace(source.congruences());
          break;
        case 10:
          rows.emplace(source.minimized_congruences());
          break;
        case 11:
          points.emplace(source.grid_generators());
          break;
        case 12:
          points.emplace(source.minimized_grid_generators());
          break;
        case 14:
          result.emplace(empty_source);
          break;
        case 15:
          result.emplace(source);
          break;
        case 13:
          source.m_swap(receiver);
          swap(source, receiver);
          source.m_swap(source);
          swap(source, source);
          break;
        default:
          throw std::logic_error("Unknown grid allocation form.");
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
    record.valid = (form == 2 || O::record(cgs) == saved_cgs) &&
                   (form == 4 || O::record(gs) == saved_gs) &&
                   (form == 6 || form >= 16 || O::record(cs) == saved_cs);
    if (record.completed) {
      if (form == 0) {
        record.valid =
          result->space_dimension() == 3 && result->is_universe();
      } else if (form >= 16) {
        Grid_Generator_System expected;
        expected.insert(grid_point(Variable(0) + Variable(1)));
        record.valid &= result->space_dimension() == 2
                        && result->OK() && *result == Grid(expected);
      } else if (form == 5 || form == 6) {
        record.valid =
          result->space_dimension() == 2 && result->affine_dimension() == 1 &&
          !result->is_empty() && result->contains_integer_point();
      } else if (form == 14) {
        record.valid = result->is_empty() && result->space_dimension() == 2 &&
                       Grid(result->congruences()).is_empty();
      } else if (result) {
        record.valid = O::views(*result, model);
      }
      if (form == 8) {
        record.valid &= O::views(receiver, model);
      }
      if (rows) {
        record.valid &= O::views(Grid(*rows), model);
      }
      if (points) {
        record.valid &= O::views(Grid(*points), model);
      }
      if (form == 13) {
        record.valid &=
          O::views(source, model) && receiver.space_dimension() == 4 &&
          receiver.is_universe() && (!observe || record.sites == 0);
      }
    }
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}
#if defined(__unix__) || defined(__APPLE__)
/* @verifies PPL-SPEC-001242
   @verifies PPL-SPEC-001243
   @verifies PPL-SPEC-001244
   @verifies PPL-SPEC-001245
   @verifies PPL-SPEC-001246
   @verifies PPL-SPEC-001247
   @verifies PPL-SPEC-001250 */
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

/* @verifies PPL-SPEC-001242
   @verifies PPL-SPEC-001243
   @verifies PPL-SPEC-001244
   @verifies PPL-SPEC-001245
   @verifies PPL-SPEC-001246
   @verifies PPL-SPEC-001247
   @verifies PPL-SPEC-001250 */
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
 * @verifies PPL-SPEC-001241
 * @verifies PPL-SPEC-001242
 * @verifies PPL-SPEC-001243
 * @verifies PPL-SPEC-001244
 * @verifies PPL-SPEC-001245
 * @verifies PPL-SPEC-001246
 * @verifies PPL-SPEC-001247
 * @verifies PPL-SPEC-001250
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
  long copying_sites[2] = {-1, -1};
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
      if (form == 5) {
        copying_sites[unsigned(warm)] = measured.sites;
      } else if (form == 6
                 && measured.sites >= copying_sites[unsigned(warm)]) {
        std::fputs("Recycling equality rows did not avoid copying allocations.\n",
                   stderr);
        return 7;
      }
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

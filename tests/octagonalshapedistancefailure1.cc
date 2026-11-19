/* Octagonal distance ownership under allocation failure.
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
#include "boxallocationfixture.hh"
#include "octagonalshapedistanceoracle.hh"
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#if defined(__unix__) || defined(__APPLE__)
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif
namespace {

namespace D = Octagonal_Shape_Distance_Oracle;
namespace V = BD_Shape_Value_Oracle;
/*!
  @verifies PPL-SPEC-001230
*/
using Q = Checked_Number<mpq_class, Extended_Number_Policy>;

/*!
  @verifies PPL-SPEC-001230
*/
struct Record {
  long sites;
  bool completed, valid, injected;
  std::size_t retained;
};

/*!
  \brief Check check process pool cleanup.
  @verifies PPL-SPEC-001230
  @verifies PPL-SPEC-001231
  @verifies PPL-SPEC-001232
  @verifies PPL-SPEC-001233
*/
[[maybe_unused]] void
check_process_pool_cleanup() {
  if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
    std::fputs("Distance process cleanup retained observed ownership.\n",
               stderr);
    std::_Exit(97);
  }
}

/*!
  @verifies PPL-SPEC-001230
*/
template <class T>
Octagonal_Shape<T>
seed(bool other) {
  return Octagonal_Shape<T>(V::constraints(
    2, other ? std::vector<D::C::Linear>{{{1, 0}, 3, 1},
                                         {{-1, 0}, 1, 1},
                                         {{1, -1}, -1, 0}}
             : std::vector<D::C::Linear>{
                 {{1, 0}, 1, 1}, {{-1, 0}, 2, 1}, {{1, -1}, 1, 0}}));
}

/*!
  @verifies PPL-SPEC-001230
*/
template <class T>
bool
invoke(unsigned form, Q& result, const Octagonal_Shape<T>& x,
       const Octagonal_Shape<T>& y, Q& a, Q& b, Q& c) {
  if (form == 0) {
    return rectilinear_distance_assign(result, x, y, ROUND_UP);
  }
  if (form == 1) {
    return euclidean_distance_assign<mpq_class, mpq_class, T>(result, x, y,
                                                              ROUND_UP);
  }
  return l_infinity_distance_assign(a, x, x, ROUND_UP, a, b, c);
}

/*!
  @verifies PPL-SPEC-001230
*/
template <class T>
Record
operation(unsigned form, bool warm, long position) {
  const auto x_seed = seed<T>(false), y_seed = seed<T>(true);
  if (warm) {
    const Octagonal_Shape<T> x(x_seed), y(y_seed);
    Q result, a, b, c;
    if (!invoke(form, result, x, y, a, b, c)) {
      return {0, false, false, false, 0};
    }
  }
  Record record{};
  {
    const Octagonal_Shape<T> x(x_seed), y(y_seed);
    const auto bx = D::observe(x), by = D::observe(y);
    Q result, a, b, c;
    {
      Box_Allocation::Observe observation;
      Box_Allocation::fail_after = position;
      try {
        record.completed = invoke(form, result, x, y, a, b, c);
      } catch (const std::bad_alloc&) {
      }
      record.injected = Box_Allocation::fail_after < 0;
      if (record.completed && !record.injected) {
        record.sites = position - Box_Allocation::fail_after;
      }
      Box_Allocation::fail_after = -1;
    }
    record.valid = x.OK() && y.OK() && D::same_set(bx, D::observe(x)) &&
                   D::same_set(by, D::observe(y));
    if (record.completed) {
      const auto after_x = D::observe(x), after_y = D::observe(y);
      const auto norm = D::norms(after_x, form == 2 ? after_x : after_y);
      record.valid = record.valid && D::result_bound(form == 2 ? a : result,
                                                     norm, form, ROUND_UP);
    }
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}
#if defined(__unix__) || defined(__APPLE__)
/*!
  @verifies PPL-SPEC-001230
*/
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
  @verifies PPL-SPEC-001230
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
} // namespace

/*! @verifies PPL-SPEC-001230 Checks cold public temporary acquisition,
 * complete observed allocation frontiers, source ownership and delayed cache
 * cleanup under fresh process isolation. */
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
    const unsigned family = unsigned(std::strtoul(argv[2], nullptr, 10)),
                   form = unsigned(std::strtoul(argv[3], nullptr, 10));
    const bool warm = std::strtoul(argv[4], nullptr, 10) != 0;
    const long position = std::strtol(argv[5], nullptr, 10);
    Record record{};
    if (family == 0) {
      record = operation<mpq_class>(form, warm, position);
    } else if (family == 1) {
      record = operation<std::int8_t>(form, warm, position);
    }
#if PPL_SUPPORTED_DOUBLE
    else {
      record = operation<double>(form, warm, position);
    }
#elif PPL_SUPPORTED_FLOAT
    else {
      record = operation<float>(form, warm, position);
    }
#elif PPL_SUPPORTED_LONG_DOUBLE
    else {
      record = operation<long double>(form, warm, position);
    }
#endif
    finalize();
    const int fd = int(std::strtol(argv[6], nullptr, 10));
    return write_record(fd, record) && record.valid ? 0 : 3;
  }
  const unsigned families = 2
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
                            + 1
#endif
    ;
  const long limit = 1L << 28;
  for (unsigned family = 0; family < families; ++family) {
    for (unsigned form = 0; form != 3; ++form) {
      for (bool warm : {false, true}) {
        Record measured{};
        if (!child(argv[0], family, form, warm, limit, measured) ||
            !measured.completed || measured.injected ||
            measured.sites >= limit) {
          return 4;
        }
        std::fprintf(stderr, "family%u form%u warm%u sites%ld retained%zu\n",
                     family, form, unsigned(warm), measured.sites,
                     measured.retained);
        for (long position = 0; position <= measured.sites; ++position) {
          Record trial{};
          if (!child(argv[0], family, form, warm, position, trial) ||
              (position == measured.sites &&
               (!trial.completed || trial.injected)) ||
              (position < measured.sites && !trial.injected)) {
            return 5;
          }
        }
      }
    }
  }
  return 0;
#endif
}

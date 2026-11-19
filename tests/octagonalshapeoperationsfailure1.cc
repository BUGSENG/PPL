/* Allocation-failure checks for octagonal descriptor and set operations.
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
#include "octagonalshapeoperationoracle.hh"
#include "boxallocationfixture.hh"
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#if defined(__unix__) || defined(__APPLE__)
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif
namespace {

namespace O = Octagonal_Shape_Value_Oracle;
namespace M = Octagonal_Shape_Operation_Oracle;
namespace C = BD_Shape_Conversion_Oracle;
/* @verifies PPL-SPEC-001167
   @verifies PPL-SPEC-001168
   @verifies PPL-SPEC-001169
   @verifies PPL-SPEC-001170
   @verifies PPL-SPEC-001171
   @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001173
   @verifies PPL-SPEC-001174
   @verifies PPL-SPEC-001175
   @verifies PPL-SPEC-001176 */
using B = Octagonal_Shape<mpq_class>;

/* @verifies PPL-SPEC-001167
   @verifies PPL-SPEC-001168
   @verifies PPL-SPEC-001169
   @verifies PPL-SPEC-001170
   @verifies PPL-SPEC-001171
   @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001173
   @verifies PPL-SPEC-001174
   @verifies PPL-SPEC-001175
   @verifies PPL-SPEC-001176 */
struct Record {
  long sites;
  bool completed, valid, injected;
  std::size_t retained;
  long long microseconds;
};

/*!
  \brief Check check process pool cleanup.
  @verifies PPL-SPEC-001167
  @verifies PPL-SPEC-001168
  @verifies PPL-SPEC-001169
  @verifies PPL-SPEC-001170
  @verifies PPL-SPEC-001171
  @verifies PPL-SPEC-001172
  @verifies PPL-SPEC-001173
  @verifies PPL-SPEC-001174
  @verifies PPL-SPEC-001175
  @verifies PPL-SPEC-001176
*/
[[maybe_unused]] void
check_process_pool_cleanup() {
  if (Box_Allocation::exhausted || Box_Allocation::live_bytes() != 0) {
    std::fputs("Octagonal process cleanup retained observed ownership.\n",
               stderr);
    std::_Exit(97);
  }
}

/* @verifies PPL-SPEC-001167
   @verifies PPL-SPEC-001168
   @verifies PPL-SPEC-001169
   @verifies PPL-SPEC-001170
   @verifies PPL-SPEC-001171
   @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001173
   @verifies PPL-SPEC-001174
   @verifies PPL-SPEC-001175
   @verifies PPL-SPEC-001176 */
template <class X>
std::string
record_text(const X& value) {
  std::ostringstream stream;
  value.ascii_dump(stream);
  return stream.str();
}

/* @verifies PPL-SPEC-001167
   @verifies PPL-SPEC-001168
   @verifies PPL-SPEC-001169
   @verifies PPL-SPEC-001170
   @verifies PPL-SPEC-001171
   @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001173
   @verifies PPL-SPEC-001174
   @verifies PPL-SPEC-001175
   @verifies PPL-SPEC-001176 */
[[maybe_unused]] Record
rounded_operation(unsigned form, bool observe, long position) {
  Record record{};
  {
    const unsigned n = form == 16 ? 1 : 2;
    const auto left = form == 16
                        ? std::vector<O::Linear>{{{1}, 2, 1}, {{-1}, 2, 1}}
                        : std::vector<O::Linear>{{{1, 0}, 0, 1},
                                                 {{-2, 0}, 1, 1},
                                                 {{0, 1}, 0, 1},
                                                 {{0, -1}, 1, 1},
                                                 {{-1, 1}, 0, 1}};
    const auto right =
      form == 16
        ? std::vector<O::Linear>{{{1}, -1, 1}, {{-1}, 3, 1}}
        : std::vector<O::Linear>{
            {{1, 0}, 0, 1}, {{-1, 0}, 1, 1}, {{0, 1}, 0, 1}, {{0, -1}, 2, 1}};
    Octagonal_Shape<signed char> actual(O::constraints(n, left));
    const Octagonal_Shape<signed char> source(O::constraints(n, right));
    const auto entry = M::observe(actual), other = M::observe(source);
    bool returned = true;
    const auto start = std::chrono::steady_clock::now();
    {
      std::optional<Box_Allocation::Observe> observation;
      if (observe) {
        observation.emplace();
      }
      Box_Allocation::fail_after = observe ? position : -1;
      try {
        returned = actual.simplify_using_context_assign(source);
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
    record.valid = true;
    if (record.completed) {
      const auto result = M::observe(actual);
      const auto target = M::intersection(entry, other);
      record.valid = actual.OK() && M::matches(source, other) &&
                     M::same(M::intersection(result, other), target) &&
                     M::minimum_constraint_count(result) <=
                       M::minimum_constraint_count(entry) &&
                     (returned || target.empty);
    }
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}

/* @verifies PPL-SPEC-001167
   @verifies PPL-SPEC-001168
   @verifies PPL-SPEC-001169
   @verifies PPL-SPEC-001170
   @verifies PPL-SPEC-001171
   @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001173
   @verifies PPL-SPEC-001174
   @verifies PPL-SPEC-001175
   @verifies PPL-SPEC-001176 */
[[maybe_unused]] Record
operation(unsigned form, bool observe, long position) {
  if (form >= 16) {
    return rounded_operation(form, observe, position);
  }
  const Variable x(0);
  Record record{};
  {
    const auto left = O::constraints(1, {{{1}, 2, 1}, {{-1}, 2, 1}});
    const auto right = O::constraints(1, {{{1}, -1, 1}, {{-1}, 3, 1}});
    std::optional<B> actual, source;
    std::optional<Octagonal_Shape<mpz_class>> integer_actual, integer_source;
    if (form == 13) {
      integer_actual.emplace(left);
      integer_source.emplace(right);
    } else {
      actual.emplace(left);
      source.emplace(right);
    }
    const auto entry =
      form == 13 ? M::observe(*integer_actual) : M::observe(*actual);
    const auto other =
      form == 13 ? M::observe(*integer_source) : M::observe(*source);
    const Constraint c = x <= 1;
    const Congruence cg = (x %= 1) / 0;
    Constraint_System cs;
    cs.insert(x >= 0);
    cs.insert(x <= 1);
    Congruence_System cgs;
    cgs.insert(cg);
    const auto c_before = record_text(c), cg_before = record_text(cg);
    const auto cs_before = record_text(cs), cgs_before = record_text(cgs);
    bool returned = true;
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
          actual->add_constraint(c);
          break;
        case 1:
          actual->add_constraints(cs);
          break;
        case 2:
          actual->add_recycled_constraints(cs);
          break;
        case 3:
          actual->add_congruence(cg);
          break;
        case 4:
          actual->add_congruences(cgs);
          break;
        case 5:
          actual->add_recycled_congruences(cgs);
          break;
        case 6:
          actual->refine_with_constraint(c);
          break;
        case 7:
          actual->refine_with_constraints(cs);
          break;
        case 8:
          actual->refine_with_congruence(cg);
          break;
        case 9:
          actual->refine_with_congruences(cgs);
          break;
        case 10:
          actual->intersection_assign(*source);
          break;
        case 11:
          actual->upper_bound_assign(*source);
          break;
        case 12:
          returned = actual->upper_bound_assign_if_exact(*source);
          break;
        case 13:
          returned = integer_actual->integer_upper_bound_assign_if_exact(
            *integer_source);
          break;
        case 14:
          actual->difference_assign(*source);
          break;
        case 15:
          returned = actual->simplify_using_context_assign(*source);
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
    record.valid = true;
    if (record.completed) {
      record.valid = record_text(c) == c_before &&
                     record_text(cg) == cg_before &&
                     (form == 2 || record_text(cs) == cs_before) &&
                     (form == 5 || record_text(cgs) == cgs_before);
      if (form == 13) {
        record.valid &=
          returned && M::matches(*integer_source, other) &&
          M::matches(*integer_actual, M::integer_union_hull(entry, other));
      } else {
        record.valid &= M::matches(*source, other) && actual->OK();
        auto expected = entry;
        if (form == 0 || form == 6) {
          expected = M::conjoin<mpq_class>(entry, {{-1}, 1, 1});
        } else if (form == 1 || form == 2 || form == 7) {
          expected =
            M::conjunction<mpq_class>(1, {{{1}, 0, 1}, {{-1}, 1, 1}});
        } else if (form < 10) {
          expected = M::conjoin<mpq_class>(entry, {{1}, -1, 0});
        } else if (form == 10) {
          expected = M::intersection(entry, other);
        } else if (form == 11 || form == 12) {
          expected = M::upper_bound(entry, other);
        } else if (form == 14) {
          expected = M::difference<mpq_class>(entry, other);
        }
        if (form == 15) {
          const auto result = M::observe(*actual);
          const auto target = M::intersection(entry, other);
          record.valid &= M::same(M::intersection(result, other), target) &&
                          M::minimum_constraint_count(result) <=
                            M::minimum_constraint_count(entry) &&
                          (returned || target.empty);
        } else {
          record.valid &=
            (form != 12 || returned) && M::matches(*actual, expected);
        }
      }
    }
    // After an allocation exception these methods promise safe destruction,
    // without a general receiver/source rollback or invariant guarantee.
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}
#if defined(__unix__) || defined(__APPLE__)
/* @verifies PPL-SPEC-001167
   @verifies PPL-SPEC-001168
   @verifies PPL-SPEC-001169
   @verifies PPL-SPEC-001170
   @verifies PPL-SPEC-001171
   @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001173
   @verifies PPL-SPEC-001174
   @verifies PPL-SPEC-001175
   @verifies PPL-SPEC-001176 */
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

/* @verifies PPL-SPEC-001167
   @verifies PPL-SPEC-001168
   @verifies PPL-SPEC-001169
   @verifies PPL-SPEC-001170
   @verifies PPL-SPEC-001171
   @verifies PPL-SPEC-001172
   @verifies PPL-SPEC-001173
   @verifies PPL-SPEC-001174
   @verifies PPL-SPEC-001175
   @verifies PPL-SPEC-001176 */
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

/*! @verifies PPL-SPEC-001167
    @verifies PPL-SPEC-001168
    @verifies PPL-SPEC-001169
    @verifies PPL-SPEC-001170
    @verifies PPL-SPEC-001171
    @verifies PPL-SPEC-001172
    @verifies PPL-SPEC-001173
    @verifies PPL-SPEC-001174
    @verifies PPL-SPEC-001175
    @verifies PPL-SPEC-001176
    Checks complete C++ allocation frontiers, admitted exception lifetimes
    and cache-aware process cleanup for every public operation form. */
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

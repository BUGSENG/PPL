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

#if defined(PPL_CHECKED_INTEGERS) && PPL_COEFFICIENT_BITS == 8
constexpr bool small_coefficients = true;
#else
/* @verifies PPL-SPEC-001271
   @verifies PPL-SPEC-001272
   @verifies PPL-SPEC-001273
   @verifies PPL-SPEC-001274
   @verifies PPL-SPEC-001275
   @verifies PPL-SPEC-001276
   @verifies PPL-SPEC-001277
   @verifies PPL-SPEC-001278
   @verifies PPL-SPEC-001279
   @verifies PPL-SPEC-001280
   @verifies PPL-SPEC-001281
   @verifies PPL-SPEC-001282
   @verifies PPL-SPEC-001283
   @verifies PPL-SPEC-001284
   @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001286
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001295
   @verifies PPL-SPEC-001296
   @verifies PPL-SPEC-001297
   @verifies PPL-SPEC-001298
   @verifies PPL-SPEC-001301
   @verifies PPL-SPEC-001302
   @verifies PPL-SPEC-001303
   @verifies PPL-SPEC-001304
   @verifies PPL-SPEC-001305
   @verifies PPL-SPEC-001307
   @verifies PPL-SPEC-001308
   @verifies PPL-SPEC-001309
   @verifies PPL-SPEC-001310
   @verifies PPL-SPEC-001311 */
constexpr bool small_coefficients = false;
#endif

/* @verifies PPL-SPEC-001271
   @verifies PPL-SPEC-001272
   @verifies PPL-SPEC-001273
   @verifies PPL-SPEC-001274
   @verifies PPL-SPEC-001275
   @verifies PPL-SPEC-001276
   @verifies PPL-SPEC-001277
   @verifies PPL-SPEC-001278
   @verifies PPL-SPEC-001279
   @verifies PPL-SPEC-001280
   @verifies PPL-SPEC-001281
   @verifies PPL-SPEC-001282
   @verifies PPL-SPEC-001283
   @verifies PPL-SPEC-001284
   @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001286
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001295
   @verifies PPL-SPEC-001296
   @verifies PPL-SPEC-001297
   @verifies PPL-SPEC-001298
   @verifies PPL-SPEC-001301
   @verifies PPL-SPEC-001302
   @verifies PPL-SPEC-001303
   @verifies PPL-SPEC-001304
   @verifies PPL-SPEC-001305
   @verifies PPL-SPEC-001307
   @verifies PPL-SPEC-001308
   @verifies PPL-SPEC-001309
   @verifies PPL-SPEC-001310
   @verifies PPL-SPEC-001311 */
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
  @verifies PPL-SPEC-001274
  @verifies PPL-SPEC-001275
  @verifies PPL-SPEC-001276
  @verifies PPL-SPEC-001277
  @verifies PPL-SPEC-001278
  @verifies PPL-SPEC-001279
  @verifies PPL-SPEC-001280
  @verifies PPL-SPEC-001281
  @verifies PPL-SPEC-001282
  @verifies PPL-SPEC-001283
  @verifies PPL-SPEC-001284
  @verifies PPL-SPEC-001285
  @verifies PPL-SPEC-001286
  @verifies PPL-SPEC-001287
  @verifies PPL-SPEC-001288
  @verifies PPL-SPEC-001289
  @verifies PPL-SPEC-001290
  @verifies PPL-SPEC-001291
  @verifies PPL-SPEC-001292
  @verifies PPL-SPEC-001295
  @verifies PPL-SPEC-001296
  @verifies PPL-SPEC-001297
  @verifies PPL-SPEC-001298
  @verifies PPL-SPEC-001301
  @verifies PPL-SPEC-001302
  @verifies PPL-SPEC-001303
  @verifies PPL-SPEC-001304
  @verifies PPL-SPEC-001305
  @verifies PPL-SPEC-001307
  @verifies PPL-SPEC-001308
  @verifies PPL-SPEC-001309
  @verifies PPL-SPEC-001310
  @verifies PPL-SPEC-001311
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
   @verifies PPL-SPEC-001273
   @verifies PPL-SPEC-001274
   @verifies PPL-SPEC-001275
   @verifies PPL-SPEC-001276
   @verifies PPL-SPEC-001277
   @verifies PPL-SPEC-001278
   @verifies PPL-SPEC-001279
   @verifies PPL-SPEC-001280
   @verifies PPL-SPEC-001281
   @verifies PPL-SPEC-001282
   @verifies PPL-SPEC-001283
   @verifies PPL-SPEC-001284
   @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001286
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001295
   @verifies PPL-SPEC-001296
   @verifies PPL-SPEC-001297
   @verifies PPL-SPEC-001298
   @verifies PPL-SPEC-001301
   @verifies PPL-SPEC-001302
   @verifies PPL-SPEC-001303
   @verifies PPL-SPEC-001304
   @verifies PPL-SPEC-001305
   @verifies PPL-SPEC-001307
   @verifies PPL-SPEC-001308
   @verifies PPL-SPEC-001309
   @verifies PPL-SPEC-001310
   @verifies PPL-SPEC-001311 */
[[maybe_unused]] Record
operation(unsigned form, bool observe, long position) {
  Record record{};
  {
    const Variable x(0), y(1);
    Grid_Generator_System generators;
    if constexpr (small_coefficients) {
      // Widening and Grid validity checks form cross-products of periods.
      // Keep fractional coordinates and independent lattice directions
      // with enough headroom for those checked-int8 intermediates.
      generators.insert(grid_point(x + y, 2));
      generators.insert(parameter(x));
      generators.insert(parameter(y, 2));
    } else {
      generators.insert(grid_point(x + 3 * y, 2));
      generators.insert(parameter(2 * x, 3));
      generators.insert(parameter(3 * y, 2));
    }
    Grid receiver(generators);
    Congruence_System rows(2);
    rows.insert((2 * x %= 1) / 3);
    const Congruence cg = (3 * x + y %= 2) / 5;
    Constraint_System constraints;
    constraints.set_space_dimension(2);
    constraints.insert(x - y == 2);
    if (form >= 38) {
      constraints.insert(3 * y == 1);
      const NNC_Polyhedron ph(constraints);
      constraints = Constraint_System(ph.constraints(),
                                      form == 38 ? DENSE : SPARSE);
    }
    const Constraint equality = x - y == 2;
    const Linear_Expression expression = 3 * x + y + 1;
    const Grid previous(generators);
    bool wrapping_overflow_observed = false;
    const auto saved_rows = O::record(rows),
               saved_constraints = O::record(constraints);
    const auto saved_cg = O::record(cg), saved_equality = O::record(equality);
    const auto saved_expression = O::record(expression);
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
          receiver.add_congruence(cg);
          break;
        case 1:
          receiver.add_congruences(rows);
          break;
        case 2:
          receiver.add_recycled_congruences(rows);
          break;
        case 3:
          receiver.add_constraint(equality);
          break;
        case 4:
          receiver.add_constraints(constraints);
          break;
        case 5:
        case 38:
        case 39:
          receiver.add_recycled_constraints(constraints);
          break;
        case 6:
          receiver.refine_with_constraint(equality);
          break;
        case 7:
          receiver.refine_with_constraints(constraints);
          break;
        case 8: {
          const auto result = receiver.constraints();
          break;
        }
        case 9:
          receiver.intersection_assign(previous);
          break;
        case 10:
          receiver.upper_bound_assign(previous);
          break;
        case 11:
          (void)receiver.upper_bound_assign_if_exact(previous);
          break;
        case 12:
          receiver.difference_assign(previous);
          break;
        case 13:
          receiver.simplify_using_context_assign(previous);
          break;
        case 14:
          receiver.unconstrain(x);
          break;
        case 15:
          receiver.affine_image(x, expression, 2);
          break;
        case 16:
          receiver.affine_preimage(x, expression, 2);
          break;
        case 17:
          receiver.generalized_affine_image(x, EQUAL, expression, 2, 3);
          break;
        case 18:
          receiver.generalized_affine_preimage(x, EQUAL, expression, 2, 3);
          break;
        case 19:
          receiver.generalized_affine_image(2 * x + y, EQUAL, expression, 3);
          break;
        case 20:
          receiver.generalized_affine_preimage(2 * x + y, EQUAL, expression,
                                               3);
          break;
        case 21:
          receiver.add_space_dimensions_and_embed(2);
          break;
        case 22:
          receiver.add_space_dimensions_and_project(2);
          break;
        case 23:
          receiver.concatenate_assign(previous);
          break;
        case 24:
          receiver.remove_space_dimensions(Variables_Set(x));
          break;
        case 25:
          receiver.expand_space_dimension(x, 2);
          break;
        case 26:
          receiver.fold_space_dimensions(Variables_Set(x), y);
          break;
        case 27:
          receiver.time_elapse_assign(previous);
          break;
        case 28:
          receiver.drop_some_non_integer_points();
          break;
        case 29:
          // BITS_8 needs the frequency 256 even for small input values.
          // Keep the allocation sweep up to that exact range failure.
          try {
            receiver.wrap_assign(Variables_Set(x), BITS_8, UNSIGNED,
                                 OVERFLOW_WRAPS);
          } catch (const std::overflow_error&) {
            if (!small_coefficients) {
              throw;
            }
            wrapping_overflow_observed = true;
          }
          break;
        case 30:
          receiver.congruence_widening_assign(previous);
          break;
        case 31:
          receiver.generator_widening_assign(previous);
          break;
        case 32:
          receiver.widening_assign(previous);
          break;
        case 33:
          receiver.limited_congruence_extrapolation_assign(previous, rows);
          break;
        case 34:
          receiver.limited_generator_extrapolation_assign(previous, rows);
          break;
        case 35:
          receiver.limited_extrapolation_assign(previous, rows);
          break;
        case 36: {
          const Grid_Certificate result(receiver);
          break;
        }
        case 37:
          receiver.concatenate_assign(receiver);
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
    // Recycling inputs and a failed receiver are subsequently destroyed only.
    record.valid =
      (form == 2 || O::record(rows) == saved_rows) &&
      (form == 5 || form >= 38
       || O::record(constraints) == saved_constraints) &&
      O::record(cg) == saved_cg && O::record(equality) == saved_equality &&
      O::record(expression) == saved_expression;
    if (record.completed) {
      // An arithmetic exception permits destruction only, just as an
      // allocation exception does. Check the expected outcome separately.
      record.valid = record.valid &&
        (form == 29 && small_coefficients
         ? wrapping_overflow_observed : receiver.OK());
    }
  }
  record.retained = Box_Allocation::live_bytes();
  return record;
}
#if defined(__unix__) || defined(__APPLE__)
/* @verifies PPL-SPEC-001271
   @verifies PPL-SPEC-001272
   @verifies PPL-SPEC-001273
   @verifies PPL-SPEC-001274
   @verifies PPL-SPEC-001275
   @verifies PPL-SPEC-001276
   @verifies PPL-SPEC-001277
   @verifies PPL-SPEC-001278
   @verifies PPL-SPEC-001279
   @verifies PPL-SPEC-001280
   @verifies PPL-SPEC-001281
   @verifies PPL-SPEC-001282
   @verifies PPL-SPEC-001283
   @verifies PPL-SPEC-001284
   @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001286
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001295
   @verifies PPL-SPEC-001296
   @verifies PPL-SPEC-001297
   @verifies PPL-SPEC-001298
   @verifies PPL-SPEC-001301
   @verifies PPL-SPEC-001302
   @verifies PPL-SPEC-001303
   @verifies PPL-SPEC-001304
   @verifies PPL-SPEC-001305
   @verifies PPL-SPEC-001307
   @verifies PPL-SPEC-001308
   @verifies PPL-SPEC-001309
   @verifies PPL-SPEC-001310
   @verifies PPL-SPEC-001311 */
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
   @verifies PPL-SPEC-001273
   @verifies PPL-SPEC-001274
   @verifies PPL-SPEC-001275
   @verifies PPL-SPEC-001276
   @verifies PPL-SPEC-001277
   @verifies PPL-SPEC-001278
   @verifies PPL-SPEC-001279
   @verifies PPL-SPEC-001280
   @verifies PPL-SPEC-001281
   @verifies PPL-SPEC-001282
   @verifies PPL-SPEC-001283
   @verifies PPL-SPEC-001284
   @verifies PPL-SPEC-001285
   @verifies PPL-SPEC-001286
   @verifies PPL-SPEC-001287
   @verifies PPL-SPEC-001288
   @verifies PPL-SPEC-001289
   @verifies PPL-SPEC-001290
   @verifies PPL-SPEC-001291
   @verifies PPL-SPEC-001292
   @verifies PPL-SPEC-001295
   @verifies PPL-SPEC-001296
   @verifies PPL-SPEC-001297
   @verifies PPL-SPEC-001298
   @verifies PPL-SPEC-001301
   @verifies PPL-SPEC-001302
   @verifies PPL-SPEC-001303
   @verifies PPL-SPEC-001304
   @verifies PPL-SPEC-001305
   @verifies PPL-SPEC-001307
   @verifies PPL-SPEC-001308
   @verifies PPL-SPEC-001309
   @verifies PPL-SPEC-001310
   @verifies PPL-SPEC-001311 */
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

/*! Destruction safety and external source preservation at allocation
 * frontiers.
 * @verifies PPL-SPEC-001274
 * @verifies PPL-SPEC-001275
 * @verifies PPL-SPEC-001276
 * @verifies PPL-SPEC-001277
 * @verifies PPL-SPEC-001278
 * @verifies PPL-SPEC-001279
 * @verifies PPL-SPEC-001280
 * @verifies PPL-SPEC-001281
 * @verifies PPL-SPEC-001282
 * @verifies PPL-SPEC-001283
 * @verifies PPL-SPEC-001284
 * @verifies PPL-SPEC-001285
 * @verifies PPL-SPEC-001286
 * @verifies PPL-SPEC-001287
 * @verifies PPL-SPEC-001288
 * @verifies PPL-SPEC-001289
 * @verifies PPL-SPEC-001290
 * @verifies PPL-SPEC-001291
 * @verifies PPL-SPEC-001292
 * @verifies PPL-SPEC-001295
 * @verifies PPL-SPEC-001296
 * @verifies PPL-SPEC-001297
 * @verifies PPL-SPEC-001298
 * @verifies PPL-SPEC-001299
 * @verifies PPL-SPEC-001300
 * @verifies PPL-SPEC-001301
 * @verifies PPL-SPEC-001302
 * @verifies PPL-SPEC-001303
 * @verifies PPL-SPEC-001304
 * @verifies PPL-SPEC-001305
 * @verifies PPL-SPEC-001307
 * @verifies PPL-SPEC-001308
 * @verifies PPL-SPEC-001309
 * @verifies PPL-SPEC-001310
 * @verifies PPL-SPEC-001311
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
  for (unsigned form = 0; form < 40; ++form) {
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
      if (form == 4) {
        copying_sites[unsigned(warm)] = measured.sites;
      } else if (form == 5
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

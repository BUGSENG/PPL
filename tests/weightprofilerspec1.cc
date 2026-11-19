/* Optional computational-weight profiler contract tests.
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

#include "ppl-config.h"
#include "weightprofilertestclock.hh"
#ifdef CLOCK_THREAD_CPUTIME_ID
#include "globals_defs.hh"
#include <cfenv>
#include <cmath>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace {

// Constant initialization also supplies the clock used by startup
// calibration.
/* @verifies PPL-SPEC-001598 */
unsigned long long clock_time = 0;
/* @verifies PPL-SPEC-001598 */
unsigned long long clock_step = 10;
/*!
  @verifies PPL-SPEC-000867
  @verifies PPL-SPEC-000868
  @verifies PPL-SPEC-001598
*/
unsigned int clock_calls = 0;
/* @verifies PPL-SPEC-001598 */
bool wrong_clock = false;
} // namespace

/* @verifies PPL-SPEC-001598 */
int
ppl_test_weight_profiler_clock_gettime(clockid_t id, struct timespec* value) {
  wrong_clock |= id != CLOCK_THREAD_CPUTIME_ID;
  ++clock_calls;
  clock_time += clock_step;
  value->tv_sec = static_cast<time_t>(clock_time / 1000000000);
  value->tv_nsec = static_cast<long>(clock_time % 1000000000);
  return 0;
}

namespace Parma_Polyhedra_Library {

PPL_TLS constinit Weightwatch_Traits::Threshold Weightwatch_Traits::weight =
  0;
#ifndef NDEBUG
PPL_TLS constinit unsigned int In_Assert::count = 0;
#endif
} // namespace Parma_Polyhedra_Library

namespace {

using namespace Parma_Polyhedra_Library;
/* @verifies PPL-SPEC-001598 */
using Traits = Weightwatch_Traits;

#if PPL_TEST_WEIGHT_PROFILE
#ifndef NDEBUG
#error The profiling fixture requires NDEBUG.
#endif

/* @verifies PPL-SPEC-001598
   @verifies PPL-SPEC-001599
   @verifies PPL-SPEC-001600
   @verifies PPL-SPEC-001601 */
struct Capture {
  std::ostringstream text;
  std::streambuf* old = std::cout.rdbuf(text.rdbuf());

  /* @verifies PPL-SPEC-001598
     @verifies PPL-SPEC-001599
     @verifies PPL-SPEC-001600
     @verifies PPL-SPEC-001601 */
  ~Capture() {
    std::cout.rdbuf(old);
  }
};

/* @verifies PPL-SPEC-001598
   @verifies PPL-SPEC-001599
   @verifies PPL-SPEC-001600
   @verifies PPL-SPEC-001601 */
std::string
report(Weight_Profiler& point) {
  Capture capture;
  point.output_stats();
  return capture.text.str();
}

// Read labelled numeric fields without assuming a particular rounding of
// sqrt.
/* @verifies PPL-SPEC-001598
   @verifies PPL-SPEC-001599
   @verifies PPL-SPEC-001600
   @verifies PPL-SPEC-001601 */
std::vector<double>
fields(const std::string& text, const std::string& key) {
  std::vector<double> values;
  std::string::size_type pos = 0;
  while ((pos = text.find(key + "(", pos)) != std::string::npos) {
    pos += key.size() + 1;
    std::istringstream field(text.substr(pos));
    double value;
    if (!(field >> value)) {
      return {};
    }
    values.push_back(value);
  }
  return values;
}

/* @verifies PPL-SPEC-001598
   @verifies PPL-SPEC-001599
   @verifies PPL-SPEC-001600
   @verifies PPL-SPEC-001601 */
bool
field_is(const std::string& text, const std::string& key,
         std::initializer_list<double> expected) {
  return fields(text, key) == std::vector<double>(expected);
}

// Schedule an interval whose adjusted time is exactly per_iteration * factor.
/* @verifies PPL-SPEC-001598
   @verifies PPL-SPEC-001599
   @verifies PPL-SPEC-001600
   @verifies PPL-SPEC-001601 */
void
sample(Weight_Profiler& point, unsigned int factor,
       unsigned long long per_iteration) {
  clock_step = 10;
  Weight_Profiler::begin();
  clock_step = 10 + per_iteration * factor;
  point.end(factor);
  clock_step = 10;
}

/*! @verifies PPL-SPEC-001598
    @verifies PPL-SPEC-001599
    @verifies PPL-SPEC-001601 */
bool
startup_calibration_and_default_sample() {
  if (clock_calls != 1001 || clock_time != 10010 || Traits::weight != 0 ||
      wrong_clock) {
    return false;
  }
  Capture capture;
  const auto before = clock_calls;
  {
    Weight_Profiler point("calibration-check", 17, 7);
    if (clock_calls != before || Traits::weight != 0) {
      return false;
    }
    Weight_Profiler::begin();
    clock_step = 30;
    point.end();
    clock_step = 10;
    const auto text = report(point);
    if (!field_is(text, "average", {20}) || !field_is(text, "count", {1}) ||
        !field_is(text, "samples", {1}) || Traits::weight != 7) {
      return false;
    }
  }
  return clock_calls == before + 2 &&
         capture.text.str().find("calibration-check:17: Weight_Profiler") ==
           0;
}

/*! @verifies PPL-SPEC-001599
    @verifies PPL-SPEC-001600
    @verifies PPL-SPEC-001601 */
bool
zero_iterations_preserve_statistics_and_refresh_the_boundary() {
  Capture capture;
  Weight_Profiler point("zero-count", 23, 3);
  const auto empty = report(point);
  Traits::weight = 51;
  clock_step = 10;
  Weight_Profiler::begin();
  clock_step = 200;
  const auto before = clock_calls;
  std::feclearexcept(FE_DIVBYZERO | FE_INVALID);
  point.end(0);
  if (std::fetestexcept(FE_DIVBYZERO | FE_INVALID) != 0 ||
      clock_calls != before + 1 || Traits::weight != 51 ||
      report(point) != empty) {
    return false;
  }
  clock_step = 70;
  point.end(3);
  clock_step = 10;
  const auto positive = report(point);
  if (!field_is(positive, "count", {3}) ||
      !field_is(positive, "samples", {1}) ||
      !field_is(positive, "average", {20}) || Traits::weight != 60) {
    return false;
  }
  std::feclearexcept(FE_DIVBYZERO | FE_INVALID);
  point.end(0);
  return std::fetestexcept(FE_DIVBYZERO | FE_INVALID) == 0 &&
         report(point) == positive && Traits::weight == 60;
}

/*! @verifies PPL-SPEC-001599 */
bool
second_rollover_and_modular_weight() {
  Capture capture;
  Weight_Profiler point("rollover", 29, 3);
  clock_time = 41999999980ULL;
  clock_step = 10;
  Weight_Profiler::begin(); // 41 seconds, 999999990 ns.
  Traits::weight = std::numeric_limits<Traits::Threshold>::max() - 2;
  clock_step = 30;
  point.end(2); // 42 seconds, 20 ns: 30 ns, adjusted to 20 ns.
  const auto first = report(point);
  if (Traits::weight != 3 || !field_is(first, "average", {10})) {
    return false;
  }
  clock_step = 2000000010ULL;
  point.end();
  clock_step = 10;
  const auto second = report(point);
  return Traits::weight == 6 && field_is(second, "count", {3}) &&
         field_is(second, "min", {10}) &&
         field_is(second, "max", {2000000000.0});
}

/*! @verifies PPL-SPEC-001599
    @verifies PPL-SPEC-001600
    @verifies PPL-SPEC-001601 */
bool
thresholds_and_independent_weighted_statistics() {
  Capture capture;
  Weight_Profiler point("weighted", 31, 2, 10, 30);
  Traits::weight = 0;
  sample(point, 2, 20);
  sample(point, 1, 10); // Minimum threshold equality is valid.
  sample(point, 3, 30); // Maximum threshold equality is valid.
  sample(point, 2, 20); // Interior: neither extremum changes.
  sample(point, 2, 5);
  sample(point, 1, 40);
  sample(point, 1, 5);
  const auto text = report(point);
  const auto deviation = fields(text, "stddev");
  return Traits::weight == 24 && field_is(text, "samples", {4, 3}) &&
         field_is(text, "count", {8, 4}) && field_is(text, "min", {10, 5}) &&
         field_is(text, "max", {30, 40}) &&
         field_is(text, "average", {22.5, 13.75}) &&
         field_is(text, "variance", {43.75}) && deviation.size() == 1 &&
         std::abs(deviation[0] - std::sqrt(43.75)) < 0.00001 &&
         field_is(text, "min_threshold", {10}) &&
         field_is(text, "max_threshold", {30});
}

/*! @verifies PPL-SPEC-001600
    @verifies PPL-SPEC-001601 */
bool
unvisited_valid_discarded_disabled_limit_and_lifetime_reports() {
  Capture capture;
  char file[] = "borrowed-a";
  {
    Weight_Profiler empty(file, 37, 0);
    file[9] = 'b';
    if (report(empty) != "borrowed-b:37: Weight_Profiler never reached.\n") {
      return false;
    }
  }
  if (capture.text.str() !=
      "borrowed-b:37: Weight_Profiler never reached.\n") {
    return false;
  }
  {
    Weight_Profiler valid("valid", 41, 0, 0, -1);
    sample(valid, 1, 100);
    const auto first = report(valid);
    if (first != report(valid) || !field_is(first, "samples", {1}) ||
        !field_is(first, "variance", {0}) ||
        first.find("min_threshold") != std::string::npos) {
      return false;
    }
  }
  {
    Weight_Profiler discarded("discarded", 43, 0, 100, 0);
    sample(discarded, 2, 30);
    const auto text = report(discarded);
    if (!field_is(text, "samples", {1}) || !field_is(text, "count", {2}) ||
        !field_is(text, "average", {30}) ||
        text.find("variance") != std::string::npos) {
      return false;
    }
  }

  struct Flush_Buffer : std::stringbuf {
    unsigned int flushes = 0;

    int
    sync() override {
      ++flushes;
      return 0;
    }
  } buffer;

  auto* old = std::cout.rdbuf(&buffer);
  {
    Weight_Profiler empty("flush", 47, 0);
    empty.output_stats();
  }
  std::cout.rdbuf(old);
  return buffer.flushes == 2 &&
         buffer.str() ==
           "flush:47: Weight_Profiler never reached.\nflush:47: Weight_Profiler never reached.\n";
}

/* @verifies PPL-SPEC-001598
@verifies PPL-SPEC-001599
@verifies PPL-SPEC-001600
@verifies PPL-SPEC-001601 */
unsigned int delta_evaluations = 0;
/* @verifies PPL-SPEC-001598
@verifies PPL-SPEC-001599
@verifies PPL-SPEC-001600
@verifies PPL-SPEC-001601 */
unsigned int factor_evaluations = 0;

/* @verifies PPL-SPEC-001598
   @verifies PPL-SPEC-001599
   @verifies PPL-SPEC-001600
   @verifies PPL-SPEC-001601 */
Traits::Delta
delta_expression(Traits::Delta value) {
  ++delta_evaluations;
  return value;
}

/* @verifies PPL-SPEC-001598
   @verifies PPL-SPEC-001599
   @verifies PPL-SPEC-001600
   @verifies PPL-SPEC-001601 */
unsigned int
factor_expression(unsigned int value) {
  ++factor_evaluations;
  return value;
}

/* @verifies PPL-SPEC-001598
   @verifies PPL-SPEC-001599
   @verifies PPL-SPEC-001600
   @verifies PPL-SPEC-001601 */
void
multiplied_site(Traits::Delta delta, unsigned int factor) {
  WEIGHT_BEGIN();
  clock_step = 50;
  WEIGHT_ADD_MUL(delta_expression(delta), factor_expression(factor));
  clock_step = 10;
}

/* @verifies PPL-SPEC-001598
   @verifies PPL-SPEC-001599
   @verifies PPL-SPEC-001600
   @verifies PPL-SPEC-001601 */
void
single_site() {
  WEIGHT_BEGIN();
  clock_step = 30;
  WEIGHT_ADD(delta_expression(11));
  clock_step = 10;
}

/*! @verifies PPL-SPEC-001598 */
bool
macro_sites_capture_delta_and_evaluate_each_factor_once() {
  Traits::weight = 0;
  const auto before = clock_calls;
  multiplied_site(7, 2);
  multiplied_site(99, 3);
  multiplied_site(101, 0);
  single_site();
  single_site();
  return Traits::weight == 57 && delta_evaluations == 2 &&
         factor_evaluations == 3 && clock_calls == before + 10;
}

/*! @verifies PPL-SPEC-001601 */
bool
explicit_recalibration_preserves_weight_and_returns_retained_minimum() {
  const auto before = clock_calls;
  const auto weight = Traits::weight;
  clock_step = 20;
  const double minimum = Weight_Profiler::tune_adjustment();
  clock_step = 10;
  if (clock_calls != before + 1001 || minimum != 10 ||
      Traits::weight != weight) {
    return false;
  }
  Capture capture;
  Weight_Profiler point("after-explicit-calibration", 53, 0);
  Weight_Profiler::begin();
  clock_step = 30;
  point.end();
  clock_step = 10;
  return field_is(report(point), "average", {30});
}

#else // !PPL_TEST_WEIGHT_PROFILE

/*! @verifies PPL-SPEC-001598
    @verifies PPL-SPEC-000867
    @verifies PPL-SPEC-000868 */
bool
nonprofiling_configuration_has_no_clock_or_calibration() {
  if (clock_calls != 0 || Traits::weight != 0) {
    return false;
  }
  Traits::weight = 3;
  unsigned int delta_calls = 0, factor_calls = 0;
  auto delta = [&]() {
    ++delta_calls;
    return 7u;
  };
  auto factor = [&]() {
    ++factor_calls;
    return 2u;
  };
  WEIGHT_BEGIN();
  WEIGHT_ADD(delta());
  WEIGHT_ADD_MUL(delta(), factor());
#ifndef NDEBUG
  {
    In_Assert assertion;
    WEIGHT_ADD(delta());
    WEIGHT_ADD_MUL(delta(), factor());
  }
#endif
  return Traits::weight == 24 && delta_calls == 2 && factor_calls == 1 &&
         clock_calls == 0;
}
#endif

} // namespace

/*!
  \brief Run the weightprofilerspec1 contract controls and report their
    outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000867
  @verifies PPL-SPEC-000868
  @verifies PPL-SPEC-001598
*/
int
main() {
  bool success = true;
#define CHECK(test)                                                          \
  do {                                                                       \
    const bool result = test();                                              \
    std::cerr << #test << (result ? ": PASS\n" : ": FAIL\n");                \
    success &= result;                                                       \
  } while (false)
#if PPL_TEST_WEIGHT_PROFILE
  CHECK(startup_calibration_and_default_sample);
  CHECK(zero_iterations_preserve_statistics_and_refresh_the_boundary);
  CHECK(second_rollover_and_modular_weight);
  CHECK(thresholds_and_independent_weighted_statistics);
  CHECK(unvisited_valid_discarded_disabled_limit_and_lifetime_reports);
  CHECK(macro_sites_capture_delta_and_evaluate_each_factor_once);
  CHECK(explicit_recalibration_preserves_weight_and_returns_retained_minimum);
#else
  CHECK(nonprofiling_configuration_has_no_clock_or_calibration);
#endif
#undef CHECK
  return success && !wrong_clock ? 0 : 1;
}

#else // !defined(CLOCK_THREAD_CPUTIME_ID)
int
main() {
  return 77;
}
#endif

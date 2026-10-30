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
site: http://bugseng.com/products/ppl/ . */

#ifndef PPL_TEST_WEIGHT_PROFILER_CLOCK_HH
#define PPL_TEST_WEIGHT_PROFILER_CLOCK_HH 1

#include "ppl-config.h"
#include <time.h>

// Select the assertion variant even when ppl-config.h describes a release
// core.
#ifdef PPL_TEST_WEIGHT_ASSERTIONS
#undef NDEBUG
#endif

#ifdef CLOCK_THREAD_CPUTIME_ID

// Replace only this standalone fixture's clock dependency, including the
// production implementation translation unit and its startup calibration.
int
ppl_test_weight_profiler_clock_gettime(clockid_t, struct timespec*);
#define clock_gettime ppl_test_weight_profiler_clock_gettime
#endif // defined(CLOCK_THREAD_CPUTIME_ID)

#endif // !defined(PPL_TEST_WEIGHT_PROFILER_CLOCK_HH)

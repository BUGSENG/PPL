/* Weight_Profiler class declaration.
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

#ifndef PPL_WEIGHT_PROFILER_DEFS_HH
#define PPL_WEIGHT_PROFILER_DEFS_HH 1

#include <cassert>
#include <time.h>

namespace Parma_Polyhedra_Library {

/*! \brief Optional serialized computational-weight profiling point.
  @satisfies PPL-SPEC-001598
  @satisfies PPL-SPEC-001599
  @satisfies PPL-SPEC-001600
*/
class Weight_Profiler {
private:
  /* @satisfies PPL-SPEC-001600 */
  enum { DISCARDED = 0, VALID = 1 };

public:
  /*! \brief Borrow the source location and initialize both statistical classes.
    @satisfies PPL-SPEC-001600
  */
  Weight_Profiler(const char* source_file, int source_line,
                  Weightwatch_Traits::Delta weight_delta,
                  double minimum_threshold = 0, double maximum_threshold = 0)
    : file(source_file), line(source_line), delta(weight_delta),
      min_threshold(minimum_threshold), max_threshold(maximum_threshold) {
    for (auto& sample : stat) {
      sample.samples = 0;
      sample.count = 0;
      sample.sum = 0;
      sample.squares_sum = 0;
      sample.min = 0;
      sample.max = 0;
    }
  }

  /*! @satisfies PPL-SPEC-001601 */
  ~Weight_Profiler() {
    output_stats();
  }

  /*! @satisfies PPL-SPEC-001601 */
  void output_stats();

  /*! \brief Set the shared interval boundary from the calling thread CPU clock.
    @satisfies PPL-SPEC-001599
  */
  static void begin() {
#ifndef NDEBUG
    int r = clock_gettime(CLOCK_THREAD_CPUTIME_ID, &stamp);
    assert(r >= 0);
#else
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &stamp);
#endif
  }

  /*! \brief Close an interval, accumulating only positive iteration counts.
    @satisfies PPL-SPEC-001599
    @satisfies PPL-SPEC-001600
  */
  void end(unsigned int factor = 1) {
    if (factor == 0) {
      begin();
      return;
    }
    Weightwatch_Traits::weight
      += static_cast<Weightwatch_Traits::Threshold>(delta) * factor;
    struct timespec start = stamp;
    begin();
    double elapsed;
    if (stamp.tv_nsec >= start.tv_nsec) {
      elapsed = static_cast<double>(stamp.tv_nsec - start.tv_nsec)
        + static_cast<double>(stamp.tv_sec - start.tv_sec) * 1e9;
    }
    else {
      elapsed = static_cast<double>(1000000000 - start.tv_nsec + stamp.tv_nsec)
        + static_cast<double>(stamp.tv_sec - start.tv_sec - 1) * 1e9;
    }
    elapsed -= adjustment;
    double elapsed1 = elapsed / factor;
    int i = (elapsed1 < min_threshold
             || (max_threshold > 0 && elapsed1 > max_threshold))
      ? DISCARDED
      : VALID;
    ++stat[i].samples;
    if (stat[i].count == 0) {
      stat[i].min = stat[i].max = elapsed1;
    }
    else if (stat[i].min > elapsed1) {
      stat[i].min = elapsed1;
    }
    else if (stat[i].max < elapsed1) {
      stat[i].max = elapsed1;
    }
    stat[i].sum += elapsed;
    stat[i].squares_sum += elapsed * elapsed1;
    stat[i].count += factor;
  }

  /*! @satisfies PPL-SPEC-001601 */
  static double tune_adjustment();

 private:
  //! File of this profiling point.
  const char *file;

  //! Line of this profiling point.
  int line;

  //! Computational weight to be added at each iteration.
  Weightwatch_Traits::Delta delta;

  //! Times less than this value are discarded.
  double min_threshold;

  //! Times greater than this value are discarded.
  double max_threshold;

  //! Statistical data for samples (both DISCARDED and VALID)
  /* @satisfies PPL-SPEC-001600 */
  struct {
    //! Number of collected samples.
    unsigned int samples;

    /*! \brief
      Number of collected iterations.

      \note
      Multiple iterations are possibly collected for each sample.
    */
    unsigned int count;

    //! Sum of the measured times.
    double sum;

    //! Sum of the squares of the measured times (to compute variance).
    double squares_sum;

    //! Minimum measured time.
    double min;

    //! Maximum measured time.
    double max;
  } stat[2];

  //! Holds the time corresponding to last time begin() was called.
  static struct timespec stamp;

  /*! \brief
    Time quantity used to adjust the elapsed times so as not to take
    into account the time spent by the measurement infrastructure.
  */
  static double adjustment;
};

}

#endif // !defined(PPL_WEIGHT_PROFILER_DEFS_HH)

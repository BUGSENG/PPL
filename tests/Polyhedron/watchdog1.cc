/* Test the timeout facility of the library.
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

#include "ppl_test.hh"
#include "timings.hh"

namespace {

/* @verifies PPL-SPEC-000873
   @verifies PPL-SPEC-000875
   @verifies PPL-SPEC-000869
   @verifies PPL-SPEC-000870 */
void
compute_open_hypercube_generators(dimension_type dimension) {
  NNC_Polyhedron hypercube(dimension);
  for (dimension_type i = 0; i < dimension; ++i) {
    Variable x(i);
    hypercube.add_constraint(x > 0);
    hypercube.add_constraint(x < 1);
  }
  (void) hypercube.generators();
}

/* @verifies PPL-SPEC-000873
   @verifies PPL-SPEC-000875
   @verifies PPL-SPEC-000869
   @verifies PPL-SPEC-000870 */
class Timeout : virtual public std::exception,
                public Parma_Polyhedra_Library::Throwable {
public:
  /* @verifies PPL-SPEC-000873
     @verifies PPL-SPEC-000875
     @verifies PPL-SPEC-000869
     @verifies PPL-SPEC-000870 */
  const char* what() const noexcept override {
    return "timeout in watchdog1.cc";
  }

  /*!
    \brief Check throw me.
    @verifies PPL-SPEC-000873
    @verifies PPL-SPEC-000875
    @verifies PPL-SPEC-000869
    @verifies PPL-SPEC-000870
  */
  void throw_me() const override {
    throw *this;
  }

  /* @verifies PPL-SPEC-000873
     @verifies PPL-SPEC-000875
     @verifies PPL-SPEC-000869
     @verifies PPL-SPEC-000870 */
  int priority() const {
    return 0;
  }

  /* @verifies PPL-SPEC-000873
     @verifies PPL-SPEC-000875
     @verifies PPL-SPEC-000869
     @verifies PPL-SPEC-000870 */
  Timeout() {
  }

};

/* @verifies PPL-SPEC-000873
   @verifies PPL-SPEC-000875
   @verifies PPL-SPEC-000869
   @verifies PPL-SPEC-000870 */
Timeout t;

/* @verifies PPL-SPEC-000873
   @verifies PPL-SPEC-000875
   @verifies PPL-SPEC-000869
   @verifies PPL-SPEC-000870 */
bool
timed_compute_open_hypercube_generators(dimension_type dimension, int csecs) {
  try {
    Parma_Polyhedra_Library::Watchdog
      w(csecs, abandon_expensive_computations, t);

    start_clock();

    compute_open_hypercube_generators(dimension);
    abandon_expensive_computations = nullptr;
    return true;
  }
  catch (const Timeout& e) {
    abandon_expensive_computations = nullptr;
    nout << e.what() << " after ";
    print_clock(nout);
    nout << " s" << endl;
    return false;
  }
#if !PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  // If Watchdog objects are not supported, an std::logic_error exception
  // will be thrown: this is normal.
  catch (const std::logic_error& e) {
    nout << "std::logic_error exception caught: \n" << e.what() << std::endl;
    exit(0);
  }
#endif // !PPL_WATCHDOG_OBJECTS_ARE_SUPPORTED
  catch (const std::exception& e) {
    nout << "unexpected std::exception caught: \n" << e.what() << endl;
    exit(1);
  }
  catch (...) {
    nout << "unexpected unknown exception caught" << endl;
    exit(1);
  }
}

} // namespace

#define INIT_TIME 20

/*!
  \brief Run the watchdog1 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000870
  @verifies PPL-SPEC-000871
  @verifies PPL-SPEC-000872
  @verifies PPL-SPEC-000874
*/
int
main() TRY {
  set_handlers();

  // Find a dimension that cannot be computed with a INIT_TIME timeout.
  dimension_type dimension = 0;
  do {
    ++dimension;
    nout << "Trying dimension " << dimension << endl;
  } while (timed_compute_open_hypercube_generators(dimension, INIT_TIME));

  // Now find an upper bound to the time necessary to compute it.
  int upper_bound = INIT_TIME;
  do {
    upper_bound *= 2;
    nout << "Trying upper bound " << upper_bound << endl;
  } while (!timed_compute_open_hypercube_generators(dimension, upper_bound));

  // Search the "exact" time.
  int lower_bound = upper_bound/2;
  do {
    int test_time = (lower_bound+upper_bound)/2;
    nout << "Probing " << test_time << endl;
    if (timed_compute_open_hypercube_generators(dimension, test_time))
      upper_bound = test_time;
    else
      lower_bound = test_time;
  } while (upper_bound-lower_bound > 4);

  nout << "Estimated time for dimension " << dimension
       << ": " << (lower_bound+upper_bound)/2 << " 100th of sec" << endl;

  return 0;
}
CATCH

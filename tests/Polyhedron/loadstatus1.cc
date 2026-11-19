/* Test replacement of closed and NNC polyhedron status when loading valid
dumps. Copyright (C) 2001-2010 Roberto Bagnara Copyright
(C) 2010-2026 BUGSENG srl (http://bugseng.com)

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
#include <sstream>
#include <vector>

namespace Parma_Polyhedra_Library {

/* @verifies PPL-SPEC-001603
   @verifies PPL-SPEC-001604 */
struct Polyhedron_Status_Test_Access {
  // Check the predicate itself, rather than placing inconsistent flags in
  // a domain or passing a forged record to its loader. Each of the nine
  // assertions is constructed through its existing individual setter.
  /*!
    \brief Check exhaustive conjunctions.
    \return True when the stated verification or condition succeeds.
    @verifies PPL-SPEC-001603
    @verifies PPL-SPEC-001604
  */
  static bool
  exhaustive_conjunctions() {
    typedef Polyhedron::Status Status;
    unsigned accepted = 0;
    for (unsigned conjunction = 0; conjunction != 512; ++conjunction) {
      const bool empty = conjunction & 1;
      const bool constraints_current = conjunction & 2;
      const bool generators_current = conjunction & 4;
      const bool constraints_minimal = conjunction & 8;
      const bool generators_minimal = conjunction & 16;
      const bool constraints_saturation = conjunction & 32;
      const bool generators_saturation = conjunction & 64;
      const bool constraints_pending = conjunction & 128;
      const bool generators_pending = conjunction & 256;
      // Independent propositional specification of the documented rules:
      // minimal implies current; saturation implies both current; at most
      // one pending kind; pending implies both minimal and some saturation.
      const bool expected =
        empty ? conjunction == 1
              : (!constraints_minimal || constraints_current) &&
                  (!generators_minimal || generators_current) &&
                  (!(constraints_saturation || generators_saturation) ||
                   (constraints_current && generators_current)) &&
                  !(constraints_pending && generators_pending) &&
                  (!(constraints_pending || generators_pending) ||
                   (constraints_minimal && generators_minimal &&
                    (constraints_saturation || generators_saturation)));
      Status status;
      if (empty) {
        status.set_empty();
      }
      if (constraints_current) {
        status.set_c_up_to_date();
      }
      if (generators_current) {
        status.set_g_up_to_date();
      }
      if (constraints_minimal) {
        status.set_c_minimized();
      }
      if (generators_minimal) {
        status.set_g_minimized();
      }
      if (constraints_saturation) {
        status.set_sat_c_up_to_date();
      }
      if (generators_saturation) {
        status.set_sat_g_up_to_date();
      }
      if (constraints_pending) {
        status.set_c_pending();
      }
      if (generators_pending) {
        status.set_g_pending();
      }
      std::ostringstream diagnostic;
      bool actual;
      {
        // Restore cerr even if a future checker starts throwing.
        struct Restore {
          std::streambuf* previous;

          ~Restore() {
            std::cerr.rdbuf(previous);
          }
        } restore = {std::cerr.rdbuf(diagnostic.rdbuf())};

        actual = status.OK();
      }
      bool diagnostic_matches = diagnostic.str().empty();
#ifndef NDEBUG
      diagnostic_matches = diagnostic_matches == expected;
#endif // !defined(NDEBUG)
      if (actual != expected || !diagnostic_matches) {
        nout << "status conjunction=" << conjunction
             << " expected=" << expected << " actual=" << actual
             << " diagnostic=" << diagnostic.str() << std::endl;
        return false;
      }
      accepted += actual;
    }
    // There are nine non-pending consistent current/minimal combinations,
    // twelve more with saturation, six with one pending kind, and the
    // distinct empty state. Their total also checks the enumeration itself.
    return accepted == 28;
  }

  /*!
    \brief Checks exhaustive polyhedral status conjunctions and reset
    transitions against independent literal bit states.
    \return True when the stated verification or condition succeeds.
    @verifies PPL-SPEC-001603
    @verifies PPL-SPEC-001604
  */
  static bool
  conjunctions() {
    typedef Polyhedron::Status Status;
    Status status;
    if (!status.OK() || !status.test_all(0) ||
        status.test_all(Status::EMPTY) ||
        status.test_all(Status::C_UP_TO_DATE | Status::G_UP_TO_DATE)) {
      return false;
    }
    status.set_empty();
    if (!status.OK() || !status.test_all(Status::EMPTY) ||
        status.test_all(Status::EMPTY | Status::C_UP_TO_DATE)) {
      return false;
    }
    status.set_zero_dim_univ();
    status.set_c_up_to_date();
    status.set_g_up_to_date();
    status.set_c_minimized();
    const Status::flags_t present =
      Status::C_UP_TO_DATE | Status::G_UP_TO_DATE | Status::C_MINIMIZED;
    return status.OK() && status.test_all(0) && status.test_all(present) &&
           status.test_all(Status::C_UP_TO_DATE | Status::C_MINIMIZED) &&
           !status.test_all(present | Status::G_MINIMIZED) &&
           !status.test_all(Status::EMPTY);
  }

  /*!
    \brief Check reset zero dimensional universe.
    \return True when the stated verification or condition succeeds.
    @verifies PPL-SPEC-001603
    @verifies PPL-SPEC-001604
  */
  static bool
  reset_zero_dimensional_universe() {
    typedef Polyhedron::Status Status;
    Status status;
    if (!status.OK() || !status.test_zero_dim_univ()) {
      return false;
    }
    status.reset_zero_dim_univ();
    if (!status.OK() || !status.test_empty() || status.test_zero_dim_univ()) {
      return false;
    }
    const Status::flags_t empty_flags = status.flags;
    status.reset_zero_dim_univ();
    if (!status.OK() || status.flags != empty_flags) {
      return false;
    }
    status.set_zero_dim_univ();
    status.set_c_up_to_date();
    status.set_g_up_to_date();
    status.set_c_minimized();
    status.set_g_minimized();
    status.set_sat_c_up_to_date();
    if (!status.OK()) {
      return false;
    }
    const Status::flags_t ordinary_flags = status.flags;
    status.reset_zero_dim_univ();
    return status.OK() && status.flags == ordinary_flags &&
           status.test_c_minimized() && status.test_g_minimized() &&
           status.test_sat_c_up_to_date() && !status.test_empty();
  }
};

} // namespace Parma_Polyhedra_Library

namespace {

/*!
  \brief Check private polyhedron status tests conjunctions of legal flags.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001603
  @verifies PPL-SPEC-001604
*/
bool
private_polyhedron_status_tests_conjunctions_of_legal_flags() {
  return Polyhedron_Status_Test_Access::conjunctions();
}

/*!
  \brief Check private polyhedron status zero dimensional reset preserves
  other states.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001603
  @verifies PPL-SPEC-001604
*/
bool
private_polyhedron_status_zero_dimensional_reset_preserves_other_states() {
  return Polyhedron_Status_Test_Access::reset_zero_dimensional_universe();
}

/*!
  \brief Check private polyhedron status checker matches every documented
  conjunction.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001603
  @verifies PPL-SPEC-001604
*/
bool
private_polyhedron_status_checker_matches_every_documented_conjunction() {
  return Polyhedron_Status_Test_Access::exhaustive_conjunctions();
}

/*!
 * @verifies PPL-SPEC-001373
 * @verifies PPL-SPEC-001375
 */
template <typename Domain>
bool
replaces_empty_domain_and_zero_dimensional_history() {
  const Variable A(0);
  Domain affine_plane(2);
  affine_plane.add_constraint(A == 1);
  const std::vector<Domain> sources = {
    affine_plane,     Domain(0, EMPTY), Domain(0),
    Domain(3, EMPTY), affine_plane,     Domain(3),
    Domain(0),        Domain(0, EMPTY), affine_plane};
  Domain destination(2, EMPTY);
  for (const Domain& source : sources) {
    std::ostringstream output;
    source.ascii_dump(output);
    Domain fresh;
    std::istringstream control(output.str());
    if (!fresh.ascii_load(control) || !fresh.OK() || fresh != source) {
      return false;
    }
    std::istringstream input(output.str());
    if (!destination.ascii_load(input) || !destination.OK() ||
        destination != source) {
      return false;
    }
  }
  // The last source is A=1, so its image is the nonempty plane A=3.
  destination.affine_image(A, 2 * A + 1);
  Domain expected(2);
  expected.add_constraint(A == 3);
  return destination.OK() && destination == expected;
}

/*!
  \brief Check closed polyhedron load replaces previous empty status.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001603
  @verifies PPL-SPEC-001604
*/
bool
closed_polyhedron_load_replaces_previous_empty_status() {
  return replaces_empty_domain_and_zero_dimensional_history<C_Polyhedron>();
}

/*!
  \brief Check nnc polyhedron load replaces previous empty status.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001603
  @verifies PPL-SPEC-001604
*/
bool
nnc_polyhedron_load_replaces_previous_empty_status() {
  return replaces_empty_domain_and_zero_dimensional_history<NNC_Polyhedron>();
}
} // namespace

BEGIN_MAIN
DO_TEST(closed_polyhedron_load_replaces_previous_empty_status);
DO_TEST(nnc_polyhedron_load_replaces_previous_empty_status);
DO_TEST(private_polyhedron_status_tests_conjunctions_of_legal_flags);
DO_TEST(
  private_polyhedron_status_zero_dimensional_reset_preserves_other_states);
DO_TEST(
  private_polyhedron_status_checker_matches_every_documented_conjunction);
END_MAIN

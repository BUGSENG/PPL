/* Test replacement of closed and NNC polyhedron status when loading valid dumps.
   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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

#include "ppl_test.hh"
#include <sstream>
#include <vector>

namespace Parma_Polyhedra_Library {

struct Polyhedron_Status_Test_Access {
  static bool conjunctions() {
    typedef Polyhedron::Status Status;
    Status status;
    if (!status.OK() || !status.test_all(0)
        || status.test_all(Status::EMPTY)
        || status.test_all(Status::C_UP_TO_DATE | Status::G_UP_TO_DATE)) {
      return false;
    }
    status.set_empty();
    if (!status.OK() || !status.test_all(Status::EMPTY)
        || status.test_all(Status::EMPTY | Status::C_UP_TO_DATE)) {
      return false;
    }
    status.set_zero_dim_univ();
    status.set_c_up_to_date();
    status.set_g_up_to_date();
    status.set_c_minimized();
    const Status::flags_t present = Status::C_UP_TO_DATE
      | Status::G_UP_TO_DATE | Status::C_MINIMIZED;
    return status.OK() && status.test_all(0)
      && status.test_all(present)
      && status.test_all(Status::C_UP_TO_DATE | Status::C_MINIMIZED)
      && !status.test_all(present | Status::G_MINIMIZED)
      && !status.test_all(Status::EMPTY);
  }

  static bool reset_zero_dimensional_universe() {
    typedef Polyhedron::Status Status;
    Status status;
    if (!status.OK() || !status.test_zero_dim_univ()) {
      return false;
    }
    status.reset_zero_dim_univ();
    if (!status.OK() || !status.test_empty()
        || status.test_zero_dim_univ()) {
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
    return status.OK() && status.flags == ordinary_flags
      && status.test_c_minimized() && status.test_g_minimized()
      && status.test_sat_c_up_to_date() && !status.test_empty();
  }
};

} // namespace Parma_Polyhedra_Library

namespace {

bool
private_polyhedron_status_tests_conjunctions_of_legal_flags() {
  return Polyhedron_Status_Test_Access::conjunctions();
}

bool
private_polyhedron_status_zero_dimensional_reset_preserves_other_states() {
  return Polyhedron_Status_Test_Access::reset_zero_dimensional_universe();
}

template <typename Domain>
bool replaces_empty_domain_and_zero_dimensional_history() {
  const Variable A(0);
  Domain affine_plane(2);
  affine_plane.add_constraint(A == 1);
  const std::vector<Domain> sources = {
    affine_plane, Domain(0, EMPTY), Domain(0), Domain(3, EMPTY),
    affine_plane, Domain(3), Domain(0), Domain(0, EMPTY), affine_plane
  };
  Domain destination(2, EMPTY);
  for (const Domain& source : sources) {
    std::ostringstream output;
    source.ascii_dump(output);
    Domain fresh;
    std::istringstream control(output.str());
    if (!fresh.ascii_load(control) || !fresh.OK() || fresh != source)
      return false;
    std::istringstream input(output.str());
    if (!destination.ascii_load(input) || !destination.OK() || destination != source)
      return false;
  }
  // The last source is A=1, so its image is the nonempty plane A=3.
  destination.affine_image(A, 2*A+1);
  Domain expected(2);
  expected.add_constraint(A == 3);
  return destination.OK() && destination == expected;
}
bool closed_polyhedron_load_replaces_previous_empty_status() {
  return replaces_empty_domain_and_zero_dimensional_history<C_Polyhedron>();
}
bool nnc_polyhedron_load_replaces_previous_empty_status() {
  return replaces_empty_domain_and_zero_dimensional_history<NNC_Polyhedron>();
}
}
BEGIN_MAIN
  DO_TEST(closed_polyhedron_load_replaces_previous_empty_status);
  DO_TEST(nnc_polyhedron_load_replaces_previous_empty_status);
  DO_TEST(private_polyhedron_status_tests_conjunctions_of_legal_flags);
  DO_TEST(private_polyhedron_status_zero_dimensional_reset_preserves_other_states);
END_MAIN

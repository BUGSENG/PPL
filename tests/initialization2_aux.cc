/* Auxiliary translation unit for automatic initialization tests.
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

#include "ppl_header.hh"
#include "initialization2_aux.hh"
#include <cstdlib>

using namespace Parma_Polyhedra_Library;

namespace {

/*!
  @verifies PPL-SPEC-000031
*/
class Auxiliary_Static_Model {
public:
  /*! \brief
    Construct the auxiliary static model with coordinate zero fixed to
    three.

    @verifies PPL-SPEC-000031
  */
  Auxiliary_Static_Model() : model_(1) {
    model_.add_constraint(Variable(0) == 3);
  }

  /*! \brief
    Check the auxiliary model during static destruction and abort on
    failure.

    Both a failed final check and an exception from that check abort the
    test program.

    @verifies PPL-SPEC-000031
  */
  ~Auxiliary_Static_Model() {
    try {
      if (!ok()) {
        std::abort();
      }
    } catch (...) {
      std::abort();
    }
  }

  /*!
    @verifies PPL-SPEC-000031
  */
  bool
  ok() const {
    C_Polyhedron expected(1);
    expected.add_constraint(Variable(0) == 3);
    return model_ == expected && model_.OK();
  }

private:
  C_Polyhedron model_;
};

/* @verifies PPL-SPEC-000031 */
const Auxiliary_Static_Model static_model;

} // namespace

/*! \brief Observes the other translation unit's live initialized model.
  @verifies PPL-SPEC-000031 Checks a second automatic initialization owner.
*/
bool
initialization_aux_model_ok() {
  return static_model.ok();
}

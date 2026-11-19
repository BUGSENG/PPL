/* Test automatic C++ initialization across translation units.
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
#include <cfenv>
#include <cstdlib>
#include <iostream>
#include <sstream>
#ifdef PPL_THREAD_SAFE
#include <future>
#endif

using namespace Parma_Polyhedra_Library;
using namespace Parma_Polyhedra_Library::IO_Operators;

namespace {

/* @verifies PPL-SPEC-000031
   @verifies PPL-SPEC-000032 */
class Static_Model {
public:
  /* @verifies PPL-SPEC-000031
     @verifies PPL-SPEC-000032 */
  Static_Model() : model_(1) {
    model_.add_constraint(Variable(0) >= 0);
    model_.add_constraint(Variable(0) <= 2);
  }

  /* @verifies PPL-SPEC-000031
     @verifies PPL-SPEC-000032 */
  ~Static_Model() {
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
    @verifies PPL-SPEC-000032
  */
  bool
  ok() const {
    C_Polyhedron expected(1);
    expected.add_constraint(Variable(0) >= 0);
    expected.add_constraint(Variable(0) <= 2);
    return model_ == expected && model_.OK();
  }

private:
  C_Polyhedron model_;
};

// Each translation unit's owner must precede its dependent static objects.
/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
*/
const Static_Model static_model;

/*!
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
*/
void
automatic_variable_name(std::ostream& stream, const Variable variable) {
  stream << "coordinate" << variable.id();
}

/*! \brief Checks automatic initialization and no-op explicit entry points.
  @verifies PPL-SPEC-000031 Checks live static models in two translation
  units.
  @verifies PPL-SPEC-000032 Checks automatic-mode entry points preserve active
  state.
*/
bool
automatic_owners_and_noop_entrypoints() {
  const auto saved_output = Variable::get_output_function();
  const unsigned saved_precision = irrational_precision();
  if (saved_output != Variable::default_output_function ||
      saved_precision != 128) {
    return false;
  }
  Variable::set_output_function(automatic_variable_name);
  set_irrational_precision(96);
  initialize();
  finalize();
  thread_initialize();
  thread_finalize();
  bool ok = Variable::get_output_function() == automatic_variable_name &&
            irrational_precision() == 96 && static_model.ok() &&
            initialization_aux_model_ok();
  {
    const Init nested;
    ok = Variable::get_output_function() == automatic_variable_name &&
         irrational_precision() == 96 && static_model.ok() &&
         initialization_aux_model_ok() && ok;
  }
  ok = Variable::get_output_function() == automatic_variable_name &&
       irrational_precision() == 96 && static_model.ok() &&
       initialization_aux_model_ok() && ok;
  Variable::set_output_function(saved_output);
  set_irrational_precision(saved_precision);
  return ok;
}

#ifdef PPL_THREAD_SAFE
void
worker_variable_name(std::ostream& stream, const Variable variable) {
  stream << "worker" << variable.id();
}

/*! \brief Checks a direct worker guard within an automatic library lifetime.
  @verifies PPL-SPEC-000031 Checks explicit worker entry under automatic
  ownership.
  @verifies PPL-SPEC-000033 Checks default state, direct thread cleanup and
  isolation.
  @verifies PPL-SPEC-000034 Checks direct-guard rounding establishment and
  restoration.
*/
bool
automatic_lifetime_with_direct_worker_guard() {
  const auto saved_output = Variable::get_output_function();
  const unsigned saved_precision = irrational_precision();
  Variable::set_output_function(automatic_variable_name);
  set_irrational_precision(96);
  auto worker = std::async(std::launch::async, []() {
#if PPL_CAN_CONTROL_FPU
    if (std::fesetround(FE_TOWARDZERO) != 0)
      return false;
    const int before = std::fegetround();
#endif
    bool ok;
    {
      const Thread_Init guard;
      std::ostringstream output;
      output << Variable(26);
      ok = Variable::get_output_function() ==
             Variable::default_output_function &&
           irrational_precision() == 128 && output.str() == "A1";
#if PPL_CAN_CONTROL_FPU
      ok = std::fegetround() == FE_UPWARD && ok;
#endif
      Variable::set_output_function(worker_variable_name);
      set_irrational_precision(64);
    }
#if PPL_CAN_CONTROL_FPU
    ok = std::fegetround() == before && ok;
#endif
    return ok;
  });
  const bool worker_ok = worker.get();
  const bool isolated =
    Variable::get_output_function() == automatic_variable_name &&
    irrational_precision() == 96 && static_model.ok() &&
    initialization_aux_model_ok();
  Variable::set_output_function(saved_output);
  set_irrational_precision(saved_precision);
  return worker_ok && isolated;
}
#endif

} // namespace

/*!
  \brief Run the initialization2 contract controls and report their outcome.
  \return Zero for passed controls, nonzero for a failure or the documented
    skip status.
  @verifies PPL-SPEC-000031
  @verifies PPL-SPEC-000032
*/
int
main() {
  try {
    const bool automatic_ok = automatic_owners_and_noop_entrypoints();
    std::cout << (automatic_ok ? "PASS: " : "FAIL: ")
              << "automatic_owners_and_noop_entrypoints\n";
    bool ok = automatic_ok;
#ifdef PPL_THREAD_SAFE
    const bool worker_ok = automatic_lifetime_with_direct_worker_guard();
    std::cout << (worker_ok ? "PASS: " : "FAIL: ")
              << "automatic_lifetime_with_direct_worker_guard\n";
    ok = worker_ok && ok;
#endif
    return ok ? 0 : 1;
  } catch (const std::exception& error) {
    std::cerr << "automatic initialization test: " << error.what() << '\n';
    return 1;
  }
}

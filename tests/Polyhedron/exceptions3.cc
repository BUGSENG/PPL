/* Test that the right exceptions are thrown in case of incorrect uses.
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

namespace {

/*!
  \brief Check reject variable at maximum dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000012
*/
bool
reject_variable_at_maximum_dimension() {
  try {
    // This is an invalid use of the constructor of a Variable:
    // it is illegal to (try to) build a variable with an id()
    // greater than or equal to Variable::max_space_dimension().
    Variable v(Variable::max_space_dimension());

    // This is only to avoid a compiler warning.
    (void) v.id();

    // It is an error if the exception is not thrown.
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

/*!
  \brief Check reject expression from oversized variable.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000072
*/
bool
reject_expression_from_oversized_variable() {
  try {
    Variable v(Linear_Expression::max_space_dimension());
    // This is an invalid use of the constructor of a Linear_Expression:
    // it is illegal to (try to) build a linear expression with a dimensions
    // greater than Linear_Expression::max_space_dimension().
    Linear_Expression e(v);

   // It is an error if the exception is not thrown.
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

/*!
  \brief Check reject adding oversized variable to expression.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000077
*/
bool
reject_adding_oversized_variable_to_expression() {
  try {
    Variable v(Linear_Expression::max_space_dimension());
    // This is an invalid use of the constructor of a Linear_Expression:
    // it is illegal to (try to) build a linear expression with a dimensions
    // greater than Linear_Expression::max_space_dimension().
    Linear_Expression e;
    e += v;

    // It is an error if the exception is not thrown.
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
   }
  return false;
}

/*!
  \brief Check reject subtracting oversized variable from expression.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-000077
*/
bool
reject_subtracting_oversized_variable_from_expression() {
  try {
    Variable v(Linear_Expression::max_space_dimension());
    // This is an invalid use of the constructor of a Linear_Expression:
    // it is illegal to (try to) build a linear expression with a dimensions
    // greater than Linear_Expression::max_space_dimension().
    Linear_Expression e;
    e -= v;

    // It is an error if the exception is not thrown.
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
   }
  return false;
}

/*!
  \brief Check reject polyhedron above maximum dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001317
*/
bool
reject_polyhedron_above_maximum_dimension() {
  try {
    // This is an invalid use of the constructor of a polyhedron:
    // it is illegal to (try to) build a polyhedron with a dimensions
    // greater than C_Polyhedron::max_space_dimension().
    C_Polyhedron ph(C_Polyhedron::max_space_dimension() + 1);

    // It is an error if the exception is not thrown.
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

/*!
  \brief Check reject embedding above maximum dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001354
*/
bool
reject_embedding_above_maximum_dimension() {
  try {
    C_Polyhedron ph(1);
    // This is an invalid use of the method for adding dimensions:
    // it is illegal to (try to) embed a polyhedron into a vector space
    // whose dimension is greater than C_Polyhedron::max_space_dimension().
    ph.add_space_dimensions_and_embed(C_Polyhedron::max_space_dimension());

    // It is an error if the exception is not thrown.
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

/*!
  \brief Check reject projection above maximum dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001356
*/
bool
reject_projection_above_maximum_dimension() {
  try {
    C_Polyhedron ph(1);
    // This is an invalid use of the method for adding dimensions:
    // it is illegal to (try to) project a polyhedron into a vector space
    // whose dimension is greater than C_Polyhedron::max_space_dimension().
    ph.add_space_dimensions_and_project(C_Polyhedron::max_space_dimension());

    // It is an error if the exception is not thrown.
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

/*!
  \brief Check reject concatenation above maximum dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001355
*/
bool
reject_concatenation_above_maximum_dimension() {
  try {
    C_Polyhedron ph(C_Polyhedron::max_space_dimension(), EMPTY);
    // This is an invalid use of the method for concatenating polyhedra:
    // it is illegal to (try to) concatenate polyhedra if the resulting
    // vector space will have a dimension greater than
    // C_Polyhedron::max_space_dimension().
    ph.concatenate_assign(C_Polyhedron(1));

    // It is an error if the exception is not thrown.
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

/*!
  \brief Check reject expansion above maximum dimension.
  \return True when the stated verification or condition succeeds.
  @verifies PPL-SPEC-001358
*/
bool
reject_expansion_above_maximum_dimension() {
  try {
    C_Polyhedron ph(1);
    // This is an invalid use of the method for expanding space dimensions:
    // it is illegal to (try to) expand a space dimension if the resulting
    // vector space will have a dimension greater than
    // C_Polyhedron::max_space_dimension().
    ph.expand_space_dimension(Variable(0),
                              C_Polyhedron::max_space_dimension());

    // It is an error if the exception is not thrown.
  }
  catch (std::length_error& e) {
    nout << "length_error: " << e.what() << endl << endl;
    return true;
  }
  catch (...) {
    // It is an error if the wrong exception is thrown.
  }
  return false;
}

} // namespace

BEGIN_MAIN
  DO_TEST(reject_variable_at_maximum_dimension);
  DO_TEST(reject_expression_from_oversized_variable);
  DO_TEST(reject_adding_oversized_variable_to_expression);
  DO_TEST(reject_subtracting_oversized_variable_from_expression);
  DO_TEST(reject_polyhedron_above_maximum_dimension);
  DO_TEST(reject_embedding_above_maximum_dimension);
  DO_TEST(reject_projection_above_maximum_dimension);
  DO_TEST(reject_concatenation_above_maximum_dimension);
  DO_TEST(reject_expansion_above_maximum_dimension);
END_MAIN

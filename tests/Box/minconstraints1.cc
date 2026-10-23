/* Test Box<T>::minimized_constraints().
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

namespace {

/*! @verifies PPL-SPEC-001031 */
bool
minimized_constraints_merge_opposing_bounds_into_equality() {
  Variable A(0);
  Variable B(1);

  TBox box(2);
  box.add_constraint(A >= 1);
  box.add_constraint(B >= 0);
  box.add_constraint(B <= 3);
  box.add_constraint(A >= -3);
  box.add_constraint(A <= 1);

  print_constraints(box, "*** box ***");

  const Constraint_System cs = box.minimized_constraints();

  using namespace IO_Operators;
  nout << "*** box.minimized_constraints() ***" << endl;

  dimension_type num_constraints = 0;
  for (Constraint_System::const_iterator i = cs.begin(),
         iend = cs.end(); i != iend; ++i) {
    nout << *i << endl;
    ++num_constraints;
  }

  nout << "num_constraints == " << num_constraints << endl;

  C_Polyhedron ph_box(cs);
  C_Polyhedron known_result(2);
  known_result.add_constraint(A == 1);
  known_result.add_constraint(B >= 0);
  known_result.add_constraint(B <= 3);

  bool ok = (num_constraints == 3 && known_result == ph_box);

  return ok;
}

/*! @verifies PPL-SPEC-001031 */
bool
zero_dimensional_universe_has_no_minimized_constraints() {
  TBox box(0, UNIVERSE);

  print_constraints(box, "*** box ***");

  const Constraint_System cs = box.minimized_constraints();

  using namespace IO_Operators;
  nout << "*** box.minimized_constraints() ***" << endl;

  dimension_type num_constraints = 0;
  for (Constraint_System::const_iterator i = cs.begin(),
         iend = cs.end(); i != iend; ++i) {
    nout << *i << endl;
    ++num_constraints;
  }

  nout << "num_constraints == " << num_constraints << endl;

  return num_constraints == 0;
}

} // namespace


namespace {
dimension_type exported_constraint_count(const Constraint_System& rows) {
  dimension_type count=0;for (Constraint_System::const_iterator i=rows.begin(),end=rows.end();i!=end;++i)++count;
  return count;
}
/*! @verifies PPL-SPEC-001031 */
bool minimized_exports_preserve_every_finite_endpoint_and_singleton_equality() {
  const Variable A(0),B(1);
  for (bool open_lower : {false,true}) for (bool open_upper : {false,true}) {
    TBox input(3);input.add_constraint(open_lower ? 2*A>-3 : 2*A>=-3);
    input.add_constraint(open_upper ? 2*A<5 : 2*A<=5);input.add_constraint(2*B==1);
    const TBox before(input);const Constraint_System rows=input.minimized_constraints();
    NNC_Polyhedron expected(3);expected.add_constraint(open_lower ? 2*A>-3 : 2*A>=-3);
    expected.add_constraint(open_upper ? 2*A<5 : 2*A<=5);expected.add_constraint(2*B==1);
    unsigned equalities=0,strict=0;
    for (Constraint_System::const_iterator i=rows.begin(),end=rows.end();i!=end;++i) {
      if (i->is_equality())++equalities;
      if (i->is_strict_inequality())++strict;
    }
    if (NNC_Polyhedron(rows)!=expected || exported_constraint_count(rows)!=3
        || equalities!=1 || strict!=unsigned(open_lower)+unsigned(open_upper)
        || input!=before || rows.space_dimension()!=3)return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001031 */
bool minimized_unbounded_tail_exports_do_not_create_a_missing_endpoint() {
  const Variable A(0),B(1);
  for (bool lower : {false,true}) for (bool open : {false,true}) {
    TBox input(3);NNC_Polyhedron expected(3);
    const Constraint bound=lower ? (open ? 2*A>-3 : 2*A>=-3) : (open ? 2*A<5 : 2*A<=5);
    input.add_constraint(bound);input.add_constraint(2*B==-1);
    expected.add_constraint(bound);expected.add_constraint(2*B==-1);
    const Constraint_System rows=input.minimized_constraints();
    if (NNC_Polyhedron(rows)!=expected || exported_constraint_count(rows)!=2
        || rows.space_dimension()!=3 || !input.OK())return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001031 */
bool minimized_export_histories_release_cut_and_project_the_literal_frame() {
  const Variable A(0),B(1);
  TBox input(3);input.add_constraint(A>=-1);input.add_constraint(A<=2);input.add_constraint(2*B==1);
  const Constraint_System first=input.minimized_constraints();
  NNC_Polyhedron first_expected(3);first_expected.add_constraint(A>=-1);
  first_expected.add_constraint(A<=2);first_expected.add_constraint(2*B==1);
  if (NNC_Polyhedron(first)!=first_expected)return false;
  input.unconstrain(A);input.add_constraint(A>-2);
  const Constraint_System second=input.minimized_constraints();
  NNC_Polyhedron second_expected(3);second_expected.add_constraint(A>-2);second_expected.add_constraint(2*B==1);
  if (NNC_Polyhedron(second)!=second_expected || exported_constraint_count(second)!=2)return false;
  input.remove_space_dimensions(Variables_Set(B));
  const Constraint_System third=input.minimized_constraints();NNC_Polyhedron third_expected(2);
  third_expected.add_constraint(A>-2);
  return NNC_Polyhedron(third)==third_expected && third.space_dimension()==2
    && exported_constraint_count(third)==1 && input.OK();
}
/*! @verifies PPL-SPEC-001031 */
bool minimized_empty_and_universe_exports_keep_their_ambient_dimension() {
  for (dimension_type dim : {0U,1U,3U}) for (Degenerate_Element kind : {EMPTY,UNIVERSE}) {
    TBox input(dim,UNIVERSE);if (kind==EMPTY)input.add_constraint(Linear_Expression(0)==1);
    const Constraint_System rows=input.minimized_constraints(),ordinary=input.constraints();
    const NNC_Polyhedron expected(dim,kind);
    if (NNC_Polyhedron(rows)!=expected || NNC_Polyhedron(ordinary)!=expected
        || rows.space_dimension()!=dim || ordinary.space_dimension()!=dim
        || exported_constraint_count(rows)!=(kind==EMPTY ? 1U : 0U) || !input.OK())return false;
  }
  return true;
}
} // namespace

BEGIN_MAIN
  DO_TEST(minimized_constraints_merge_opposing_bounds_into_equality);
  DO_TEST(zero_dimensional_universe_has_no_minimized_constraints);
  DO_TEST(minimized_exports_preserve_every_finite_endpoint_and_singleton_equality);
  DO_TEST(minimized_unbounded_tail_exports_do_not_create_a_missing_endpoint);
  DO_TEST(minimized_export_histories_release_cut_and_project_the_literal_frame);
  DO_TEST(minimized_empty_and_universe_exports_keep_their_ambient_dimension);
END_MAIN

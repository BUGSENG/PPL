/* Test integral-supported strict MIP admission.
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
#include <ranges>
#include "throw_on_allocation.hh"
#include <sstream>
#include <iterator>
#include <vector>
namespace {

/*! @verifies PPL-SPEC-001668
    @verifies PPL-SPEC-001671 */
bool strict_rows_match_integer_arithmetic() {
  Variable x(0),y(1);Variables_Set integers(x);
  for(int a : {-3,-2,-1,1,2,3})for(int b=-4;b<=4;++b) {
    Constraint c=a*x+b>0;MIP_Problem m(2);m.add_to_integer_space_dimensions(integers);m.add_constraint(c);
    const Constraint& closed=*m.constraints_begin();
    if(closed.is_strict_inequality())return false;
    for(int k=-8;k<=8;++k) {
      C_Polyhedron p(1);p.add_constraint(closed);
      const bool accepts=p.relation_with(point(k*x)).implies(Poly_Gen_Relation::subsumes());
      if(accepts!=(a*k+b>0))return false;
    }
  }
  // Trailing ambient coordinates do not participate in strict support.
  Linear_Expression e(x);e.set_space_dimension(12);
  MIP_Problem sparse(12);sparse.add_to_integer_space_dimensions(integers);sparse.add_constraint(e>0);
  return sparse.is_satisfiable();
}
/*! @verifies PPL-SPEC-001668
    @verifies PPL-SPEC-001469 */
bool strict_construction_and_canonical_views() {
  Variable x(0);Variables_Set integers(x);
  for(auto mode : {MINIMIZATION,MAXIMIZATION}) {
    std::vector<Constraint> rows{x>0,x<3};
    // Copies share the cursor: any preliminary traversal consumes the range.
    struct Input {
      using value_type = Constraint;
      using difference_type = std::ptrdiff_t;
      using pointer = const Constraint*;
      using reference = const Constraint&;
      using iterator_category = std::input_iterator_tag;
      const std::vector<Constraint>* rows;
      std::size_t* cursor;
      bool end;
      reference operator*() const { return rows->at(*cursor); }
      pointer operator->() const { return &operator*(); }
      Input& operator++() { ++*cursor; return *this; }
      void operator++(int) { ++*this; }
      bool operator==(const Input& other) const {
        return rows == other.rows
          && (end ? rows->size() : *cursor)
               == (other.end ? rows->size() : *other.cursor);
      }
    };
    static_assert(std::input_iterator<Input>);
    const auto rejected = [&](dimension_type dim,
                              const std::vector<Constraint>& input,
                              const Variables_Set& selected,
                              const Linear_Expression& objective,
                              bool length) {
      std::size_t position = 0;
      try {
        MIP_Problem invalid(dim,Input{&input,&position,false},
                           Input{&input,&position,true},selected,objective,mode);
      } catch (const std::length_error&) { return length; }
        catch (const std::invalid_argument&) { return !length; }
      return false;
    };
    const std::vector<Constraint> late{x>=0,Variable(1)>0};
    if (!rejected(0,rows,integers,x,false)
        || !rejected(MIP_Problem::max_space_dimension()+1,rows,Variables_Set(),x,true)
        || !rejected(1,rows,integers,Variable(1),false)
        || !rejected(1,late,integers,x,false)
        || !rejected(2,late,integers,x,false)
        || !rejected(1,rows,Variables_Set(),x,false)) return false;
    const std::vector<Constraint> closed{x>=0,x<=1};
    std::size_t closed_cursor = 0;
    MIP_Problem closed_model(1,Input{&closed,&closed_cursor,false},
                            Input{&closed,&closed_cursor,true},integers,x,mode);
    if (!closed_model.is_satisfiable() || closed_cursor!=closed.size()) return false;
    std::size_t cursor = 0;
    MIP_Problem m(1,Input{&rows,&cursor,false},Input{&rows,&cursor,true},integers,x,mode);
    if (cursor != rows.size()) return false;
    if(m.solve()!=OPTIMIZED_MIP_PROBLEM)return false;
    Coefficient n,d;m.optimal_value(n,d);if(n!=(mode==MINIMIZATION?1:2)*d)return false;
    for (auto& constraint :
         std::ranges::subrange(m.constraints_begin(),
                               m.constraints_end())) {
      if (constraint.is_strict_inequality()) return false;
    }
    std::ostringstream out;m.ascii_dump(out);std::istringstream input(out.str());MIP_Problem copy;
    if(!copy.ascii_load(input)||copy.solve()!=OPTIMIZED_MIP_PROBLEM)return false;
    Coefficient cn,cd;copy.optimal_value(cn,cd);if(n*cd!=cn*d)return false;
  }
  // Constants have empty support, including through non-integer constructors.
  const Constraint yes=0*x+1>0,no=0*x>0;
  for(bool truth : {false,true}) {
    const Constraint c=truth?yes:no;MIP_Problem single(1);single.add_constraint(c);
    if(single.is_satisfiable()!=truth)return false;
    std::vector<Constraint> rows{c};MIP_Problem range(1,rows.begin(),rows.end());
    if(range.is_satisfiable()!=truth)return false;
    Constraint_System cs;cs.insert(c);MIP_Problem system(1,cs);
    if(system.is_satisfiable()!=truth)return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001668
    @verifies PPL-SPEC-001472 */
bool bulk_admission_and_cached_states() {
  Variable x(0),y(1);Variables_Set ints(x);
  MIP_Problem m(2);m.add_to_integer_space_dimensions(ints);m.add_constraint(x>=0);m.add_constraint(x<=3);m.set_objective_function(x);
  if(m.solve()!=OPTIMIZED_MIP_PROBLEM)return false;
  Constraint_System supported;supported.insert(x>0);supported.insert(x<3);supported.insert(y==0);m.add_constraints(supported);
  if(m.solve()!=OPTIMIZED_MIP_PROBLEM)return false;
  Coefficient n,d;m.optimal_value(n,d);if(n!=2*d)return false;
  std::ostringstream before;m.ascii_dump(before);Constraint_System bad;bad.insert(x<2);bad.insert(y>0);bool rejected=false;
  try{m.add_constraints(bad);}catch(const std::invalid_argument&){rejected=true;}
  std::ostringstream after;m.ascii_dump(after);if(!rejected||after.str()!=before.str())return false;
  bool bad_single=false;try{m.add_constraint(y<1);}catch(const std::invalid_argument&){bad_single=true;}if(!bad_single)return false;
  MIP_Problem impossible(2);impossible.add_to_integer_space_dimensions(ints);impossible.add_constraint(x==0);impossible.add_constraint(x>=1);
  if(impossible.is_satisfiable())return false;impossible.add_constraint(x<2);impossible.add_constraints(supported);
  return !impossible.is_satisfiable();
}
/*! @verifies PPL-SPEC-001668
    @verifies PPL-SPEC-001671 */
bool reduced_constants_and_argument_guards() {
  Variable x(0),y(1);Variables_Set ints(x);MIP_Problem m(1);m.add_to_integer_space_dimensions(ints);
  // The constraint normalizer itself needs a representable constant magnitude.
#if defined(PPL_COEFFICIENT_BITS) && PPL_COEFFICIENT_BITS == 8
  const int constant = -127;
#else
  const int constant = -128;
#endif
  // Divide before adjusting the strict threshold; both rows require x >= 43.
  Linear_Expression e(3*x);e.set_inhomogeneous_term(Coefficient(constant));m.add_constraint(e>0);m.set_objective_function(x);m.set_optimization_mode(MINIMIZATION);
  if(m.solve()!=OPTIMIZED_MIP_PROBLEM)return false;Coefficient n,d;m.optimal_value(n,d);if(n!=43*d)return false;
  bool rejected=false;try{m.add_constraint(y>0);}catch(const std::invalid_argument&){rejected=true;}
  if(!rejected)return false;
  for(bool selected : {false,true}) {
    std::vector<Constraint> rows{y>0};bool failed=false;
    try{if(selected){MIP_Problem bad(1,rows.begin(),rows.end(),ints);}else{MIP_Problem bad(1,rows.begin(),rows.end());}}
    catch(const std::invalid_argument&){failed=true;}if(!failed)return false;
  }
  return true;
}
/*! @verifies PPL-SPEC-001668
    @verifies PPL-SPEC-001671 */
bool strict_admission_allocation_failures() {
  const Variable x(0), y(1);
  const Variables_Set integers(x);
  MIP_Problem source(2);
  source.add_to_integer_space_dimensions(integers);
  source.add_constraint(x >= 0);
  source.add_constraint(x <= 3);
  source.set_objective_function(x);
  if (source.solve() != OPTIMIZED_MIP_PROBLEM) return false;
  const Constraint strict = x < 3;
  Constraint_System rows;
  rows.insert(x > 0);
  rows.insert(strict);
  rows.insert(y == 0);
  for (bool bulk : {false, true}) {
    bool completed = false, failed = false;
    for (long site = 0; site != 4096 && !completed; ++site) {
      MIP_Problem model(source);
      Test_Allocation::countdown = site;
      try {
        if (bulk) model.add_constraints(rows);
        else model.add_constraint(strict);
        completed = true;
      } catch (const std::bad_alloc&) {
        failed = true;
      } catch (...) {
        Test_Allocation::countdown = -1;
        throw;
      }
      Test_Allocation::countdown = -1;
      if (!model.OK()) return false;
      // Rebuild from the actual retained prefix, bypassing cached answers.
      MIP_Problem oracle(2, model.constraints_begin(), model.constraints_end(),
                         integers, x, MAXIMIZATION);
      if (model.solve() != OPTIMIZED_MIP_PROBLEM
          || oracle.solve() != OPTIMIZED_MIP_PROBLEM) return false;
      Coefficient mn, md, on, od;
      model.optimal_value(mn, md);
      oracle.optimal_value(on, od);
      if (mn * od != on * md) return false;
      if (completed && mn != 2 * md) return false;
    }
    if (!completed || !failed) return false;
  }
  return true;
}
} // namespace
BEGIN_MAIN
DO_TEST(strict_rows_match_integer_arithmetic);
DO_TEST(strict_construction_and_canonical_views);
DO_TEST(bulk_admission_and_cached_states);
DO_TEST(reduced_constants_and_argument_guards);
DO_TEST(strict_admission_allocation_failures);
END_MAIN

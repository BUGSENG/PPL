/* Exact strict mixed-integer queries.
 Test exact feasibility of strict mixed-integer systems.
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





#ifndef PPL_TEST_STRICT_MIP_HH
#define PPL_TEST_STRICT_MIP_HH
#include "ppl_test.hh"
#include <random>
#include <sstream>
#include <vector>
namespace strict_mip_test {
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
inline void require(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
template<class T>std::string dump(const T& object) {
  std::ostringstream out;object.ascii_dump(out);return out.str();
}
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
inline mpz_class integer(Coefficient_traits::const_reference value) {
  mpz_class result;(void)assign_r(result,value,ROUND_NOT_NEEDED);return result;
}
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
inline mpq_class coordinate(const Generator& point, dimension_type index) {
  mpq_class value(integer(point.coefficient(Variable(index))),integer(point.divisor()));
  value.canonicalize();return value;
}
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
inline mpq_class evaluate(const Linear_Expression& expression,const Generator& p) {
  mpq_class result(integer(expression.inhomogeneous_term()));
  for(dimension_type j=0;j<expression.space_dimension();++j)
    result += mpq_class(integer(expression.coefficient(Variable(j))))*coordinate(p,j);
  return result;
}
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
inline void validate_point(const Constraint_System& cs,const Variables_Set& integers,
                           const Generator& p,bool closed=false) {
  require(p.space_dimension()==cs.space_dimension(),"witness ambient dimension");
  require(closed?p.is_closure_point():p.is_point(),"witness generator kind");
  for(dimension_type j:integers)require(coordinate(p,j).get_den()==1,"integer witness coordinate");
  for(const Constraint& c:cs) {
    const mpq_class value=evaluate(Linear_Expression(c.expression()),p);
    require(c.is_equality()?value==0:c.is_strict_inequality()&&!closed?value>0:value>=0,
            "witness satisfies original row");
  }
  require(p.OK(),"valid returned generator");
}
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
inline Constraint_System fixture(unsigned kind,dimension_type n=2) {
  Constraint_System cs;cs.set_space_dimension(n);const Variable z(0),y(1);
  cs.insert(z>=0);cs.insert(z<=1);cs.insert(y>0);cs.insert(y<z);
  if(kind==1)cs.insert(z==0);
  if(kind==2){cs.clear();cs.set_space_dimension(n);cs.insert(z>=0);cs.insert(z<=1);cs.insert(y>0);}
  if(kind==3){cs.clear();cs.set_space_dimension(n);cs.insert(z>=0);cs.insert(z<=1);cs.insert(y>=0);cs.insert(y<=z);}
  return cs;
}
// All integer coordinates supplied to this oracle are bounded in [-2,2]
// by the fixtures. Each continuous fiber uses independent NNC operations.
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
template<class Visitor>void enumerate_fibers(const Constraint_System& cs,
                                             const Variables_Set& integers,
                                             Visitor visitor) {
  std::vector<dimension_type> indices(integers.begin(),integers.end());
  std::vector<int> values(indices.size(),-2);
  for(;;) {
    NNC_Polyhedron p(cs);
    for(size_t j=0;j<indices.size();++j)p.add_constraint(Variable(indices[j])==values[j]);
    visitor(p);
    size_t j=0;while(j<values.size()&&values[j]==2){values[j]=-2;++j;}
    if(j==values.size())break;
    ++values[j];
  }
}
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
inline bool reference_feasible(const Constraint_System& cs,const Variables_Set& integers) {
  bool result=false;enumerate_fibers(cs,integers,[&](const NNC_Polyhedron& p){result|=!p.is_empty();});return result;
}
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
inline void witness_case(const Constraint_System& cs,const Variables_Set& integers,bool expected) {
  const std::string input=dump(cs),selected=dump(integers);
  Generator witness(point(3*Variable(0)));const std::string entry=dump(witness);
  require(is_mixed_integer_satisfiable(cs,integers,witness)==expected,"feasibility answer");
  require(is_mixed_integer_satisfiable(cs,integers)==expected,"Boolean query agreement");
  if(expected)validate_point(cs,integers,witness);
  else require(dump(witness)==entry,"false preserves witness representation");
  require(dump(cs)==input&&dump(integers)==selected,"feasibility inputs preserved");
}
}

namespace strict_mip_test {
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
using Status=Mixed_Integer_Optimization_Status;
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
struct Answer {Status status;mpq_class value=0;};
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
inline Answer reference_optimization(const Constraint_System& cs,const Variables_Set& integers,
                                     const Linear_Expression& f,Optimization_Mode mode) {
  Answer result{Status::INFEASIBLE};
  enumerate_fibers(cs,integers,[&](const NNC_Polyhedron& p){
    if(p.is_empty()||result.status==Status::UNBOUNDED)return;
    if(!(mode==MAXIMIZATION?p.bounds_from_above(f):p.bounds_from_below(f))){result.status=Status::UNBOUNDED;return;}
    Coefficient n,d;bool attained=false;
    require(mode==MAXIMIZATION?p.maximize(f,n,d,attained):p.minimize(f,n,d,attained),"fiber bound exists");
    mpq_class value(integer(n),integer(d));value.canonicalize();
    if(result.status==Status::INFEASIBLE||(mode==MAXIMIZATION?value>result.value:value<result.value))result={attained?Status::ATTAINED:Status::UNATTAINED,value};
    else if(value==result.value&&attained)result.status=Status::ATTAINED;
  });return result;
}
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
inline void validate_extremum(const Constraint_System& cs,const Variables_Set& integers,
                              const Linear_Expression& f,Status status,
                              Coefficient_traits::const_reference n,
                              Coefficient_traits::const_reference d,const Generator& p) {
  require(d>0,"positive value denominator");
  validate_point(cs,integers,p,status==Status::UNATTAINED);
  mpq_class value(integer(n),integer(d));value.canonicalize();require(evaluate(f,p)==value,"exact extremum value");
  if(status==Status::UNATTAINED){NNC_Polyhedron fiber(cs);
    for(dimension_type j:integers)fiber.add_constraint(p.divisor()*Variable(j)==p.coefficient(Variable(j)));
    require(!fiber.is_empty(),"limit has a nonempty original integer fiber");}
}
/* @verifies PPL-SPEC-001669
   @verifies PPL-SPEC-001680
   @verifies PPL-SPEC-001682 */
inline void optimization_case(const Constraint_System& cs,const Variables_Set& integers,
                              const Linear_Expression& f,Optimization_Mode mode,
                              Status expected,const mpq_class& value=mpq_class(0)) {
  const auto input=dump(cs),selected=dump(integers),objective=dump(f);
  Coefficient n=53,d=7;Generator p(point(3*Variable(0)));const auto entry=dump(p);
  const auto status=optimize_mixed_integer(cs,integers,f,mode,n,d,p);require(status==expected,"optimization status");
  if(status==Status::ATTAINED||status==Status::UNATTAINED){validate_extremum(cs,integers,f,status,n,d,p);mpq_class actual(integer(n),integer(d));actual.canonicalize();require(actual==value,"independent bound");}
  else require(n==53&&d==7&&dump(p)==entry,"terminal status preserves all outputs");
  require(dump(cs)==input&&dump(integers)==selected&&dump(f)==objective,"optimization inputs preserved");
}
}

#endif

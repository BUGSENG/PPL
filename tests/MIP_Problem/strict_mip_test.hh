/* Exact strict mixed-integer queries.
 Test exact feasibility of strict mixed-integer systems.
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





#ifndef PPL_TEST_STRICT_MIP_HH
#define PPL_TEST_STRICT_MIP_HH
#include "ppl_test.hh"
#include <random>
#include <sstream>
#include <vector>
namespace strict_mip_test {
inline void require(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}
template<class T>std::string dump(const T& object) {
  std::ostringstream out;object.ascii_dump(out);return out.str();
}
inline mpz_class integer(Coefficient_traits::const_reference value) {
  mpz_class result;(void)assign_r(result,value,ROUND_NOT_NEEDED);return result;
}
inline mpq_class coordinate(const Generator& point, dimension_type index) {
  mpq_class value(integer(point.coefficient(Variable(index))),integer(point.divisor()));
  value.canonicalize();return value;
}
inline mpq_class evaluate(const Linear_Expression& expression,const Generator& p) {
  mpq_class result(integer(expression.inhomogeneous_term()));
  for(dimension_type j=0;j<expression.space_dimension();++j)
    result += mpq_class(integer(expression.coefficient(Variable(j))))*coordinate(p,j);
  return result;
}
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
inline bool reference_feasible(const Constraint_System& cs,const Variables_Set& integers) {
  bool result=false;enumerate_fibers(cs,integers,[&](const NNC_Polyhedron& p){result|=!p.is_empty();});return result;
}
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
#endif

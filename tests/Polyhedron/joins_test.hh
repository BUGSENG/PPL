/* Test constraint-description polyhedral approximations.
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

#ifndef PPL_TEST_POLYHEDRAL_JOINS_HH
#define PPL_TEST_POLYHEDRAL_JOINS_HH
#include "ppl_test.hh"
#include <utility>
#include <vector>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>

namespace joins_test {
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
inline void require(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
template<class P> std::string dump(const P& p) {
  std::ostringstream s; p.ascii_dump(s); return s.str();
}
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
inline std::vector<Constraint> rows(const Constraint_System& cs) {
  std::vector<Constraint> result;
  for (const Constraint& c : cs) {
    if (c.is_tautological()) continue;
    if (c.is_equality()) {
      const Linear_Expression e(c.expression());
      result.push_back(e >= 0); result.push_back(e <= 0);
    } else result.push_back(c);
  }
  return result;
}
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
template<class P> P reference_envelope(P x, P y) {
  const auto xs = rows(x.constraints()), ys = rows(y.constraints());
  if (x.is_empty()) return y;
  if (y.is_empty()) return x;
  Constraint_System kept; kept.set_space_dimension(x.space_dimension());
  for (const Constraint& c : xs)
    if (y.relation_with(c).implies(Poly_Con_Relation::is_included())) kept.insert(c);
  for (const Constraint& c : ys)
    if (x.relation_with(c).implies(Poly_Con_Relation::is_included())) kept.insert(c);
  return P(std::move(kept));
}
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
template<class P> P interval(dimension_type n, int lower, int upper,
                             bool lower_open = false, bool upper_open = false) {
  const Variable x(0); P result(n);
  if (lower_open) result.add_constraint(x > lower);
  else result.add_constraint(x >= lower);
  if (upper_open) result.add_constraint(x < upper);
  else result.add_constraint(x <= upper);
  return result;
}
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
template<class P> P box(dimension_type n, int lower, int upper) {
  P result(n);
  for (dimension_type i = 0; i < n; ++i) {
    result.add_constraint(Variable(i) >= lower);
    result.add_constraint(Variable(i) <= upper);
  }
  return result;
}
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
struct Envelope {
  /* @verifies PPL-SPEC-001672
     @verifies PPL-SPEC-001677 */
  template<class P> void operator()(P& x, const P& y) const { x.envelope_assign(y); }
};
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
template<class P, class Action, class Oracle>
void check_operation(const P& entry_x, const P& entry_y, const P& literal,
                     Action action, Oracle oracle) {
  P x(entry_x), y(entry_y), saved_source(entry_y), expected(literal);
  const P reference = oracle(P(entry_x), P(entry_y));
  action(x, y);
  require(x == expected, "literal approximation");
  require(x == reference, "independent public support reference");
  require(y == saved_source, "source value preserved");
  require(x.OK() && y.OK(), "valid result and source");
  P reverse(entry_y), reverse_source(entry_x);
  action(reverse, reverse_source);
  require(reverse == x, "symmetric approximation");
  P self(entry_x); const std::string before = dump(self);
  action(self, self);
  require(dump(self) == before, "self application performs no cache work");
  std::istringstream in(dump(x)); P loaded(x.space_dimension(), EMPTY);
  require(loaded.ascii_load(in) && loaded == x, "reloadable result");
}
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
template<class P> void check_envelope(const P& x, const P& y, const P& literal) {
  check_operation(x, y, literal, Envelope{},
    [](P a, P b) { return reference_envelope(a, b); });
}
} // namespace joins_test
namespace joins_test {
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
struct Weak_Join {
  /* @verifies PPL-SPEC-001672
     @verifies PPL-SPEC-001677 */
  template<class P> void operator()(P& x,const P& y) const { x.weak_join_assign(y); }
};
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
inline mpz_class integer(const Coefficient& c) {
  mpz_class result;assign_r(result,c,ROUND_NOT_NEEDED);return result;
}
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
struct Constraint_Less {
  /* @verifies PPL-SPEC-001672
     @verifies PPL-SPEC-001677 */
  bool operator()(const Constraint& a,const Constraint& b)const{return compare(a,b)<0;}
};
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
template<class P>P reference_weak_join(P x,P y) {
  const auto xs=rows(x.constraints()),ys=rows(y.constraints());
  if(x.is_empty())return y;if(y.is_empty())return x;
  std::set<Constraint,Constraint_Less> directions;
  for(const auto* rs:{&xs,&ys})for(const auto& c:*rs) {
    Linear_Expression e(c.expression());e.set_inhomogeneous_term(0);
    if(!e.all_homogeneous_terms_are_zero())directions.insert(e>=0);
  }
  Constraint_System kept;kept.set_space_dimension(x.space_dimension());
  for(const Constraint& c:directions) {
    const Linear_Expression e(c.expression());Coefficient xn,xd,yn,yd;bool xi,yi;
    if(!x.minimize(e,xn,xd,xi)||!y.minimize(e,yn,yd,yi))continue;
    mpq_class xv(integer(xn),integer(xd)),yv(integer(yn),integer(yd));xv.canonicalize();yv.canonicalize();
    const bool take_x=xv<=yv;const Coefficient& n=take_x?xn:yn;const Coefficient& d=take_x?xd:yd;
    const bool included=(xv<=yv&&xi)||(yv<=xv&&yi);
    kept.insert(included?Constraint(d*e>=n):Constraint(d*e>n));
  }
  return P(std::move(kept));
}
/* @verifies PPL-SPEC-001672
   @verifies PPL-SPEC-001677 */
template<class P>void check_weak(const P& x,const P& y,const P& expected) {
  check_operation(x,y,expected,Weak_Join{},[](P a,P b){return reference_weak_join(a,b);});
  P weak(x),env(x),source(y);weak.weak_join_assign(source);
  source=P(y);env.envelope_assign(source);
  require(env.contains(weak),"weak join refines the same-description envelope");
}
} // namespace joins_test

#endif

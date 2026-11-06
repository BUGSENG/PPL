/* Test constraint-description polyhedral approximations.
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

#ifndef PPL_TEST_POLYHEDRAL_JOINS_HH
#define PPL_TEST_POLYHEDRAL_JOINS_HH
#include "ppl_test.hh"
#include <vector>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>

namespace joins_test {
inline void require(bool value, const char* message) {
  if (!value) throw std::runtime_error(message);
}
template<class P> std::string dump(const P& p) {
  std::ostringstream s; p.ascii_dump(s); return s.str();
}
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
template<class P> P reference_envelope(P x, P y) {
  const auto xs = rows(x.constraints()), ys = rows(y.constraints());
  if (x.is_empty()) return y;
  if (y.is_empty()) return x;
  Constraint_System kept; kept.set_space_dimension(x.space_dimension());
  for (const Constraint& c : xs)
    if (y.relation_with(c).implies(Poly_Con_Relation::is_included())) kept.insert(c);
  for (const Constraint& c : ys)
    if (x.relation_with(c).implies(Poly_Con_Relation::is_included())) kept.insert(c);
  return P(kept, Recycle_Input());
}
template<class P> P interval(dimension_type n, int lower, int upper,
                             bool lower_open = false, bool upper_open = false) {
  const Variable x(0); P result(n);
  if (lower_open) result.add_constraint(x > lower);
  else result.add_constraint(x >= lower);
  if (upper_open) result.add_constraint(x < upper);
  else result.add_constraint(x <= upper);
  return result;
}
template<class P> P box(dimension_type n, int lower, int upper) {
  P result(n);
  for (dimension_type i = 0; i < n; ++i) {
    result.add_constraint(Variable(i) >= lower);
    result.add_constraint(Variable(i) <= upper);
  }
  return result;
}
struct Envelope {
  template<class P> void operator()(P& x, const P& y) const { x.envelope_assign(y); }
};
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
template<class P> void check_envelope(const P& x, const P& y, const P& literal) {
  check_operation(x, y, literal, Envelope{},
    [](P a, P b) { return reference_envelope(a, b); });
}
} // namespace joins_test
#endif

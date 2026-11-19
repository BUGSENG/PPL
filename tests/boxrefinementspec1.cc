/* Box constraint and congruence refinement contracts.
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

#include "boxallocationfixture.hh"
#include "ppl_test.hh"
#include "boxrefinementoracle.hh"
#include <stdexcept>
#include <cmath>
#include <cfenv>
#include <limits>

namespace {

using namespace Box_Refinement_Oracle;

/*! @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020 */
bool
propagation_result_statuses() {
  using Implementation::Boxes::propagate_constraint_check_result;
  const Result relations[] = {V_EQ, V_LT, V_GT, V_NE, V_LE, V_GE, V_LGE};
  for (Ternary entry : {T_NO, T_MAYBE, T_YES}) {
    for (Result_Class kind : {VC_MINUS_INFINITY, VC_PLUS_INFINITY}) {
      for (Result relation : relations) {
        for (Result qualifier : {V_EMPTY, V_OVERFLOW, V_UNREPRESENTABLE}) {
          Ternary open = entry;
          const Result status =
            static_cast<Result>(kind) | relation | qualifier;
          if (!propagate_constraint_check_result(status, open) ||
              open != entry) {
            return false;
          }
        }
      }
    }
    for (Result status : {V_EQ, V_LT, V_GT, V_LE, V_GE}) {
      Ternary open = entry;
      const Ternary expected =
        status == V_LT || status == V_GT                      ? T_YES
        : (status == V_LE || status == V_GE) && entry == T_NO ? T_MAYBE
                                                              : entry;
      if (propagate_constraint_check_result(status, open) ||
          open != expected) {
        return false;
      }
    }
    for (Result status : {V_UNKNOWN_NEG_OVERFLOW, V_UNKNOWN_POS_OVERFLOW}) {
      Ternary open = entry;
      if (!propagate_constraint_check_result(status, open) || open != entry) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001016 */
bool
optimal_constraints() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& entry : models(n)) {
      for (unsigned selected = 0; selected < (n ? n : 1); ++selected) {
        for (int coefficient : {-3, -1, 0, 1, 2}) {
          for (int b : {-3, -1, 0, 1, 4}) {
            for (unsigned relation = 0; relation < 3; ++relation) {
              Linear c{std::vector<int>(n), b, relation};
              if (n) {
                c.a[selected] = coefficient;
              }
              const Constraint descriptor = constraint(c);
              const std::string saved = record(descriptor);
              const Product expected = exact_hull(entry, {c});
              for (bool classified : {false, true}) {
                Rational_Box x = box(entry, classified);
                x.add_constraint(descriptor);
                if (!x.OK() || !same(observe(x), expected) ||
                    record(descriptor) != saved) {
                  return false;
                }
              }
            }
          }
        }
      }
    }
  }
  return !Rational_Box::can_recycle_constraint_systems();
}

/*! @verifies PPL-SPEC-001016
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020 */
bool
endpoint_profiles() {
  using Closed_Box = Box<Integer_Interval>;
  const Linear lower{{3}, -1, 1}, upper{{-3}, 2, 1}, equal{{3}, -1, 0};
  Closed_Box x(1);
  x.add_constraint(constraint(lower));
  x.add_constraint(constraint(upper));
  if (!x.OK() || !same(observe(x), Product{{bounded(0, 1)}, false})) {
    return false;
  }
  Closed_Box singleton(1);
  singleton.add_constraint(constraint(equal));
  if (!same(observe(singleton), Product{{bounded(0, 1)}, false})) {
    return false;
  }
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    Closed_Box v(1, kind);
    const Linear strict{{1}, 0, 2};
    try {
      v.add_constraint(constraint(strict));
      return false;
    } catch (const std::invalid_argument&) {
    }
    if (v.space_dimension() != 1 || !v.OK()) {
      return false;
    }
  }
  Closed_Box refined(1);
  refined.refine_with_constraint(constraint({{1}, 0, 2}));
  if (!same(observe(refined), Product{{ray(0, true, false)}, false})) {
    return false;
  }
  Closed_Box propagated(1);
  propagated.propagate_constraint(constraint({{-1}, 2, 2}));
  if (!same(observe(propagated), Product{{ray(2, false, false)}, false})) {
    return false;
  }
  for (int b : {-1, 0, 1}) {
    for (unsigned relation = 0; relation < 3; ++relation) {
      const Linear c{{}, b, relation};
      Closed_Box v(0);
      v.add_constraint(constraint(c));
      if (!same(observe(v), exact_hull(Product{{}, false}, {c}))) {
        return false;
      }
    }
  }
  using Native_Box = Box<Interval<int, Rational_Interval_Info>>;
  Native_Box native(1);
  Interval<int, Rational_Interval_Info> interval(-2);
  interval.join_assign(2);
  native.set_interval(Variable(0), interval);
  native.add_constraint(constraint(lower));
  native.add_constraint(constraint(upper));
  return native.OK() &&
         same(observe(native), Product{{bounded(0, 1, true, true)}, false});
}

#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Restore the rounding mode used by box refinement controls.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001020
*/
struct Rounding_Scope {
  fpu_rounding_control_word_type saved;

  /*!
    \brief Restore the rounding mode used by box refinement controls.
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001019
    @verifies PPL-SPEC-001020
  */
  Rounding_Scope()
    : saved(fpu_save_rounding_direction(round_fpu_dir(ROUND_UP))) {
  }

  /*!
    \brief Restore the rounding mode used by box refinement controls.
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001019
    @verifies PPL-SPEC-001020
  */
  ~Rounding_Scope() {
    fpu_restore_rounding_direction(saved);
  }
};

/*!
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
template <typename F>
bool
floating_profile() {
  using I = Interval<F, Floating_Real_Open_Interval_Info>;
  using B = Box<I>;
  Rounding_Scope scope;
  B x(1);
  I initial(F(-2));
  initial.join_assign(F(2));
  x.set_interval(Variable(0), initial);
  const Linear lower{{3}, -1, 1}, upper{{-3}, 2, 2};
  x.add_constraint(constraint(lower));
  x.add_constraint(constraint(upper));
  const I& v = x.get_interval(Variable(0));
  const Product value = observe(x);
  const Product exact{{bounded(q(1, 3), q(2, 3), false, true)}, false};
  if (!x.OK() || !subset(exact, value) ||
      !subset(value, Product{{bounded(-2, 2)}, false})) {
    return false;
  }
  mpq_class next_lower, next_upper;
  assign_r(next_lower,
           std::nextafter(v.lower(), std::numeric_limits<F>::infinity()),
           ROUND_NOT_NEEDED);
  assign_r(next_upper,
           std::nextafter(v.upper(), -std::numeric_limits<F>::infinity()),
           ROUND_NOT_NEEDED);
  if (next_lower <= q(1, 3) || next_upper >= q(2, 3) || !v.lower_is_open() ||
      !v.upper_is_open()) {
    return false;
  }
  B y(2);
  y.set_interval(Variable(0), initial);
  y.set_interval(Variable(1), initial);
  const Product entry{{bounded(-2, 2), bounded(-2, 2)}, false};
  const Linear relation{{2, -3}, 1, 2};
  y.refine_with_constraint(constraint(relation));
  if (!y.OK() || !subset(exact_hull(entry, {relation}), observe(y)) ||
      !subset(observe(y), entry)) {
    return false;
  }
  y.propagate_constraint(constraint({{-3, -2}, 1, 0}));
  const Product projected = exact_hull(entry, {relation, {{-3, -2}, 1, 0}});
  return y.OK() && subset(projected, observe(y)) &&
         subset(observe(y), entry) &&
         fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif

/*! @verifies PPL-SPEC-001016
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020 */
bool
configured_floating_profiles() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = floating_profile<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = floating_profile<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = floating_profile<long double>() && ok;
#endif
  return ok;
}

/*! @verifies PPL-SPEC-001016
    @verifies PPL-SPEC-001017 */
bool
optimal_bulk_and_recycled() {
  const std::vector<Linear> entries = {
    {{2, 0}, 1, 1}, {{-3, 0}, 7, 2}, {{0, 2}, -1, 0}};
  Constraint_System cs;
  for (const Linear& c : entries) {
    cs.insert(constraint(c));
  }
  const std::string saved = record(cs);
  for (const Product& entry : models(2)) {
    const Product expected = exact_hull(entry, entries);
    Rational_Box x = box(entry);
    x.add_constraints(cs);
    if (!same(observe(x), expected) || record(cs) != saved) {
      return false;
    }
    Constraint_System recycled = cs;
    Rational_Box y = box(entry);
    y.add_recycled_constraints(recycled);
    if (!same(observe(y), expected) || !y.OK()) {
      return false;
    }
  }
  const std::vector<Linear> equalities = {{{2, 0}, 1, 0}, {{0, -3}, 2, 0}};
  Congruence_System cgs;
  for (const Linear& c : equalities) {
    cgs.insert(congruence(c, 0));
  }
  const std::string cg_saved = record(cgs);
  for (const Product& entry : models(2)) {
    Rational_Box x = box(entry);
    x.add_congruences(cgs);
    if (!same(observe(x), exact_hull(entry, equalities)) ||
        record(cgs) != cg_saved) {
      return false;
    }
    Congruence_System recycled = cgs;
    Rational_Box y = box(entry);
    y.add_recycled_congruences(recycled);
    if (!same(observe(y), exact_hull(entry, equalities)) || !y.OK()) {
      return false;
    }
  }
  return !Rational_Box::can_recycle_constraint_systems() &&
         !Rational_Box::can_recycle_congruence_systems();
}

/*! @verifies PPL-SPEC-001017
    @verifies PPL-SPEC-001019 */
bool
congruence_equalities_and_constants() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& entry : models(n)) {
      for (unsigned selected = 0; selected < (n ? n : 1); ++selected) {
        for (int a : {-3, -1, 0, 1, 2}) {
          for (int b : {-2, -1, 0, 1, 3}) {
            Linear c{std::vector<int>(n), b, 0};
            if (n) {
              c.a[selected] = a;
            }
            const Congruence cg = congruence(c, 0);
            const std::string saved = record(cg);
            const Product expected = exact_hull(entry, {c});
            Rational_Box x = box(entry);
            x.add_congruence(cg);
            Rational_Box y = box(entry);
            y.refine_with_congruence(cg);
            if (!x.OK() || !y.OK() || !same(observe(x), expected) ||
                !same(observe(y), expected) || record(cg) != saved) {
              return false;
            }
          }
        }
      }
    }
  }
  for (unsigned n = 0; n <= 2; ++n) {
    for (const Product& entry : models(n)) {
      for (int b : {-4, -3, 0, 3, 4}) {
        for (int modulus : {1, 2, 3}) {
          const Congruence cg =
            congruence({std::vector<int>(n), b, 0}, modulus);
          const std::string saved = record(cg);
          Product expected = entry;
          expected.forced_empty |= b % modulus != 0;
          Rational_Box x = box(entry);
          x.add_congruence(cg);
          Rational_Box y = box(entry);
          y.refine_with_congruence(cg);
          if (!same(observe(x), expected) || !same(observe(y), expected) ||
              record(cg) != saved) {
            return false;
          }
        }
      }
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001020
*/
std::vector<Linear>
relational(unsigned n) {
  std::vector<Linear> r;
  if (n == 2) {
    for (int a : {-2, -1, 1, 2}) {
      for (int b : {-3, -1, 1, 2}) {
        for (int constant : {-3, 0, 2}) {
          for (unsigned rel = 0; rel < 3; ++rel) {
            r.push_back({{a, b}, constant, rel});
          }
        }
      }
    }
  } else {
    for (std::vector<int> a : std::vector<std::vector<int>>{
           {1, 2, -3}, {-2, 0, 3}, {0, -3, -2}, {2, -1, 0}, {-1, 0, 0}}) {
      for (int constant : {-2, 0, 3}) {
        for (unsigned rel = 0; rel < 3; ++rel) {
          r.push_back({a, constant, rel});
        }
      }
    }
  }
  return r;
}

/*! @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020 */
bool
relational_refinement_and_propagation() {
  for (unsigned n : {2U, 3U}) {
    for (const Product& entry : models(n)) {
      for (const Linear& c : relational(n)) {
        const Constraint descriptor = constraint(c);
        const std::string saved = record(descriptor);
        const Product hull = exact_hull(entry, {c});
        for (bool classified : {false, true}) {
          Rational_Box refined = box(entry, classified),
                       propagated = box(entry, classified);
          refined.refine_with_constraint(descriptor);
          propagated.propagate_constraint(descriptor);
          if (!sound(refined, entry, hull) ||
              !sound(propagated, entry, hull) ||
              record(descriptor) != saved) {
            return false;
          }
        }
      }
    }
  }
  const Product entry{
    {bounded(-2, 4, false, true), bounded(0, 3, true, false)}, false};
  const Linear equality{{1, 1}, -2, 0};
  Rational_Box x = box(entry);
  x.propagate_constraint(constraint(equality));
  if (!same(observe(x), exact_hull(entry, {equality}))) {
    return false;
  }
  using Closed_Box = Box<Integer_Interval>;
  Closed_Box closed(2);
  Integer_Interval two(0);
  two.join_assign(2);
  closed.set_interval(Variable(0), two);
  closed.set_interval(Variable(1), two);
  closed.refine_with_constraint(constraint({{1, 1}, -1, 2}));
  const Product closed_entry{{bounded(0, 2), bounded(0, 2)}, false};
  return closed.OK() &&
         subset(exact_hull(closed_entry, {{{1, 1}, -1, 2}}),
                observe(closed)) &&
         subset(observe(closed), closed_entry);
}

/*! @verifies PPL-SPEC-001019 */
bool
proper_congruence_refinement() {
  const mpq_class samples[] = {q(-5, 2), q(-2), q(-1), q(-1, 2), q(0),
                               q(1, 2),  q(1),  q(2),  q(5, 2)};
  for (const Product& entry : models(2)) {
    for (const Linear& c : relational(2)) {
      for (int modulus : {2, 3}) {
        const Congruence cg = congruence(c, modulus);
        const std::string saved = record(cg);
        Rational_Box x = box(entry);
        x.refine_with_congruence(cg);
        const Product value = observe(x);
        if (!x.OK() || !subset(value, entry) || record(cg) != saved) {
          return false;
        }
        for (const mpq_class& a : samples) {
          for (const mpq_class& b : samples) {
            const std::vector<mpq_class> point{a, b};
            mpq_class residue = evaluate(c, point) / modulus;
            residue.canonicalize();
            if (member(entry, point) && residue.get_den() == 1 &&
                !member(value, point)) {
              return false;
            }
          }
        }
      }
    }
  }
  const Product entry{{bounded(-3, 3), bounded(-3, 3)}, false};
  const std::vector<Linear> equations = {{{1, 1}, -1, 0}, {{1, 0}, 0, 0}};
  Congruence_System cgs;
  for (const Linear& c : equations) {
    cgs.insert(congruence(c, 0));
  }
  cgs.insert(congruence({{1, -1}, 1, 0}, 2));
  const std::string saved = record(cgs);
  Rational_Box x = box(entry);
  x.refine_with_congruences(cgs);
  if (!sound(x, entry, exact_hull(entry, equations)) ||
      record(cgs) != saved) {
    return false;
  }
  cgs.insert(congruence({{0, 0}, 1, 0}, 2));
  x.refine_with_congruences(cgs);
  return x.is_empty() && x.space_dimension() == 2;
}

/*! @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001019
    @verifies PPL-SPEC-001020 */
bool
constants_and_bulk_refinement() {
  for (unsigned n = 0; n <= 3; ++n) {
    for (const Product& entry : models(n)) {
      for (int b : {-1, 0, 1}) {
        for (unsigned relation = 0; relation < 3; ++relation) {
          const Linear c{std::vector<int>(n), b, relation};
          const Constraint descriptor = constraint(c);
          Constraint_System cs;
          cs.insert(descriptor);
          const std::string saved = record(cs);
          const Product expected = exact_hull(entry, {c});
          Rational_Box a = box(entry), v = box(entry), w = box(entry),
                       z = box(entry);
          a.refine_with_constraint(descriptor);
          v.refine_with_constraints(cs);
          w.propagate_constraint(descriptor);
          z.propagate_constraints(cs);
          if (!same(observe(a), expected) || !same(observe(v), expected) ||
              !same(observe(w), expected) || !same(observe(z), expected) ||
              record(cs) != saved) {
            return false;
          }
          for (int modulus : {0, 2}) {
            const Congruence cg = congruence(c, modulus);
            Congruence_System cgs;
            cgs.insert(cg);
            const std::string cg_saved = record(cgs);
            Product cg_expected = entry;
            cg_expected.forced_empty |=
              modulus == 0 ? b != 0 : b % modulus != 0;
            Rational_Box u = box(entry);
            u.refine_with_congruences(cgs);
            if (!same(observe(u), cg_expected) || record(cgs) != cg_saved) {
              return false;
            }
          }
        }
      }
    }
  }
  const Product entry{{bounded(0, 5), bounded(0, 5)}, false};
  const std::vector<Linear> constraints = {
    {{1, -1}, 0, 1}, {{-2, -1}, 7, 1}, {{0, 1}, -1, 2}};
  Constraint_System cs;
  for (const Linear& c : constraints) {
    cs.insert(constraint(c));
  }
  const std::string saved = record(cs);
  Rational_Box x = box(entry);
  x.refine_with_constraints(cs);
  return sound(x, entry, exact_hull(entry, constraints)) &&
         record(cs) == saved;
}

/*! @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020 */
bool
literal_projection_histories() {
  const Product square{{bounded(0, 4), bounded(0, 4)}, false};
  const std::vector<Linear> triangle = {{{-1, -1}, 3, 2}, {{1, 0}, -1, 1}};
  const Product exact{
    {bounded(1, 3, false, true), bounded(0, 2, false, true)}, false};
  if (!same(exact_hull(square, triangle), exact)) {
    return false;
  }
  Constraint_System cs;
  for (const Linear& c : triangle) {
    cs.insert(constraint(c));
  }
  Rational_Box x = box(square);
  x.propagate_constraints(cs, 3);
  if (!same(observe(x), exact)) {
    return false;
  }
  // An open zero endpoint must carry strictness through a zero product.
  const Product entry{{bounded(-3, 3), bounded(0, 1, true, false)}, false};
  const Linear c{{-1, -1}, 0, 1};
  Rational_Box y = box(entry);
  y.refine_with_constraint(constraint(c));
  if (!same(observe(y),
            Product{{bounded(-3, 0, false, true), bounded(0, 1, true, false)},
                    false})) {
    return false;
  }
  const Product opposite{{bounded(0, 1, true, false), bounded(-3, 3)}, false};
  const Linear d{{-1, 1}, 0, 1};
  Rational_Box z = box(opposite);
  z.propagate_constraint(constraint(d));
  return same(
    observe(z),
    Product{{bounded(0, 1, true, false), bounded(0, 3, true, false)}, false});
}

/*! @verifies PPL-SPEC-001019
    @verifies PPL-SPEC-001020 */
bool
allocation_failure_recovery() {
  const Variable x(0), y(1);
  Constraint_System cs;
  cs.insert(x + y >= 1);
  const Congruence equality = (x + y %= 1) / 0;
  for (unsigned operation = 0; operation < 2; ++operation) {
    Rational_Box value(2);
    bool caught = false;
    {
      Box_Allocation::Observe observe;
      Box_Allocation::fail_after = 0;
      try {
        if (operation == 0) {
          value.propagate_constraints(cs, 1);
        } else {
          value.refine_with_congruence(equality);
        }
      } catch (const std::bad_alloc&) {
        caught = true;
      }
      Box_Allocation::fail_after = -1;
    }
    if (!caught || !value.OK() || value.space_dimension() != 2) {
      return false;
    }
    value = Rational_Box(2);
    value.add_constraint(x == 2);
    value.add_constraint(y == 3);
    if (!same(observe(value),
              Product{{bounded(2, 2), bounded(3, 3)}, false})) {
      return false;
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020 */
bool
controlled_passes() {
  const Variable x(0), y(1);
  Constraint_System cs;
  cs.insert(2 * x - y <= 0);
  cs.insert(2 * y - x <= 0);
  const std::string saved = record(cs);
  const Product entry{{bounded(0, 8), bounded(0, 8)}, false};
  const bool first_x = cs.begin()->coefficient(x) < 0;
  auto expected = [&](unsigned passes) {
    mpq_class last = 8;
    Product p = entry;
    for (unsigned i = 0; i < passes; ++i) {
      const mpq_class early = last / 2, late = last / 4;
      p.axes[first_x ? 0 : 1].upper = early;
      p.axes[first_x ? 1 : 0].upper = late;
      last = late;
    }
    return p;
  };
  for (unsigned passes : {1U, 2U, 3U, 5U}) {
    Rational_Box value = box(entry);
    value.propagate_constraints(cs, passes);
    if (!same(observe(value), expected(passes)) || record(cs) != saved) {
      return false;
    }
  }
  Rational_Box continued = box(entry);
  continued.propagate_constraints(cs, 1);
  continued.propagate_constraints(cs, 2);
  if (!same(observe(continued), expected(3))) {
    return false;
  }
  Rational_Box once = box(entry);
  once.refine_with_constraints(cs);
  if (!same(observe(once), expected(1))) {
    return false;
  }
  Constraint_System stable;
  stable.insert(x >= 1);
  stable.insert(x <= 3);
  stable.insert(y == 2);
  const std::vector<Linear> stable_entries = {
    {{1, 0}, -1, 1}, {{-1, 0}, 3, 1}, {{0, 1}, -2, 0}};
  for (unsigned limit : {0U, 1U, 5U}) {
    Rational_Box value = box(entry);
    value.propagate_constraints(stable, limit);
    if (!same(observe(value), exact_hull(entry, stable_entries))) {
      return false;
    }
  }
  Rational_Box unchanged = box(entry);
  Constraint_System none;
  unchanged.propagate_constraints(none);
  if (!same(observe(unchanged), entry)) {
    return false;
  }
  Constraint_System false_first;
  false_first.insert(Linear_Expression(0) > 0);
  false_first.insert(x >= 1);
  unchanged.propagate_constraints(false_first, 1);
  return unchanged.is_empty() && record(cs) == saved;
}

/*!
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001017
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001020
*/
template <typename Operation>
bool
reject_unchanged(Rational_Box value, Operation operation) {
  const Product original = observe(value);
  try {
    operation(value);
    return false;
  } catch (const std::invalid_argument&) {
  }
  return value.OK() && same(observe(value), original);
}

/*! @verifies PPL-SPEC-001016
    @verifies PPL-SPEC-001017
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001019
    @verifies PPL-SPEC-001020 */
bool
dimensions_and_support_errors() {
  for (unsigned n = 0; n <= 2; ++n) {
    for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
      Rational_Box value(n, kind);
      const Variable outside(n);
      const Constraint c = outside >= 0;
      Constraint_System cs;
      cs.insert(c);
      const Congruence cg = (outside %= 0) / 0;
      Congruence_System cgs;
      cgs.insert(cg);
      if (!reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.add_constraint(c);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.add_constraints(cs);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              Constraint_System copy = cs;
                              v.add_recycled_constraints(copy);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.add_congruence(cg);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.add_congruences(cgs);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              Congruence_System copy = cgs;
                              v.add_recycled_congruences(copy);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.refine_with_constraint(c);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.refine_with_constraints(cs);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.refine_with_congruence(cg);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.refine_with_congruences(cgs);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.propagate_constraint(c);
                            }) ||
          !reject_unchanged(value, [&](Rational_Box& v) {
            v.propagate_constraints(cs, 1);
          })) {
        return false;
      }
      Constraint_System unused;
      unused.set_space_dimension(n + 1);
      Congruence_System unused_cgs;
      unused_cgs.set_space_dimension(n + 1);
      if (!reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.add_constraints(unused);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.refine_with_constraints(unused);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.propagate_constraints(unused, 1);
                            }) ||
          !reject_unchanged(value,
                            [&](Rational_Box& v) {
                              v.add_congruences(unused_cgs);
                            }) ||
          !reject_unchanged(value, [&](Rational_Box& v) {
            v.refine_with_congruences(unused_cgs);
          })) {
        return false;
      }
    }
  }
  const Variable x(0), y(1);
  const Constraint relational = x + y >= 0;
  const Congruence equality = (x + y %= 0) / 0, periodic = (x %= 0) / 2;
  for (Degenerate_Element kind : {EMPTY, UNIVERSE}) {
    Rational_Box value(2, kind);
    if (!reject_unchanged(value,
                          [&](Rational_Box& v) {
                            v.add_constraint(relational);
                          }) ||
        !reject_unchanged(value,
                          [&](Rational_Box& v) {
                            v.add_congruence(equality);
                          }) ||
        !reject_unchanged(value, [&](Rational_Box& v) {
          v.add_congruence(periodic);
        })) {
      return false;
    }
    Constraint_System cs;
    cs.insert(x >= 1);
    cs.insert(relational);
    Congruence_System cgs;
    cgs.insert((x %= 1) / 0);
    cgs.insert(periodic);
    for (bool recycled : {false, true}) {
      Rational_Box a(2, kind), b(2, kind);
      bool first = false, second = false;
      try {
        if (recycled) {
          Constraint_System copy = cs;
          a.add_recycled_constraints(copy);
        } else {
          a.add_constraints(cs);
        }
      } catch (const std::invalid_argument&) {
        first = true;
      }
      try {
        if (recycled) {
          Congruence_System copy = cgs;
          b.add_recycled_congruences(copy);
        } else {
          b.add_congruences(cgs);
        }
      } catch (const std::invalid_argument&) {
        second = true;
      }
      if (!first || !second || !a.OK() || !b.OK() ||
          a.space_dimension() != 2 || b.space_dimension() != 2) {
        return false;
      }
      a = Rational_Box(2);
      a.add_constraint(x == 2);
      b = Rational_Box(2);
      b.add_congruence((y %= 3) / 0);
      if (a.get_interval(x).lower() != 2 || a.get_interval(x).upper() != 2 ||
          b.get_interval(y).lower() != 3 || b.get_interval(y).upper() != 3) {
        return false;
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020 */
bool
three_coordinate_equality_signs() {
  for (int upper : {0, 1, 2}) {
    for (unsigned open = 0; open < 8; ++open) {
      for (int b : {-1, 0, 1}) {
        const Product entry{{bounded(-3, 3),
                             bounded(-2, upper, open & 1, open & 2),
                             bounded(-1, 2, open & 4, false)},
                            false};
        const Linear c{{1, -2, -3}, b, 0};
        const Constraint descriptor = constraint(c);
        const std::string saved = record(descriptor);
        const Product exact = exact_hull(entry, {c});
        Rational_Box x = box(entry), y = box(entry);
        x.refine_with_constraint(descriptor);
        y.propagate_constraint(descriptor);
        if (!sound(x, entry, exact) || !sound(y, entry, exact) ||
            record(descriptor) != saved) {
          return false;
        }
      }
    }
  }
  return true;
}
#if PPL_SUPPORTED_FLOAT || PPL_SUPPORTED_DOUBLE || PPL_SUPPORTED_LONG_DOUBLE
/*!
  \brief Control native inexact interval refinement and restore its
    environment.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
struct Inexact_Interval_Policy : Floating_Real_Open_Interval_Info_Policy {
  static constexpr bool check_inexact = true;
};

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
using Inexact_Interval_Info =
  Interval_Info_Bitset<unsigned, Inexact_Interval_Policy>;

/*!
  \brief Control native inexact interval refinement and restore its
    environment.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
struct Held_Environment {
  std::fenv_t saved;
  bool held;

  /*!
    \brief Control native inexact interval refinement and restore its
      environment.
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020
  */
  Held_Environment() : held(std::feholdexcept(&saved) == 0) {
  }

  /*!
    \brief Control native inexact interval refinement and restore its
      environment.
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020
  */
  ~Held_Environment() {
    if (held) {
      std::fesetenv(&saved);
    }
  }
};

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
template <typename F>
bool
rounded_temporary_profile() {
  using I = Interval<F, Inexact_Interval_Info>;
  using B = Box<I>;
  Held_Environment environment;
  if (!environment.held) {
    return false;
  }
  Rounding_Scope scope;
  const Product entry{{bounded(-2, 2), bounded(-2, 2), bounded(-2, 2)},
                      false};
  for (int constant : {-1, 0, 1}) {
    for (unsigned open = 0; open < 8; ++open) {
      Product input = entry;
      for (unsigned j = 0; j < 3; ++j) {
        input.axes[j].lower_open = open & (1U << j);
        input.axes[j].upper_open = open & (1U << ((j + 1) % 3));
      }
      B x(3), y(3);
      for (unsigned j = 0; j < 3; ++j) {
        I factor(F(-2));
        factor.join_assign(F(2));
        factor.info().set_boundary_property(LOWER, OPEN,
                                            input.axes[j].lower_open);
        factor.info().set_boundary_property(UPPER, OPEN,
                                            input.axes[j].upper_open);
        x.set_interval(Variable(j), factor);
        y.set_interval(Variable(j), factor);
      }
      const Linear c{{1, -2, -3}, constant, 0};
      const Constraint descriptor = constraint(c);
      x.propagate_constraint(descriptor);
      y.refine_with_constraint(descriptor);
      const Product expected = exact_hull(input, {c});
      if (!x.OK() || !y.OK() || !subset(expected, observe(x)) ||
          !subset(expected, observe(y)) || !subset(observe(x), input) ||
          !subset(observe(y), input)) {
        return false;
      }
    }
  }
  for (int first_sign : {-1, 1}) {
    for (int second_sign : {-1, 1}) {
      const F maximum = std::numeric_limits<F>::max();
      I wide(-maximum);
      wide.join_assign(maximum);
      B value(2);
      value.set_interval(Variable(0), wide);
      value.set_interval(Variable(1), wide);
      mpq_class magnitude;
      assign_r(magnitude, maximum, ROUND_NOT_NEEDED);
      const Product input{
        {bounded(-magnitude, magnitude), bounded(-magnitude, magnitude)},
        false};
      const Linear c{{2 * first_sign, 3 * second_sign}, 1, 1};
      const Product expected = exact_hull(input, {c});
      value.propagate_constraint(constraint(c));
      if (!value.OK() || !subset(expected, observe(value)) ||
          !subset(observe(value), input)) {
        return false;
      }
    }
  }
#ifdef PPL_GMP_INTEGERS
  const Variable a(0), b(1);
  mpz_class huge = 1;
  mpz_mul_2exp(huge.get_mpz_t(), huge.get_mpz_t(),
               std::numeric_limits<F>::digits);
  ++huge;
  for (int sign : {-1, 1}) {
    const Coefficient coefficient = sign * huge;
    B value(2);
    I first(F(-1));
    first.join_assign(F(1));
    I second(F(1));
    second.join_assign(F(2));
    value.set_interval(a, first);
    value.set_interval(b, second);
    const Product input{{bounded(-1, 1), bounded(1, 2)}, false};
    const Product expected{
      {sign > 0 ? bounded(mpq_class(-2, huge), mpq_class(-1, huge))
                : bounded(mpq_class(1, huge), mpq_class(2, huge)),
       bounded(1, 2)},
      false};
    value.propagate_constraint(coefficient * a + b == 0);
    if (!value.OK() || !subset(expected, observe(value)) ||
        !subset(observe(value), input)) {
      return false;
    }
  }
  mpz_class overflow = 1;
  mpz_mul_2exp(overflow.get_mpz_t(), overflow.get_mpz_t(),
               std::numeric_limits<F>::max_exponent + 3);
  for (int sign : {-1, 1}) {
    B value(2);
    I unit(F(-1));
    unit.join_assign(F(1));
    value.set_interval(a, unit);
    value.set_interval(b, unit);
    // Both extrema of sign*(a+b)+overflow are positive on this square.
    const Product input{{bounded(-1, 1), bounded(-1, 1)}, false};
    value.refine_with_constraint(sign * a + sign * b + overflow >= 0);
    if (!value.OK() || !same(observe(value), input)) {
      return false;
    }
  }
#endif
  return fpu_get_rounding_direction() == round_fpu_dir(ROUND_UP);
}
#endif
/*! @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020 */
bool
rounded_temporary_profiles() {
  bool ok = true;
#if PPL_SUPPORTED_FLOAT
  ok = rounded_temporary_profile<float>() && ok;
#endif
#if PPL_SUPPORTED_DOUBLE
  ok = rounded_temporary_profile<double>() && ok;
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
  ok = rounded_temporary_profile<long double>() && ok;
#endif
  return ok;
}

/*!
  \brief Observe numerical overflow outcomes during box refinement checks.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
struct Interval_Overflow_Policy : Check_Overflow_Policy<long long> {
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_UP;

  /*!
    \brief Observe numerical overflow outcomes during box refinement checks.
    \param r Numerical result code being inspected.
    @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020
  */
  static void
  handle_result(Result r) {
    if (result_class(r) != VC_NORMAL) {
      throw_result_exception(r);
    }
  }
};

/*! @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020 */
bool
checked_integer_temporary_ranges() {
  using Number = Checked_Number<long long, Interval_Overflow_Policy>;
  using I = Interval<Number, Rational_Interval_Info>;
  using B = Box<I>;
  const long long high = std::numeric_limits<long long>::max() / 2 + 1;
  Number lo, hi;
  if (assign_r(lo, -high, ROUND_NOT_NEEDED) != V_EQ ||
      assign_r(hi, high, ROUND_NOT_NEEDED) != V_EQ) {
    return false;
  }
  I factor(lo);
  factor.join_assign(hi);
  const mpq_class magnitude(mpz_class(std::to_string(high)));
  const Product entry{
    {bounded(-magnitude, magnitude), bounded(-magnitude, magnitude)}, false};
  for (int first_sign : {-1, 1}) {
    for (int second_sign : {-1, 1}) {
      for (unsigned relation : {0U, 1U, 2U}) {
        const Linear c{{2 * first_sign, 3 * second_sign}, 1, relation};
        const Constraint descriptor = constraint(c);
        const Product expected = exact_hull(entry, {c});
        B x(2), y(2);
        x.set_interval(Variable(0), factor);
        x.set_interval(Variable(1), factor);
        y.set_interval(Variable(0), factor);
        y.set_interval(Variable(1), factor);
        x.refine_with_constraint(descriptor);
        y.propagate_constraint(descriptor);
        if (!x.OK() || !y.OK() || !subset(expected, observe(x)) ||
            !subset(expected, observe(y)) || !subset(observe(x), entry) ||
            !subset(observe(y), entry)) {
          return false;
        }
      }
    }
  }
#ifdef PPL_GMP_INTEGERS
  const Variable a(0), b(1);
  const Coefficient minimum(
    mpz_class(std::to_string(std::numeric_limits<long long>::min())));
  for (int sign : {-1, 1}) {
    B value(2);
    value.set_interval(a, factor);
    value.set_interval(b, factor);
    value.propagate_constraint(sign * a + sign * b + minimum >= 0);
    const mpq_class endpoint = sign > 0 ? magnitude : -magnitude;
    const Product expected{
      {bounded(endpoint, endpoint), bounded(endpoint, endpoint)}, false};
    if (!value.OK() || !subset(expected, observe(value)) ||
        !subset(observe(value), entry)) {
      return false;
    }
  }
#endif
  return true;
}

/*!
  \brief Observe propagation result handling with a narrow numerical policy.
  \tparam T Scalar or control type selected for this verification family.
  @verifies PPL-SPEC-001020
*/
template <typename T>
struct Narrow_Propagation_Policy : Check_Overflow_Policy<T> {
  static constexpr Rounding_Dir ROUND_DEFAULT_OPERATOR = ROUND_UP;

  /*!
    \brief Observe propagation result handling with a narrow numerical
      policy.
    \param r Numerical result code being inspected.
    @verifies PPL-SPEC-001020
  */
  static void
  handle_result(Result r) {
    if (result_class(r) != VC_NORMAL) {
      throw_result_exception(r);
    }
  }
};

/*!
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001020
*/
template <typename T>
bool
checked_narrow_temporary_profile() {
  using Number = Checked_Number<T, Narrow_Propagation_Policy<T>>;
  using I = Interval<Number, Rational_Interval_Info>;
  using B = Box<I>;
#if PPL_COEFFICIENT_BITS == 0 || PPL_COEFFICIENT_BITS > 10
  const std::vector<int> coefficients = {-513, -128, -3,  -1, 1,
                                         2,    127,  129, 513};
  const std::vector<int> constants = {-513, -4, -1, 0, 1, 4, 513};
#else
  const std::vector<int> coefficients = {-3, -1, 1, 2};
  const std::vector<int> constants = {-4, -1, 0, 1, 4};
#endif
  for (int high : {2, 7}) {
    const int lower = std::numeric_limits<T>::is_signed ? -high : 0;
    Number lo, hi;
    raw_value(lo) = lower;
    raw_value(hi) = high;
    I factor(lo);
    factor.join_assign(hi);
    const Product entry{{bounded(lower, high), bounded(lower, high)}, false};
    for (int a : coefficients) {
      for (int b : coefficients) {
        for (int constant : constants) {
          for (unsigned relation : {0U, 1U, 2U}) {
            const Linear c{{a, b}, constant, relation};
            const Constraint descriptor = constraint(c);
            const std::string saved = record(descriptor);
            const Product expected = exact_hull(entry, {c});
            for (bool refine : {false, true}) {
              B value(2);
              value.set_interval(Variable(0), factor);
              value.set_interval(Variable(1), factor);
              if (refine) {
                value.refine_with_constraint(descriptor);
              } else {
                value.propagate_constraint(descriptor);
              }
              if (!value.OK() || !subset(expected, observe(value)) ||
                  !subset(observe(value), entry) ||
                  record(descriptor) != saved) {
                return false;
              }
            }
          }
        }
      }
    }
  }
  return true;
}

/*! @verifies PPL-SPEC-001018
    @verifies PPL-SPEC-001020 */
bool
checked_narrow_temporary_ranges() {
  return checked_narrow_temporary_profile<signed char>() &&
         checked_narrow_temporary_profile<unsigned char>();
}
} // namespace

BEGIN_MAIN
DO_TEST(propagation_result_statuses);
DO_TEST(optimal_constraints);
DO_TEST(endpoint_profiles);
DO_TEST(configured_floating_profiles);
DO_TEST(optimal_bulk_and_recycled);
DO_TEST(congruence_equalities_and_constants);
DO_TEST(relational_refinement_and_propagation);
DO_TEST(proper_congruence_refinement);
DO_TEST(constants_and_bulk_refinement);
DO_TEST(literal_projection_histories);
DO_TEST(allocation_failure_recovery);
DO_TEST(controlled_passes);
DO_TEST(dimensions_and_support_errors);
DO_TEST(three_coordinate_equality_signs);
DO_TEST(rounded_temporary_profiles);
DO_TEST(checked_integer_temporary_ranges);
DO_TEST(checked_narrow_temporary_ranges);
END_MAIN

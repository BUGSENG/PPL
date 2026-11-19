/* Independent rational elimination model for box refinement.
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

#ifndef PPL_TEST_BOX_REFINEMENT_ORACLE_HH
#define PPL_TEST_BOX_REFINEMENT_ORACLE_HH 1

#include <algorithm>
#include <sstream>
#include <vector>

namespace Box_Refinement_Oracle {

using namespace Parma_Polyhedra_Library;

/*!
  @verifies PPL-SPEC-001020
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
  @verifies PPL-SPEC-001029
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001043
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
struct Axis {
  bool lower_infinite = true, upper_infinite = true;
  mpq_class lower = 0, upper = 0;
  bool lower_open = true, upper_open = true;
};

/*!
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001020
  @verifies PPL-SPEC-001029
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001043
*/
struct Product {
  std::vector<Axis> axes;
  bool forced_empty = false;
};

/*!
  \brief Represent exact affine predicates for box refinement oracles.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001020
*/
struct Linear {
  std::vector<int> a;
  int b;
  unsigned relation;
};

// relation 0 is equality, 1 nonstrict positivity, 2 strict positivity.
/*!
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001029
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001043
  @verifies PPL-SPEC-001056
  @verifies PPL-SPEC-001146
  @verifies PPL-SPEC-001156
*/
inline mpq_class
q(int n, unsigned d = 1) {
  mpq_class r(n, d);
  r.canonicalize();
  return r;
}

/*!
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001028
  @verifies PPL-SPEC-001029
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001043
*/
inline Axis
bounded(mpq_class lo, mpq_class hi, bool l = false, bool u = false) {
  return {false, false, lo, hi, l, u};
}

/*!
  @verifies PPL-SPEC-001027
  @verifies PPL-SPEC-001042
*/
inline Axis
ray(int endpoint, bool lower, bool open) {
  Axis r;
  if (lower) {
    r.lower_infinite = false;
    r.lower = endpoint;
    r.lower_open = open;
  } else {
    r.upper_infinite = false;
    r.upper = endpoint;
    r.upper_open = open;
  }
  return r;
}

/*!
  @verifies PPL-SPEC-001020
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline bool
empty(const Axis& a) {
  return !a.lower_infinite && !a.upper_infinite &&
         (a.lower > a.upper ||
          (a.lower == a.upper && (a.lower_open || a.upper_open)));
}

/*!
  @verifies PPL-SPEC-001020
  @verifies PPL-SPEC-001042
*/
inline bool
empty(const Product& p) {
  return p.forced_empty ||
         std::any_of(p.axes.begin(), p.axes.end(), [](const Axis& a) {
           return empty(a);
         });
}

/*!
  @verifies PPL-SPEC-001043
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline Axis
intersect(Axis a, const Axis& b) {
  if (!b.lower_infinite && (a.lower_infinite || b.lower > a.lower)) {
    a.lower_infinite = false;
    a.lower = b.lower;
    a.lower_open = b.lower_open;
  } else if (!b.lower_infinite && !a.lower_infinite && b.lower == a.lower) {
    a.lower_open |= b.lower_open;
  }
  if (!b.upper_infinite && (a.upper_infinite || b.upper < a.upper)) {
    a.upper_infinite = false;
    a.upper = b.upper;
    a.upper_open = b.upper_open;
  } else if (!b.upper_infinite && !a.upper_infinite && b.upper == a.upper) {
    a.upper_open |= b.upper_open;
  }
  return a;
}

/*!
  @verifies PPL-SPEC-001020
  @verifies PPL-SPEC-001042
*/
inline bool
subset(const Axis& a, const Axis& b) {
  if (empty(a)) {
    return true;
  }
  if (empty(b)) {
    return false;
  }
  return (b.lower_infinite ||
          (!a.lower_infinite &&
           (a.lower > b.lower ||
            (a.lower == b.lower && (!b.lower_open || a.lower_open))))) &&
         (b.upper_infinite ||
          (!a.upper_infinite &&
           (a.upper < b.upper ||
            (a.upper == b.upper && (!b.upper_open || a.upper_open)))));
}

/*!
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001020
  @verifies PPL-SPEC-001029
*/
inline bool
subset(const Product& a, const Product& b) {
  if (a.axes.size() != b.axes.size()) {
    return false;
  }
  if (empty(a)) {
    return true;
  }
  if (empty(b)) {
    return false;
  }
  for (std::size_t i = 0; i < a.axes.size(); ++i) {
    if (!subset(a.axes[i], b.axes[i])) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001020
  @verifies PPL-SPEC-001029
  @verifies PPL-SPEC-001042
  @verifies PPL-SPEC-001043
*/
inline bool
same(const Product& a, const Product& b) {
  return subset(a, b) && subset(b, a);
}

/*!
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001042
*/
inline bool
member(const Product& p, const std::vector<mpq_class>& v) {
  if (empty(p) || p.axes.size() != v.size()) {
    return false;
  }
  for (std::size_t i = 0; i < v.size(); ++i) {
    const Axis& a = p.axes[i];
    if ((!a.lower_infinite &&
         (v[i] < a.lower || (v[i] == a.lower && a.lower_open))) ||
        (!a.upper_infinite &&
         (v[i] > a.upper || (v[i] == a.upper && a.upper_open)))) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001019
*/
inline mpq_class
evaluate(const Linear& c, const std::vector<mpq_class>& v) {
  mpq_class r = c.b;
  for (std::size_t i = 0; i < c.a.size(); ++i) {
    r += c.a[i] * v[i];
  }
  return r;
}

/*!
  @verifies PPL-SPEC-001069
  @verifies PPL-SPEC-001159
*/
inline Linear_Expression
expression(const Linear& c) {
  Linear_Expression e(c.b);
  e.set_space_dimension(c.a.size());
  for (std::size_t i = 0; i < c.a.size(); ++i) {
    e.set_coefficient(Variable(i), c.a[i]);
  }
  return e;
}

/*!
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001157
*/
inline Constraint
constraint(const Linear& c) {
  const Linear_Expression e = expression(c);
  return c.relation == 0 ? e == 0 : c.relation == 1 ? e >= 0 : e > 0;
}

/*!
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001158
*/
inline Congruence
congruence(const Linear& c, int modulus) {
  Congruence r = Congruence::create(expression(c), Coefficient(0));
  r.set_modulus(modulus);
  return r;
}

/*!
  \brief Represent exact affine predicates for box refinement oracles.
  \tparam T Scalar or control type selected for this verification family.
  \param v Literal coefficient vector or reference value.
  \return Complete literal or observed text record.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001020
*/
template <typename T>
std::string
record(const T& v) {
  std::ostringstream s;
  v.ascii_dump(s);
  return s.str();
}

/*!
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001019
*/
inline Rational_Box
box(const Product& p, bool classified = false) {
  Rational_Box r(p.axes.size(), p.forced_empty ? EMPTY : UNIVERSE);
  if (!p.forced_empty) {
    for (std::size_t i = 0; i < p.axes.size(); ++i) {
      if (!empty(p.axes[i])) {
        const Axis& a = p.axes[i];
        Rational_Interval v(UNIVERSE);
        if (!a.lower_infinite) {
          v.add_constraint(i_constraint(
            a.lower_open ? GREATER_THAN : GREATER_OR_EQUAL, a.lower, true));
        }
        if (!a.upper_infinite) {
          v.add_constraint(i_constraint(
            a.upper_open ? LESS_THAN : LESS_OR_EQUAL, a.upper, true));
        }
        r.set_interval(Variable(i), v);
      }
    }
    for (std::size_t i = 0; i < p.axes.size(); ++i) {
      if (empty(p.axes[i])) {
        r.set_interval(Variable(i), Rational_Interval(EMPTY));
        break;
      }
    }
  }
  if (classified) {
    (void)r.is_empty();
  }
  return r;
}

/*!
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001020
  @verifies PPL-SPEC-001029
  @verifies PPL-SPEC-001043
*/
template <typename I>
Product
observe(const Box<I>& b) {
  Product p{std::vector<Axis>(b.space_dimension()), b.is_empty()};
  if (p.forced_empty) {
    return p;
  }
  for (std::size_t i = 0; i < p.axes.size(); ++i) {
    Axis& a = p.axes[i];
    const I& v = b.get_interval(Variable(i));
    a.lower_infinite = v.lower_is_boundary_infinity();
    a.upper_infinite = v.upper_is_boundary_infinity();
    if (!a.lower_infinite) {
      assign_r(a.lower, v.lower(), ROUND_NOT_NEEDED);
      a.lower_open = v.lower_is_open();
    }
    if (!a.upper_infinite) {
      assign_r(a.upper, v.upper(), ROUND_NOT_NEEDED);
      a.upper_open = v.upper_is_open();
    }
  }
  return p;
}

/*!
  \brief Represent exact affine predicates for box refinement oracles.
  @verifies PPL-SPEC-001018
  @verifies PPL-SPEC-001019
  @verifies PPL-SPEC-001020
*/
struct Halfspace {
  std::vector<mpq_class> a;
  mpq_class b;
  bool strict;
};

/*!
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline bool
impossible(const Halfspace& h) {
  return std::all_of(h.a.begin(), h.a.end(),
                     [](const mpq_class& x) {
                       return x == 0;
                     }) &&
         (h.b < 0 || (h.b == 0 && h.strict));
}

// Exact Fourier-Motzkin elimination of an existentially quantified
// coordinate. This computes a polyhedral projection, independently of
// interval propagation.
/*!
  @verifies PPL-SPEC-001108
  @verifies PPL-SPEC-001119
  @verifies PPL-SPEC-001128
  @verifies PPL-SPEC-001133
  @verifies PPL-SPEC-001134
  @verifies PPL-SPEC-001222
  @verifies PPL-SPEC-001225
*/
inline std::vector<Halfspace>
eliminate(const std::vector<Halfspace>& hs, std::size_t k) {
  std::vector<Halfspace> result;
  for (const Halfspace& h : hs) {
    if (h.a[k] == 0) {
      result.push_back(h);
    }
  }
  for (const Halfspace& p : hs) {
    if (p.a[k] > 0) {
      for (const Halfspace& n : hs) {
        if (n.a[k] < 0) {
          Halfspace h{std::vector<mpq_class>(p.a.size()),
                      p.b / p.a[k] - n.b / n.a[k], p.strict || n.strict};
          for (std::size_t j = 0; j < h.a.size(); ++j) {
            h.a[j] = p.a[j] / p.a[k] - n.a[j] / n.a[k];
          }
          result.push_back(h);
        }
      }
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001020
*/
inline Product
halfspace_hull(const Product& entry, const std::vector<Halfspace>& cs) {
  const std::size_t n = entry.axes.size();
  Product result{std::vector<Axis>(n), empty(entry)};
  if (result.forced_empty) {
    return result;
  }
  std::vector<Halfspace> hs;
  for (std::size_t i = 0; i < n; ++i) {
    const Axis& a = entry.axes[i];
    if (!a.lower_infinite) {
      Halfspace h{std::vector<mpq_class>(n), -a.lower, a.lower_open};
      h.a[i] = -1;
      hs.push_back(h);
    }
    if (!a.upper_infinite) {
      Halfspace h{std::vector<mpq_class>(n), a.upper, a.upper_open};
      h.a[i] = 1;
      hs.push_back(h);
    }
  }
  hs.insert(hs.end(), cs.begin(), cs.end());
  if (n == 0) {
    for (const Halfspace& h : hs) {
      result.forced_empty |= impossible(h);
    }
    return result;
  }
  for (std::size_t target = 0; target < n; ++target) {
    std::vector<Halfspace> projected = hs;
    for (std::size_t k = 0; k < n; ++k) {
      if (k != target) {
        projected = eliminate(projected, k);
      }
    }
    for (const Halfspace& h : projected) {
      if (impossible(h)) {
        result.forced_empty = true;
        return result;
      }
      if (h.a[target] == 0) {
        continue;
      }
      const mpq_class limit = h.b / h.a[target];
      Axis bound;
      if (h.a[target] > 0) {
        bound.upper_infinite = false;
        bound.upper = limit;
        bound.upper_open = h.strict;
      } else {
        bound.lower_infinite = false;
        bound.lower = limit;
        bound.lower_open = h.strict;
      }
      result.axes[target] = intersect(result.axes[target], bound);
    }
  }
  return result;
}

/*!
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001019
*/
inline Product
exact_hull(const Product& entry, const std::vector<Linear>& cs) {
  if (empty(entry)) {
    return {std::vector<Axis>(entry.axes.size()), true};
  }
  std::vector<Halfspace> hs;
  for (const Linear& c : cs) {
    Halfspace h{std::vector<mpq_class>(entry.axes.size()), mpq_class(c.b),
                c.relation == 2};
    for (std::size_t i = 0; i < c.a.size(); ++i) {
      h.a[i] = -c.a[i];
    }
    hs.push_back(h);
    if (c.relation == 0) {
      for (mpq_class& a : h.a) {
        a = -a;
      }
      h.b = -h.b;
      hs.push_back(h);
    }
  }
  return halfspace_hull(entry, hs);
}

/*!
  @verifies PPL-SPEC-001016
  @verifies PPL-SPEC-001019
*/
inline std::vector<Product>
models(unsigned n) {
  std::vector<Product> r{{std::vector<Axis>(n), false},
                         {std::vector<Axis>(n), true}};
  Product closed{std::vector<Axis>(n, bounded(-3, 3)), false};
  r.push_back(closed);
  Product open = closed;
  for (unsigned i = 0; i < n; ++i) {
    open.axes[i] = bounded(q(-5, 2), q(7, 3), i % 2 == 0, i % 2 != 0);
  }
  r.push_back(open);
  Product rays = closed;
  for (unsigned i = 0; i < n; ++i) {
    rays.axes[i] = ray(i % 2 == 0 ? 0 : 1, i % 2 == 0, i % 2 == 0);
  }
  r.push_back(rays);
  if (n) {
    Product lazy = closed;
    lazy.axes[n - 1] = bounded(1, 0);
    r.push_back(lazy);
  }
  return r;
}

/*!
  @verifies PPL-SPEC-001019
*/
inline bool
sound(const Rational_Box& actual, const Product& entry, const Product& hull) {
  if (!actual.OK() || actual.space_dimension() != entry.axes.size()) {
    return false;
  }
  const Product value = observe(actual);
  return subset(hull, value) && subset(value, entry);
}
} // namespace Box_Refinement_Oracle
#endif // !defined(PPL_TEST_BOX_REFINEMENT_ORACLE_HH)

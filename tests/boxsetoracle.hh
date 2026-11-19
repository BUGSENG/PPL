/* Independent exact Cartesian and affine-range models for box operations.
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

#ifndef PPL_TEST_BOX_SET_ORACLE_HH
#define PPL_TEST_BOX_SET_ORACLE_HH 1

#include "Rational_Box.hh"
#include "Integer_Interval.hh"
#include <algorithm>
#include <functional>
#include <vector>

namespace Box_Set_Oracle {

using namespace Parma_Polyhedra_Library;

/*!
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
struct Axis {
  bool lower_infinite = true, upper_infinite = true;
  mpq_class lower = 0, upper = 0;
  bool lower_open = true, upper_open = true;
};

/*!
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-001036
*/
inline mpq_class
rational(int numerator, unsigned denominator) {
  mpq_class value(numerator, denominator);
  value.canonicalize();
  return value;
}

/*!
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
inline Axis
bounded(int lower, int upper, bool lo = false, bool up = false) {
  return {false, false, mpq_class(lower), mpq_class(upper), lo, up};
}

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
inline Axis
fractional(int lower, int upper, bool lo = false, bool up = false) {
  return {false, false, rational(lower, 2), rational(upper, 2), lo, up};
}

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
inline Axis
ray(int value, bool lower, bool open = false) {
  Axis result;
  if (lower) {
    result.lower_infinite = false;
    result.lower = value;
    result.lower_open = open;
  } else {
    result.upper_infinite = false;
    result.upper = value;
    result.upper_open = open;
  }
  return result;
}

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
*/
inline bool
empty(const Axis& a) {
  return !a.lower_infinite && !a.upper_infinite &&
         (a.lower > a.upper ||
          (a.lower == a.upper && (a.lower_open || a.upper_open)));
}

/*!
  @verifies PPL-SPEC-000975
*/
inline bool
member(const Axis& a, const mpq_class& x) {
  return !empty(a) &&
         (a.lower_infinite || a.lower < x ||
          (a.lower == x && !a.lower_open)) &&
         (a.upper_infinite || x < a.upper || (a.upper == x && !a.upper_open));
}

/*!
  @verifies PPL-SPEC-001036
*/
inline Axis
hull(const Axis& a, const Axis& b) {
  if (empty(a)) {
    return b;
  }
  if (empty(b)) {
    return a;
  }
  Axis r = a;
  if (b.lower_infinite) {
    r.lower_infinite = true;
  } else if (!a.lower_infinite) {
    if (b.lower < a.lower) {
      r.lower = b.lower;
      r.lower_open = b.lower_open;
    } else if (b.lower == a.lower) {
      r.lower_open = a.lower_open && b.lower_open;
    }
  }
  if (b.upper_infinite) {
    r.upper_infinite = true;
  } else if (!a.upper_infinite) {
    if (b.upper > a.upper) {
      r.upper = b.upper;
      r.upper_open = b.upper_open;
    } else if (b.upper == a.upper) {
      r.upper_open = a.upper_open && b.upper_open;
    }
  }
  return r;
}

/*!
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
inline Axis
intersect(const Axis& a, const Axis& b) {
  Axis r = a;
  if (!b.lower_infinite && (a.lower_infinite || b.lower > a.lower)) {
    r.lower_infinite = false;
    r.lower = b.lower;
    r.lower_open = b.lower_open;
  } else if (!b.lower_infinite && !a.lower_infinite && b.lower == a.lower) {
    r.lower_open = a.lower_open || b.lower_open;
  }
  if (!b.upper_infinite && (a.upper_infinite || b.upper < a.upper)) {
    r.upper_infinite = false;
    r.upper = b.upper;
    r.upper_open = b.upper_open;
  } else if (!b.upper_infinite && !a.upper_infinite && b.upper == a.upper) {
    r.upper_open = a.upper_open || b.upper_open;
  }
  return r;
}

/*!
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
struct Product {
  std::vector<Axis> axes;
  bool forced_empty = false;
};

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-001036
*/
inline bool
empty(const Product& p) {
  return p.forced_empty ||
         std::any_of(p.axes.begin(), p.axes.end(), [](const Axis& a) {
           return empty(a);
         });
}

/*!
  \brief Evaluate membership in the independent literal box model.
  \param p Reference point, product or borrowed storage address.
  \param x First source entry value in the independent comparison.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000976
  @verifies PPL-SPEC-000977
  @verifies PPL-SPEC-000979
  @verifies PPL-SPEC-000980
*/
inline bool
member(const Product& p, const std::vector<mpq_class>& x) {
  if (empty(p)) {
    return false;
  }
  for (std::size_t i = 0; i < p.axes.size(); ++i) {
    if (!member(p.axes[i], x[i])) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-001036
*/
inline Product
hull(const Product& a, const Product& b) {
  if (empty(a)) {
    return b;
  }
  if (empty(b)) {
    return a;
  }
  Product r = a;
  for (std::size_t i = 0; i < r.axes.size(); ++i) {
    r.axes[i] = hull(a.axes[i], b.axes[i]);
  }
  return r;
}

/*!
  @verifies PPL-SPEC-001037
*/
inline Product
intersect(const Product& a, const Product& b) {
  Product r = a;
  r.forced_empty = empty(a) || empty(b);
  if (!r.forced_empty) {
    for (std::size_t i = 0; i < r.axes.size(); ++i) {
      r.axes[i] = intersect(a.axes[i], b.axes[i]);
    }
  }
  return r;
}

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
*/
inline bool
same(const Axis& a, const Axis& b) {
  return a.lower_infinite == b.lower_infinite &&
         a.upper_infinite == b.upper_infinite &&
         (a.lower_infinite ||
          (a.lower == b.lower && a.lower_open == b.lower_open)) &&
         (a.upper_infinite ||
          (a.upper == b.upper && a.upper_open == b.upper_open));
}

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-001036
*/
inline bool
same(const Product& a, const Product& b) {
  if (a.axes.size() != b.axes.size() || empty(a) != empty(b)) {
    return false;
  }
  if (empty(a)) {
    return true;
  }
  for (std::size_t i = 0; i < a.axes.size(); ++i) {
    if (!same(a.axes[i], b.axes[i])) {
      return false;
    }
  }
  return true;
}

/*!
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
*/
template <typename I>
I
interval(const Axis& a) {
  I r(UNIVERSE);
  if (empty(a)) {
    return I(EMPTY);
  }
  if (!a.lower_infinite) {
    r.add_constraint(i_constraint(
      a.lower_open ? GREATER_THAN : GREATER_OR_EQUAL, a.lower, true));
  }
  if (!a.upper_infinite) {
    r.add_constraint(
      i_constraint(a.upper_open ? LESS_THAN : LESS_OR_EQUAL, a.upper, true));
  }
  return r;
}

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-001036
*/
template <typename I>
Box<I>
box(const Product& p, bool classified = false) {
  Box<I> r(p.axes.size(), p.forced_empty ? EMPTY : UNIVERSE);
  if (!p.forced_empty) {
    for (std::size_t i = 0; i < p.axes.size(); ++i) {
      if (!empty(p.axes[i])) {
        r.set_interval(Variable(i), interval<I>(p.axes[i]));
      }
    }
    for (std::size_t i = 0; i < p.axes.size(); ++i) {
      if (empty(p.axes[i])) {
        r.set_interval(Variable(i), I(EMPTY));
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
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
template <typename I>
Product
observe(const Box<I>& b) {
  Product r{std::vector<Axis>(b.space_dimension()), b.is_empty()};
  if (r.forced_empty) {
    return r;
  }
  for (std::size_t i = 0; i < r.axes.size(); ++i) {
    const I& v = b.get_interval(Variable(i));
    Axis& a = r.axes[i];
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
  return r;
}

/*!
  @verifies PPL-SPEC-000721
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
template <typename I>
bool
matches(const Box<I>& b, const Product& p) {
  return b.OK() && same(observe(b), p);
}

/*!
  \brief Check exact box unions using independent coordinate-cell partitions.
  @verifies PPL-SPEC-000978
*/
struct Cell {
  Axis region;
  mpq_class witness;
};

/*!
  \brief Check exact box unions using independent coordinate-cell partitions.
  \param models Independent collection of reference geometries.
  \param coordinate Coordinate selected in the independent model.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000978
*/
inline std::vector<Cell>
cells(const std::vector<Product>& models, std::size_t coordinate) {
  std::vector<mpq_class> limits;
  for (const auto& p : models) {
    if (!empty(p)) {
      const Axis& a = p.axes[coordinate];
      if (!a.lower_infinite) {
        limits.push_back(a.lower);
      }
      if (!a.upper_infinite) {
        limits.push_back(a.upper);
      }
    }
  }
  std::sort(limits.begin(), limits.end());
  limits.erase(std::unique(limits.begin(), limits.end()), limits.end());
  if (limits.empty()) {
    return {{Axis{}, 0}};
  }
  Axis left;
  left.upper_infinite = false;
  left.upper = limits.front();
  std::vector<Cell> r{{left, limits.front() - 1}};
  for (std::size_t i = 0; i < limits.size(); ++i) {
    Axis point{false, false, limits[i], limits[i], false, false};
    r.push_back({point, limits[i]});
    if (i + 1 < limits.size()) {
      r.push_back({{false, false, limits[i], limits[i + 1], true, true},
                   (limits[i] + limits[i + 1]) / 2});
    }
  }
  Axis right;
  right.lower_infinite = false;
  right.lower = limits.back();
  r.push_back({right, limits.back() + 1});
  return r;
}

/*!
  \brief Endpoint points and intervening open cells partition the whole real
    space. Membership in every input product is constant on each Cartesian
    cell.
  \param models Independent collection of reference geometries.
  \param visitor Callback observing the selected coefficient or support
    entries.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000978
*/
inline bool
visit_cells(const std::vector<Product>& models,
            const std::function<bool(const std::vector<mpq_class>&,
                                     const std::vector<Axis>&)>& visitor) {
  const std::size_t n = models.front().axes.size();
  std::vector<std::vector<Cell>> columns;
  for (std::size_t i = 0; i < n; ++i) {
    columns.push_back(cells(models, i));
  }
  std::vector<mpq_class> point(n);
  std::vector<Axis> regions(n);
  std::function<bool(std::size_t)> visit = [&](std::size_t i) {
    if (i == n) {
      return visitor(point, regions);
    }
    for (const auto& c : columns[i]) {
      point[i] = c.witness;
      regions[i] = c.region;
      if (!visit(i + 1)) {
        return false;
      }
    }
    return true;
  };
  return visit(0);
}

/*!
  \brief Check exact box unions using independent coordinate-cell partitions.
  \param a First exact input of the independent arithmetic model.
  \param b Second exact input of the independent arithmetic model.
  \param joined Independently expected Cartesian union hull.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000978
*/
inline bool
exact_union(const Product& a, const Product& b, const Product& joined) {
  return visit_cells({a, b, joined}, [&](const auto& point, const auto&) {
    return member(joined, point) == (member(a, point) || member(b, point));
  });
}

/*!
  \brief Compute an independent exact box difference hull.
  \param a First exact input of the independent arithmetic model.
  \param b Second exact input of the independent arithmetic model.
  \param close_finite Whether the finite reference endpoint is included.
  \return Value or reference-model result used by the selected control.
  @verifies PPL-SPEC-000979
*/
inline Product
difference_hull(const Product& a, const Product& b,
                bool close_finite = false) {
  Product out{std::vector<Axis>(a.axes.size()), true};
  visit_cells({a, b}, [&](const auto& point, const auto& regions) {
    if (member(a, point) && !member(b, point)) {
      if (out.forced_empty) {
        out.axes = regions;
        out.forced_empty = false;
      } else {
        for (std::size_t i = 0; i < regions.size(); ++i) {
          out.axes[i] = hull(out.axes[i], regions[i]);
        }
      }
    }
    return true;
  });
  if (close_finite && !empty(out)) {
    for (auto& axis : out.axes) {
      if (!axis.lower_infinite) {
        axis.lower_open = false;
      }
      if (!axis.upper_infinite) {
        axis.upper_open = false;
      }
    }
  }
  return out;
}

/*!
  \brief Check independent box context meet-preservation obligations.
  \param before Entry state retained for the independent comparison.
  \param context Independent context used to compare preserved intersections.
  \param after Observed state after the controlled operation.
  \return Observed or independently modeled condition used by this control.
  @verifies PPL-SPEC-000980
*/
inline bool
context_obligations(const Product& before, const Product& context,
                    const Product& after) {
  return visit_cells(
    {before, context, after}, [&](const auto& point, const auto&) {
      const bool x = member(before, point), y = member(context, point),
                 z = member(after, point);
      return (!x || z) && ((x && y) == (z && y));
    });
}

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001157
  @verifies PPL-SPEC-001158
*/
inline Axis
affine_range(const Product& p, const std::vector<int>& coefficients,
             int constant) {
  Axis r = bounded(constant, constant);
  for (std::size_t i = 0; i < coefficients.size(); ++i) {
    const int c = coefficients[i];
    if (c == 0) {
      continue;
    }
    const Axis& a = p.axes[i];
    const bool positive = c > 0;
    const bool li = positive ? a.lower_infinite : a.upper_infinite,
               ui = positive ? a.upper_infinite : a.lower_infinite;
    if (li) {
      r.lower_infinite = true;
    } else if (!r.lower_infinite) {
      r.lower += c * (positive ? a.lower : a.upper);
      r.lower_open |= positive ? a.lower_open : a.upper_open;
    }
    if (ui) {
      r.upper_infinite = true;
    } else if (!r.upper_infinite) {
      r.upper += c * (positive ? a.upper : a.lower);
      r.upper_open |= positive ? a.upper_open : a.lower_open;
    }
  }
  return r;
}

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-001067
  @verifies PPL-SPEC-001068
  @verifies PPL-SPEC-001157
  @verifies PPL-SPEC-001158
*/
inline Poly_Con_Relation
flags(bool any, bool all, bool saturation) {
  auto r = Poly_Con_Relation::nothing();
  if (!any) {
    r = r && Poly_Con_Relation::is_disjoint();
  }
  if (all) {
    r = r && Poly_Con_Relation::is_included();
  }
  if (any && !all) {
    r = r && Poly_Con_Relation::strictly_intersects();
  }
  if (saturation) {
    r = r && Poly_Con_Relation::saturates();
  }
  return r;
}

/*!
  @verifies PPL-SPEC-000973
*/
inline Poly_Con_Relation
constraint_relation(const Product& p, const std::vector<int>& a, int b,
                    int relation) {
  if (empty(p)) {
    return flags(false, true, true);
  }
  const Axis r = affine_range(p, a, b);
  const bool saturation =
    !r.lower_infinite && !r.upper_infinite && r.lower == 0 && r.upper == 0;
  if (relation == 0) {
    return flags(member(r, 0), saturation, saturation);
  }
  const bool any = r.upper_infinite || r.upper > 0 ||
                   (relation == 1 && r.upper == 0 && !r.upper_open);
  const bool all =
    !r.lower_infinite &&
    (r.lower > 0 || (r.lower == 0 && (relation == 1 || r.lower_open)));
  return flags(any, all, saturation);
}

/*!
  @verifies PPL-SPEC-000974
*/
inline Poly_Con_Relation
congruence_relation(const Product& p, const std::vector<int>& a, int b,
                    unsigned modulus) {
  if (modulus == 0) {
    return constraint_relation(p, a, b, 0);
  }
  if (empty(p)) {
    return flags(false, true, true);
  }
  const Axis r = affine_range(p, a, b);
  bool any;
  if (r.lower_infinite || r.upper_infinite) {
    any = true;
  } else {
    mpq_class quotient = r.lower / modulus;
    mpz_class k;
    mpz_cdiv_q(k.get_mpz_t(), quotient.get_num_mpz_t(),
               quotient.get_den_mpz_t());
    if (r.lower_open && mpq_class(k) * modulus == r.lower) {
      ++k;
    }
    any = member(r, mpq_class(k) * modulus);
  }
  bool all = false;
  if (!r.lower_infinite && !r.upper_infinite && r.lower == r.upper) {
    const mpq_class quotient = r.lower / modulus;
    all = quotient.get_den() == 1;
  }
  return flags(any, all, all);
}

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
inline std::vector<Axis>
alphabet(bool closed = false) {
  std::vector<Axis> a = {Axis{},
                         bounded(1, 0),
                         bounded(-1, -1),
                         bounded(0, 0),
                         bounded(1, 1),
                         bounded(-1, 1),
                         bounded(-1, 1, true, true),
                         bounded(-1, 0),
                         bounded(0, 1),
                         bounded(-1, 0, true, false),
                         bounded(0, 1, false, true),
                         ray(-1, true),
                         ray(1, false),
                         ray(0, true, true),
                         ray(0, false, true),
                         fractional(-1, 3, false, true),
                         bounded(2, 3)};
  if (closed) {
    a.erase(
      std::remove_if(a.begin(), a.end(),
                     [](const Axis& x) {
                       return (!x.lower_infinite &&
                               (x.lower_open || x.lower.get_den() != 1)) ||
                              (!x.upper_infinite &&
                               (x.upper_open || x.upper.get_den() != 1));
                     }),
      a.end());
  }
  return a;
}

/*!
  @verifies PPL-SPEC-000973
  @verifies PPL-SPEC-000974
  @verifies PPL-SPEC-000975
  @verifies PPL-SPEC-001034
  @verifies PPL-SPEC-001035
  @verifies PPL-SPEC-001036
  @verifies PPL-SPEC-001037
*/
inline std::vector<Product>
products(unsigned dimension, bool closed = false) {
  const auto a = alphabet(closed);
  std::vector<Product> result;
  if (dimension == 0) {
    return {{{}, false}, {{}, true}};
  }
  if (dimension == 1) {
    for (const auto& x : a) {
      result.push_back({{x}, false});
    }
  } else if (dimension == 2) {
    const std::vector<unsigned> choices =
      closed ? std::vector<unsigned>{0, 2, 3, 5, 6, 7, 8, 9}
             : std::vector<unsigned>{0, 3, 5, 6, 7, 8, 11, 12};
    for (unsigned i : choices) {
      for (unsigned j : choices) {
        if (i < a.size() && j < a.size()) {
          result.push_back({{a[i], a[j]}, false});
        }
      }
    }
    result.push_back({{a[1], Axis{}}, false});
    result.push_back({{Axis{}, a[1]}, false});
  } else {
    result.push_back({std::vector<Axis>(dimension), false});
    for (unsigned n = 0; n < dimension; ++n) {
      for (const Axis& v : {bounded(-1, 1), bounded(2, 3), ray(0, true)}) {
        Product p{std::vector<Axis>(dimension), false};
        p.axes[n] = v;
        result.push_back(p);
      }
    }
  }
  result.push_back({std::vector<Axis>(dimension), true});
  return result;
}
} // namespace Box_Set_Oracle
#endif // !defined(PPL_TEST_BOX_SET_ORACLE_HH)

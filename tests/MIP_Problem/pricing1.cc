/* Test exact steepest-edge pricing against rational score oracles.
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

bool test_pricing_bounds();

namespace {

#if PPL_USE_SPARSE_MATRIX
using Pricing_Row = Sparse_Row;
#else
using Pricing_Row = Dense_Row;
#endif

template <class Tag, typename Tag::type Member>
struct Pricing_Access {
  friend typename Tag::type member(Tag) { return Member; }
};
struct Tableau {
  using type = Matrix<Pricing_Row> MIP_Problem::*;
  friend type member(Tableau);
};
struct Cost {
  using type = Pricing_Row MIP_Problem::*;
  friend type member(Cost);
};
struct Basis {
  using type = std::vector<dimension_type> MIP_Problem::*;
  friend type member(Basis);
};
struct Choose {
  using type = dimension_type (MIP_Problem::*)() const;
  friend type member(Choose);
};
template struct Pricing_Access<Tableau, &MIP_Problem::tableau>;
template struct Pricing_Access<Cost, &MIP_Problem::working_cost>;
template struct Pricing_Access<Basis, &MIP_Problem::base>;
template struct Pricing_Access<Choose,
                               &MIP_Problem::steepest_edge_exact_entering_index>;

#ifdef PPL_GMP_INTEGERS

// Populate just the tableau, basis and cost read by the pricing query.  The
// oracle sums rational squared ratios directly, without a common basis LCM,
// leading-bit bounds, pruning, or the implementation's cross products.
bool
matches_rational_scores(unsigned bits, unsigned pattern, unsigned rows) {
  constexpr dimension_type candidates[] = {1, 3, 17, 33, 65};
  constexpr dimension_type columns = 80;
  MIP_Problem problem;
  auto& tableau = problem.*member(Tableau{});
  auto& cost = problem.*member(Cost{});
  auto& basis = problem.*member(Basis{});
  tableau.resize(rows, columns);
  cost.resize(columns);
  const int sign = pattern % 2 == 0 ? 1 : -1;
  cost[columns - 1] = sign;
  const mpz_class scale = mpz_class(1) << bits;
  for (unsigned i = 0; i != rows; ++i) {
    basis.push_back(70 + i);
    tableau[i][basis.back()] = (i % 2 == 0 ? scale : -scale) + (2 * i + 1);
    if (tableau[i].get(basis.back()) == 0) {
      tableau[i][basis.back()] = 1;
    }
    tableau[i][0] = scale * scale;
    // A large entry outside the candidate set must not enter any norm.
    tableau[i][7] = scale * scale + 1;
  }
  for (unsigned j = 0; j != 5; ++j) {
    if (pattern == 0 || (pattern == 1 && j != 2)) {
      continue;
    }
    cost[candidates[j]] = sign * (pattern == 4 ? scale + j : mpz_class(j + 1));
    if (pattern >= 5) {
      cost[candidates[j]] = sign;
    }
    if (pattern == 10 && j % 2 == 0) {
      cost[candidates[j]] = -sign;
    }
    for (unsigned i = 0; i != rows; ++i) {
      mpz_class entry;
      if (pattern == 2) {
        entry = (i + 1) * (j + 1);
      }
      else if (pattern == 3 || pattern == 4) {
        entry = ((i + j) % 3 == 0 ? scale : -scale) + (3 * i + 7 * j + 1);
      }
      else if (pattern == 5) {
        entry = scale + i; // Equal scores: retain reverse column ordering.
      }
      else if (pattern == 6 || pattern == 7) {
        entry = scale + (pattern == 6 ? j : 4 - j); // Close, unequal scores.
      }
      else if (pattern == 8) {
        entry = j == 0 ? scale * scale : mpz_class(j);
      }
      else if (pattern == 9) {
        entry = j == 4 ? scale * scale : mpz_class(4 - j);
      }
      else {
        entry = (i + j) % 2 == 0 ? mpz_class(0) : scale + (i + 1) * (j + 2);
      }
      if (entry != 0) {
        tableau[i][candidates[j]] = entry;
      }
    }
  }
  dimension_type expected = 0;
  mpq_class best;
  for (unsigned j = 5; j-- > 0;) {
    const dimension_type column = candidates[j];
    if (sgn(cost.get(column)) != sign) {
      continue;
    }
    mpq_class norm = 1;
    for (unsigned i = 0; i != rows; ++i) {
      mpq_class ratio(tableau[i].get(column), tableau[i].get(basis[i]));
      ratio.canonicalize();
      norm += ratio * ratio;
    }
    const mpq_class score = mpq_class(cost.get(column) * cost.get(column)) / norm;
    if (expected == 0 || score > best) {
      expected = column;
      best = score;
    }
  }
  const dimension_type actual = (problem.*member(Choose{}))();
  if (actual != expected) {
    nout << "bits=" << bits << " pattern=" << pattern << " rows=" << rows
         << " expected=" << expected << " actual=" << actual << '\n';
    return false;
  }
  return true;
}

#endif // defined(PPL_GMP_INTEGERS)

/*! @verifies PPL-SPEC-001480 */
bool
exact_pricing_matches_rational_oracles() {
#ifdef PPL_GMP_INTEGERS
  for (unsigned bits : {0U, 16U, 64U, 256U, 1024U, 2048U, 8192U}) {
    for (unsigned pattern = 0; pattern != 11; ++pattern) {
      for (unsigned rows : {0U, 1U, 3U, 7U}) {
        if (!matches_rational_scores(bits, pattern, rows)) {
          return false;
        }
      }
    }
  }
#endif
  return true;
}

} // namespace

BEGIN_MAIN
  DO_TEST(test_pricing_bounds);
  DO_TEST(exact_pricing_matches_rational_oracles);
END_MAIN

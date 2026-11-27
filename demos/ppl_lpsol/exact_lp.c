/* Check the imported LP without GLPK's input approximation or double sums.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   This file is part of the Parma Polyhedra Library (PPL), distributed under
   the GNU Affero General Public License, version 3 only. There is NO WARRANTY.
   See COPYING for the license terms. */
#include "ppl-config.h"
#include <gmp.h>
#if defined(PPL_HAVE_GLPK_GLPK_H)
#include <glpk/glpk.h>
#else
#include <glpk.h>
#endif
#include "exact_lp.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

/*! @satisfies PPL-SPEC-001705 */
extern void fatal(const char* format, ...);

/*! @satisfies PPL-SPEC-001705 */
static void*
allocate(size_t count, size_t size) {
  void* p;
  if (count > SIZE_MAX / size)
    fatal("exact LP check: allocation size overflow");
  p = calloc(count ? count : 1, size);
  if (p == NULL)
    fatal("exact LP check: out of memory");
  return p;
}

/*! @satisfies PPL-SPEC-001705 */
static mpq_t*
rationals(size_t count) {
  size_t i;
  mpq_t* q = allocate(count, sizeof(mpq_t));
  for (i = 0; i < count; ++i)
    mpq_init(q[i]);
  return q;
}

/*! @satisfies PPL-SPEC-001705 */
static void
clear_rationals(mpq_t* q, size_t count) {
  size_t i;
  for (i = 0; i < count; ++i)
    mpq_clear(q[i]);
  free(q);
}

/*! @satisfies PPL-SPEC-001705 */
static int
has_lower(int type) {
  return type == GLP_LO || type == GLP_DB || type == GLP_FX;
}

/*! @satisfies PPL-SPEC-001705 */
static int
has_upper(int type) {
  return type == GLP_UP || type == GLP_DB || type == GLP_FX;
}

/*! Every finite double is dyadic. The column substitution y = 2^p x
   clears its bounds. Positive row/objective scalings then clear all other
   denominators. Integral doubles take GLPK's exact conversion path (see
   glp_exact's load_data/set_d_eps), independently of its approximation
   heuristics and the compiler's floating point evaluation precision.

  @satisfies PPL-SPEC-001705
*/
static int
denominator_power(double value, int division_power) {
  mpq_t q;
  int power;
  mpq_init(q);
  mpq_set_d(q, value);
  mpq_div_2exp(q, q, (mp_bitcnt_t) division_power);
  power = (int) mpz_sizeinbase(mpq_denref(q), 2) - 1;
  mpq_clear(q);
  return power;
}

/*! @satisfies PPL-SPEC-001705 */
static int
scale_double(double value, int power, double* result) {
  mpq_t original, scaled;
  int ok;
  *result = ldexp(value, power);
  if (!isfinite(*result) || *result != floor(*result))
    return 0;
  mpq_init(original);
  mpq_init(scaled);
  mpq_set_d(original, value);
  if (power >= 0)
    mpq_mul_2exp(original, original, (mp_bitcnt_t) power);
  else
    mpq_div_2exp(original, original, (mp_bitcnt_t) -power);
  mpq_set_d(scaled, *result);
  ok = mpq_equal(original, scaled);
  mpq_clear(scaled);
  mpq_clear(original);
  return ok;
}

/*! @satisfies PPL-SPEC-001705 */
static int
scale_bounds(glp_prob* lp, int row, int index, int power) {
  int type = row ? glp_get_row_type(lp, index) : glp_get_col_type(lp, index);
  double lb = 0, ub = 0;
  if (has_lower(type)
      && !scale_double(row ? glp_get_row_lb(lp, index)
                           : glp_get_col_lb(lp, index), power, &lb))
    return 0;
  if (has_upper(type)
      && !scale_double(row ? glp_get_row_ub(lp, index)
                           : glp_get_col_ub(lp, index), power, &ub))
    return 0;
  if (row)
    glp_set_row_bnds(lp, index, type, lb, ub);
  else
    glp_set_col_bnds(lp, index, type, lb, ub);
  return 1;
}

/*! @satisfies PPL-SPEC-001705 */
static int
normalize(glp_prob* lp, int* objective_power) {
  int m = glp_get_num_rows(lp), n = glp_get_num_cols(lp);
  int* powers = allocate((size_t) n + 1, sizeof(int));
  int* indices = allocate((size_t) n + 1, sizeof(int));
  double* values = allocate((size_t) n + 1, sizeof(double));
  int i, j, k, len, power, p, ok = 0;
  double value;
  for (j = 1; j <= n; ++j) {
    int type = glp_get_col_type(lp, j);
    power = 0;
    if (has_lower(type))
      power = denominator_power(glp_get_col_lb(lp, j), 0);
    if (has_upper(type)) {
      p = denominator_power(glp_get_col_ub(lp, j), 0);
      if (p > power) power = p;
    }
    powers[j] = power;
    if (!scale_bounds(lp, 0, j, power)) goto done;
  }
  for (i = 1; i <= m; ++i) {
    int type = glp_get_row_type(lp, i);
    power = 0;
    if (has_lower(type)) power = denominator_power(glp_get_row_lb(lp, i), 0);
    if (has_upper(type)) {
      p = denominator_power(glp_get_row_ub(lp, i), 0);
      if (p > power) power = p;
    }
    len = glp_get_mat_row(lp, i, indices, values);
    for (k = 1; k <= len; ++k) {
      p = denominator_power(values[k], powers[indices[k]]);
      if (p > power) power = p;
    }
    if (!scale_bounds(lp, 1, i, power)) goto done;
    for (k = 1; k <= len; ++k)
      if (!scale_double(values[k], power - powers[indices[k]], &values[k]))
        goto done;
    glp_set_mat_row(lp, i, len, indices, values);
  }
  power = denominator_power(glp_get_obj_coef(lp, 0), 0);
  for (j = 1; j <= n; ++j) {
    p = denominator_power(glp_get_obj_coef(lp, j), powers[j]);
    if (p > power) power = p;
  }
  for (j = 0; j <= n; ++j) {
    if (!scale_double(glp_get_obj_coef(lp, j), power - powers[j], &value))
      goto done;
    glp_set_obj_coef(lp, j, value);
  }
  *objective_power = power;
  ok = 1;
 done:
  free(values);
  free(indices);
  free(powers);
  return ok;
}

/*! Fraction-free LDU factorization, with a row permutation and primitive
   integer rows. Reuse the same factors for primal and transposed solves.

  @satisfies PPL-SPEC-001705
*/
struct basis_factor {
  size_t n;
  mpz_t* a;
  size_t* row;
  mpz_t* scale;
};

/*! @satisfies PPL-SPEC-001705 */
typedef struct basis_factor basis_factor;

/*! @satisfies PPL-SPEC-001705 */
static int
factorize(basis_factor* f, size_t n, mpz_t* a) {
  size_t i, j, k, pivot;
  mpz_t previous, product, t;
  int ok = 0;
  f->n = n;
  f->a = a;
  f->row = allocate(n, sizeof(size_t));
  f->scale = allocate(n, sizeof(mpz_t));
  for (i = 0; i < n; ++i) {
    f->row[i] = i;
    mpz_init(f->scale[i]);
    for (j = 0; j < n; ++j)
      mpz_gcd(f->scale[i], f->scale[i], a[i*n+j]);
    if (mpz_sgn(f->scale[i]) == 0) mpz_set_ui(f->scale[i], 1);
    if (mpz_cmp_ui(f->scale[i], 1) != 0)
      for (j = 0; j < n; ++j)
        if (mpz_sgn(a[i*n+j]) != 0)
          mpz_divexact(a[i*n+j], a[i*n+j], f->scale[i]);
  }
  mpz_inits(previous, product, t, NULL);
  mpz_set_ui(previous, 1);
  for (k = 0; k < n; ++k) {
    for (pivot = k; pivot < n && mpz_sgn(a[pivot*n+k]) == 0; ++pivot) {}
    if (pivot == n) goto done;
    if (pivot != k) {
      size_t row = f->row[k];
      f->row[k] = f->row[pivot];
      f->row[pivot] = row;
      /* Earlier columns contain L's multipliers, so swap them too. */
      for (j = 0; j < n; ++j) mpz_swap(a[k*n+j], a[pivot*n+j]);
    }
    for (i = k+1; i < n; ++i) {
      if (mpz_sgn(a[i*n+k]) == 0 && mpz_cmp(a[k*n+k], previous) == 0)
        continue;
      for (j = k+1; j < n; ++j) {
        if (mpz_sgn(a[i*n+j]) == 0
            && (mpz_sgn(a[i*n+k]) == 0 || mpz_sgn(a[k*n+j]) == 0))
          continue;
        mpz_mul(product, a[k*n+k], a[i*n+j]);
        if (mpz_sgn(a[i*n+k]) != 0 && mpz_sgn(a[k*n+j]) != 0) {
          mpz_mul(t, a[i*n+k], a[k*n+j]);
          mpz_sub(product, product, t);
        }
        if (!mpz_divisible_p(product, previous)) goto done;
        mpz_divexact(a[i*n+j], product, previous);
      }
    }
    mpz_set(previous, a[k*n+k]);
  }
  ok = 1;
 done:
  mpz_clears(previous, product, t, NULL);
  return ok;
}

/*! @satisfies PPL-SPEC-001705 */
static void
clear_factor(basis_factor* f) {
  size_t i;
  for (i = 0; i < f->n; ++i) mpz_clear(f->scale[i]);
  free(f->scale);
  free(f->row);
}

/*! @satisfies PPL-SPEC-001705 */
static void
solve(const basis_factor* f, mpq_t* rhs, mpq_t* result, int transpose) {
  size_t n = f->n, i, j;
  mpz_t* a = f->a;
  mpq_t* v = rationals(n);
  mpq_t q;
  mpz_t diagonal;
  mpq_init(q);
  mpz_init(diagonal);
  /* B = G P^-1 L D^-1 U. First solve L v = P G^-1 rhs,
     or U^T v = rhs for the transposed system. */
  for (i = 0; i < n; ++i) {
    mpq_set(v[i], rhs[transpose ? i : f->row[i]]);
    if (!transpose) {
      mpq_set_z(q, f->scale[f->row[i]]);
      mpq_div(v[i], v[i], q);
    }
    for (j = 0; j < i; ++j) {
      mpz_srcptr entry = a[transpose ? j*n+i : i*n+j];
      if (mpz_sgn(entry) == 0 || mpq_sgn(v[j]) == 0) continue;
      mpq_set_z(q, entry);
      mpq_mul(q, q, v[j]);
      mpq_sub(v[i], v[i], q);
    }
    mpq_set_z(q, a[i*n+i]);
    mpq_div(v[i], v[i], q);
  }
  for (i = 0; i < n; ++i) {
    mpz_set(diagonal, a[i*n+i]);
    if (i != 0) mpz_mul(diagonal, diagonal, a[(i-1)*n+i-1]);
    mpq_set_z(q, diagonal);
    mpq_mul(v[i], v[i], q);
  }
  /* Solve U v = D v, or L^T v = D v. */
  for (i = n; i-- > 0;) {
    for (j = i+1; j < n; ++j) {
      mpz_srcptr entry = a[transpose ? j*n+i : i*n+j];
      if (mpz_sgn(entry) == 0 || mpq_sgn(v[j]) == 0) continue;
      mpq_set_z(q, entry);
      mpq_mul(q, q, v[j]);
      mpq_sub(v[i], v[i], q);
    }
    mpq_set_z(q, a[i*n+i]);
    mpq_div(v[i], v[i], q);
  }
  for (i = 0; i < n; ++i) {
    if (transpose) {
      mpq_set_z(q, f->scale[f->row[i]]);
      mpq_div(result[f->row[i]], v[i], q);
    }
    else
      mpq_set(result[i], v[i]);
  }
  mpz_clear(diagonal);
  mpq_clear(q);
  clear_rationals(v, n);
}

/*! @satisfies PPL-SPEC-001705 */
static int
nonbasic_value(int status, double lb, double ub, mpq_t value) {
  switch (status) {
  case GLP_NL: case GLP_NS: mpq_set_d(value, lb); return 1;
  case GLP_NU: mpq_set_d(value, ub); return 1;
  case GLP_NF: mpq_set_ui(value, 0, 1); return 1;
  default: return 0;
  }
}

/*! @satisfies PPL-SPEC-001705 */
static int
primal_feasible(int type, double lb, double ub, mpq_srcptr value, mpq_t q) {
  if (has_lower(type)) {
    mpq_set_d(q, lb);
    if (mpq_cmp(value, q) < 0) return 0;
  }
  if (has_upper(type)) {
    mpq_set_d(q, ub);
    if (mpq_cmp(value, q) > 0) return 0;
  }
  return 1;
}

/*! Verify primal feasibility, dual feasibility and complementary slackness
   using the original coefficients and bounds. Floating-point values are
   only candidates: no tolerance enters this certificate.

  @satisfies PPL-SPEC-001705
*/
static int
check_certificate(glp_prob* lp, mpq_t* x, mpq_t* pi, mpq_t optimum) {
  int m = glp_get_num_rows(lp), n = glp_get_num_cols(lp);
  int* indices = allocate((size_t) n + 1, sizeof(int));
  double* values = allocate((size_t) n + 1, sizeof(double));
  mpq_t* reduced = rationals((size_t) n + 1);
  mpq_t q, sum, cost;
  int i, j, k, len, sign, at_lower, at_upper, type, ok = 0;
  int direction = glp_get_obj_dir(lp) == GLP_MIN ? 1 : -1;
  mpq_inits(q, sum, cost, NULL);
  for (j = 1; j <= n; ++j)
    mpq_set_d(reduced[j], glp_get_obj_coef(lp, j));
  for (i = 1; i <= m; ++i) {
    mpq_set_ui(sum, 0, 1);
    len = glp_get_mat_row(lp, i, indices, values);
    for (k = 1; k <= len; ++k) {
      mpq_set_d(q, values[k]);
      if (mpq_sgn(x[indices[k]]) != 0) {
        mpq_mul(q, q, x[indices[k]]);
        mpq_add(sum, sum, q);
      }
      if (mpq_sgn(pi[i]) != 0) {
        mpq_set_d(q, values[k]);
        mpq_mul(q, q, pi[i]);
        mpq_sub(reduced[indices[k]], reduced[indices[k]], q);
      }
    }
    type = glp_get_row_type(lp, i);
    if (!primal_feasible(type, glp_get_row_lb(lp, i),
                          glp_get_row_ub(lp, i), sum, q)) goto done;
    at_lower = at_upper = 0;
    if (has_lower(type)) {
      mpq_set_d(q, glp_get_row_lb(lp, i));
      at_lower = mpq_equal(sum, q);
    }
    if (has_upper(type)) {
      mpq_set_d(q, glp_get_row_ub(lp, i));
      at_upper = mpq_equal(sum, q);
    }
    sign = mpq_sgn(pi[i]) * direction;
    if ((sign > 0 && !at_lower) || (sign < 0 && !at_upper)) goto done;
  }
  mpq_set_d(cost, glp_get_obj_coef(lp, 0));
  for (j = 1; j <= n; ++j) {
    type = glp_get_col_type(lp, j);
    if (!primal_feasible(type, glp_get_col_lb(lp, j),
                          glp_get_col_ub(lp, j), x[j], q)) goto done;
    at_lower = at_upper = 0;
    if (has_lower(type)) {
      mpq_set_d(q, glp_get_col_lb(lp, j));
      at_lower = mpq_equal(x[j], q);
    }
    if (has_upper(type)) {
      mpq_set_d(q, glp_get_col_ub(lp, j));
      at_upper = mpq_equal(x[j], q);
    }
    sign = mpq_sgn(reduced[j]) * direction;
    if ((sign > 0 && !at_lower) || (sign < 0 && !at_upper)) goto done;
    if (mpq_sgn(x[j]) != 0) {
      mpq_set_d(q, glp_get_obj_coef(lp, j));
      mpq_mul(q, q, x[j]);
      mpq_add(cost, cost, q);
    }
  }
  mpq_set(optimum, cost);
  ok = 1;
 done:
  mpq_clears(q, sum, cost, NULL);
  clear_rationals(reduced, (size_t) n + 1);
  free(values);
  free(indices);
  return ok;
}

/*! Pick a simple convergent of a floating-point candidate. A candidate is
   used only if check_certificate proves it exactly; otherwise the exact
   solver reconstructs the basis. The input LP is never rounded.

  @satisfies PPL-SPEC-001705
*/
static void
reconstruct(mpq_t q, double value) {
  mpz_t a, numerator, denominator, p, previous_p, d, previous_d, t;
  double tolerance = 1e-9 * (1 + fabs(value));
  mpq_set_d(q, value);
  mpz_inits(a, numerator, denominator, p, previous_p, d, previous_d, t, NULL);
  mpz_abs(numerator, mpq_numref(q));
  mpz_set(denominator, mpq_denref(q));
  mpz_set_ui(p, 1);
  mpz_set_ui(previous_d, 1);
  while (mpz_sgn(denominator) != 0) {
    mpz_fdiv_qr(a, t, numerator, denominator);
    mpz_swap(numerator, denominator);
    mpz_swap(denominator, t);
    mpz_addmul(previous_p, a, p);
    mpz_swap(p, previous_p);
    mpz_addmul(previous_d, a, d);
    mpz_swap(d, previous_d);
    mpz_set(mpq_numref(q), p);
    if (value < 0) mpz_neg(mpq_numref(q), mpq_numref(q));
    mpz_set(mpq_denref(q), d);
    if (fabs(mpq_get_d(q) - value) <= tolerance) break;
  }
  mpz_clears(a, numerator, denominator, p, previous_p, d, previous_d, t, NULL);
}

/*! @satisfies PPL-SPEC-001705 */
static int
try_certificate(glp_prob* lp, mpq_t optimum) {
  int m = glp_get_num_rows(lp), n = glp_get_num_cols(lp);
  mpq_t* x = rationals((size_t) n + 1);
  mpq_t* pi = rationals((size_t) m + 1);
  int i, j, ok = 0;
  for (j = 1; j <= n; ++j) {
    if (glp_get_col_stat(lp, j) == GLP_BS) {
      double value = glp_get_col_prim(lp, j);
      if (!isfinite(value)) goto done;
      reconstruct(x[j], value);
    }
    else if (!nonbasic_value(glp_get_col_stat(lp, j), glp_get_col_lb(lp, j),
                             glp_get_col_ub(lp, j), x[j])) goto done;
  }
  for (i = 1; i <= m; ++i)
    if (glp_get_row_stat(lp, i) != GLP_BS) {
      double value = glp_get_row_dual(lp, i);
      if (!isfinite(value)) goto done;
      reconstruct(pi[i], value);
    }
  ok = check_certificate(lp, x, pi, optimum);
 done:
  clear_rationals(x, (size_t) n + 1);
  clear_rationals(pi, (size_t) m + 1);
  return ok;
}

/*! @satisfies PPL-SPEC-001705 */
static int
certify(glp_prob* lp, mpq_t optimum) {
  int m = glp_get_num_rows(lp), n = glp_get_num_cols(lp);
  int* rows = allocate((size_t) m + 1, sizeof(int));
  int* cols = allocate((size_t) n + 1, sizeof(int));
  int* indices = allocate((size_t) n + 1, sizeof(int));
  double* values = allocate((size_t) n + 1, sizeof(double));
  mpq_t* x = rationals((size_t) n + 1);
  mpq_t* pi = rationals((size_t) m + 1);
  mpq_t* rhs = NULL;
  mpq_t* solution = NULL;
  mpz_t* basis = NULL;
  mpq_t q;
  basis_factor factor;
  int factor_initialized = 0;
  size_t size, entry;
  int i, j, k, len, nr = 0, nc = 0, ok = 0;
  mpq_init(q);
  for (j = 1; j <= n; ++j) {
    int status = glp_get_col_stat(lp, j);
    if (status == GLP_BS) cols[j] = ++nc;
    else if (!nonbasic_value(status, glp_get_col_lb(lp, j),
                             glp_get_col_ub(lp, j), x[j])) goto done;
  }
  for (i = 1; i <= m; ++i)
    if (glp_get_row_stat(lp, i) != GLP_BS) rows[i] = ++nr;
  if (nr != nc) goto done;
  size = (size_t) nr;
  if (size != 0 && size > SIZE_MAX / size)
    fatal("exact LP check: basis size overflow");
  basis = allocate(size*size, sizeof(mpz_t));
  for (entry = 0; entry < size*size; ++entry) mpz_init(basis[entry]);
  rhs = rationals(size);
  solution = rationals(size);
  /* Eliminate basic row variables (unit columns). The remaining square
     system uses nonbasic rows and basic structural columns only. */
  for (i = 1; i <= m; ++i) {
    int r = rows[i] - 1;
    if (r < 0) continue;
    if (!nonbasic_value(glp_get_row_stat(lp, i), glp_get_row_lb(lp, i),
                        glp_get_row_ub(lp, i), rhs[r])) goto done;
    len = glp_get_mat_row(lp, i, indices, values);
    for (k = 1; k <= len; ++k) {
      j = indices[k];
      if (cols[j] != 0)
        mpz_set_d(basis[(size_t) r*size+(size_t) cols[j]-1], values[k]);
      else {
        mpq_set_d(q, values[k]);
        mpq_mul(q, q, x[j]);
        mpq_sub(rhs[r], rhs[r], q);
      }
    }
  }
  factor_initialized = 1;
  if (!factorize(&factor, size, basis)) goto done;
  solve(&factor, rhs, solution, 0);
  for (j = 1; j <= n; ++j)
    if (cols[j] != 0) mpq_set(x[j], solution[cols[j]-1]);
  for (j = 1; j <= n; ++j) {
    if (!primal_feasible(glp_get_col_type(lp, j), glp_get_col_lb(lp, j),
                          glp_get_col_ub(lp, j), x[j], q)) goto done;
    if (cols[j] != 0) mpq_set_d(rhs[cols[j]-1], glp_get_obj_coef(lp, j));
  }
  solve(&factor, rhs, solution, 1);
  for (i = 1; i <= m; ++i)
    if (rows[i] != 0) mpq_set(pi[i], solution[rows[i]-1]);
  ok = check_certificate(lp, x, pi, optimum);
 done:
  if (factor_initialized) clear_factor(&factor);
  if (basis != NULL) {
    for (entry = 0; entry < (size_t) nr*(size_t) nr; ++entry) mpz_clear(basis[entry]);
    free(basis);
    clear_rationals(rhs, (size_t) nr);
    clear_rationals(solution, (size_t) nr);
  }
  mpq_clear(q);
  clear_rationals(x, (size_t) n + 1);
  clear_rationals(pi, (size_t) m + 1);
  free(values);
  free(indices);
  free(rows);
  free(cols);
  return ok;
}

/*! @satisfies PPL-SPEC-001705 */
int
ppl_lpsol_exact_lp(glp_prob* input, int* status, mpq_t optimum,
                   const char** diagnostic) {
  glp_prob* lp = NULL;
  glp_smcp options;
  int power, code, warm = 0, ok = 0;
  glp_init_smcp(&options);
  options.msg_lev = GLP_MSG_OFF;
  if (glp_get_num_rows(input) > 0 && glp_get_num_cols(input) > 0) {
    glp_std_basis(input);
    warm = glp_simplex(input, &options) == 0;
    if (warm && glp_get_status(input) == GLP_OPT
        && try_certificate(input, optimum)) {
      *status = GLP_OPT;
      ok = 1;
      goto done;
    }
  }
  lp = glp_create_prob();
  glp_copy_prob(lp, input, GLP_OFF);
  *diagnostic = "cannot represent the scaled reference LP exactly in GLPK";
  if (!normalize(lp, &power)) goto done;
  /* glp_exact requires at least one row and column, even for a constant
     objective or independent bounded variables. These add no restriction. */
  if (glp_get_num_rows(lp) == 0) {
    glp_add_rows(lp, 1);
    glp_set_row_bnds(lp, 1, GLP_FR, 0, 0);
  }
  if (glp_get_num_cols(lp) == 0) {
    glp_add_cols(lp, 1);
    glp_set_col_bnds(lp, 1, GLP_FX, 0, 0);
  }
  if (!warm)
    glp_std_basis(lp);
  code = glp_exact(lp, &options);
  if (code != 0 && warm) {
    /* A numerically acceptable basis may be singular in exact arithmetic. */
    glp_std_basis(lp);
    code = glp_exact(lp, &options);
  }
  *diagnostic = "GLPK exact reference solve failed";
  if (code != 0) goto done;
  *status = glp_get_status(lp);
  if (*status == GLP_OPT) {
    *diagnostic = "GLPK basis failed exact primal/dual certification";
    if (!certify(lp, optimum)) goto done;
    mpq_div_2exp(optimum, optimum, (mp_bitcnt_t) power);
  }
  ok = 1;
 done:
  if (lp != NULL) glp_delete_prob(lp);
  return ok;
}

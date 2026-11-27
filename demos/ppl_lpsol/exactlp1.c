/* Tests for the independent GLPK basis certificate and exact objective.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   This file is part of the Parma Polyhedra Library (PPL), distributed under
   the GNU Affero General Public License, version 3 only. There is NO WARRANTY.
   See COPYING for the license terms. */
#include <stdio.h>
#include <stdarg.h>
/* Include the checker to exercise rejection of invalid certificates too. */
#include "exact_lp.c"

void
fatal(const char* format, ...) {
  va_list ap;
  va_start(ap, format);
  vfprintf(stderr, format, ap);
  va_end(ap);
  fputc('\n', stderr);
  exit(1);
}

/*! @verifies PPL-SPEC-001705 */
static int
check(glp_prob* lp, int expected_status, mpq_srcptr expected) {
  int status = GLP_UNDEF;
  const char* diagnostic;
  mpq_t value;
  int ok;
  mpq_init(value);
  ok = ppl_lpsol_exact_lp(lp, &status, value, &diagnostic);
  if (!ok) fprintf(stderr, "%s\n", diagnostic);
  else if (status != expected_status) ok = 0;
  else if (status == GLP_OPT && !mpq_equal(value, expected)) {
    gmp_fprintf(stderr, "expected %Qd, got %Qd\n", expected, value);
    ok = 0;
  }
  mpq_clear(value);
  return ok;
}

int
main(void) {
  glp_prob* lp = glp_create_prob();
  mpq_t expected, scratch;
  int ok = 1;
  int ind[] = {0, 1};
  double val[] = {0, 1};
  glp_term_out(GLP_OFF);
  mpq_inits(expected, scratch, NULL);
  /* Constant objectives and no rows/columns exercise the neutral padding. */
  glp_set_obj_coef(lp, 0, .125);
  mpq_set_ui(expected, 1, 8);
  ok &= check(lp, GLP_OPT, expected);
  glp_add_cols(lp, 3);
  glp_set_obj_coef(lp, 0, 0);
  glp_set_col_bnds(lp, 1, GLP_FX, 1e20, 1e20);
  glp_set_col_bnds(lp, 2, GLP_FX, 1, 1);
  glp_set_col_bnds(lp, 3, GLP_FX, -1e20, -1e20);
  glp_set_obj_coef(lp, 1, 1);
  glp_set_obj_coef(lp, 2, 1);
  glp_set_obj_coef(lp, 3, 1);
  mpq_set_ui(expected, 1, 1);
  ok &= check(lp, GLP_OPT, expected);
  /* Imported binary coefficients must survive: GLPK's approximation of
     .3333333333 as 1/3 would give a different result at zero tolerance. */
  glp_set_col_bnds(lp, 1, GLP_FX, 1e6, 1e6);
  glp_set_col_bnds(lp, 2, GLP_FX, 0, 0);
  glp_set_col_bnds(lp, 3, GLP_FX, 0, 0);
  glp_set_obj_coef(lp, 1, .3333333333);
  mpq_set_d(expected, .3333333333);
  mpq_set_ui(scratch, 1000000, 1);
  mpq_mul(expected, expected, scratch);
  ok &= check(lp, GLP_OPT, expected);
  glp_erase_prob(lp);
  glp_add_rows(lp, 1);
  glp_add_cols(lp, 1);
  glp_set_mat_row(lp, 1, 1, ind, val);
  glp_set_row_bnds(lp, 1, GLP_UP, 0, .75);
  glp_set_col_bnds(lp, 1, GLP_LO, .125, 0);
  glp_set_obj_coef(lp, 1, .5);
  glp_set_obj_dir(lp, GLP_MAX);
  mpq_set_ui(expected, 3, 8);
  ok &= check(lp, GLP_OPT, expected);
  /* Exact complementary slackness rejects nearby, uncertified values. */
  {
    mpq_t* x = rationals(2);
    mpq_t* pi = rationals(2);
    mpq_t epsilon;
    mpq_init(epsilon);
    mpq_set_ui(x[1], 3, 4);
    mpq_set_ui(pi[1], 1, 2);
    ok &= check_certificate(lp, x, pi, scratch);
    mpq_set_ui(epsilon, 1, 1);
    mpq_div_2exp(epsilon, epsilon, 200);
    mpq_add(x[1], x[1], epsilon);
    ok &= !check_certificate(lp, x, pi, scratch);
    mpq_set_ui(x[1], 3, 4);
    mpq_add(pi[1], pi[1], epsilon);
    ok &= !check_certificate(lp, x, pi, scratch);
    mpq_clear(epsilon);
    clear_rationals(x, 2);
    clear_rationals(pi, 2);
  }
  /* A feasible but nonoptimal basis must fail the dual certificate. */
  glp_std_basis(lp);
  if (certify(lp, scratch)) ok = 0;
  glp_set_obj_dir(lp, GLP_MIN);
  mpq_set_ui(expected, 1, 16);
  ok &= check(lp, GLP_OPT, expected);
  /* A primal-infeasible basis must also be rejected. */
  glp_set_col_bnds(lp, 1, GLP_LO, 1, 0);
  glp_std_basis(lp);
  if (certify(lp, scratch)) ok = 0;
  ok &= check(lp, GLP_NOFEAS, expected);
  glp_set_row_bnds(lp, 1, GLP_FR, 0, 0);
  glp_set_obj_dir(lp, GLP_MAX);
  ok &= check(lp, GLP_UNBND, expected);
  /* A pivot exchange and a transposed solve with literal rational answers. */
  {
    mpz_t basis[4];
    mpq_t rhs[2], answer[2];
    int i;
    basis_factor factor;
    for (i = 0; i < 4; ++i) mpz_init_set_ui(basis[i], (unsigned) (i == 0 ? 0 : i+1));
    for (i = 0; i < 2; ++i) {
      mpq_init(rhs[i]); mpq_init(answer[i]);
      mpq_set_ui(rhs[i], (unsigned) i+1, 1);
    }
    ok &= factorize(&factor, 2, basis);
    solve(&factor, rhs, answer, 0);
    ok &= mpq_cmp_ui(answer[0], 0, 1) == 0 && mpq_cmp_ui(answer[1], 1, 2) == 0;
    solve(&factor, rhs, answer, 1);
    ok &= mpq_cmp_ui(answer[0], 1, 3) == 0 && mpq_cmp_ui(answer[1], 1, 3) == 0;
    /* A singular basis is not a certificate. */
    clear_factor(&factor);
    mpz_set_ui(basis[0], 0);
    mpz_set_ui(basis[1], 2);
    mpz_set_ui(basis[2], 0);
    mpz_set_ui(basis[3], 4);
    ok &= !factorize(&factor, 2, basis);
    clear_factor(&factor);
    for (i = 0; i < 4; ++i) mpz_clear(basis[i]);
    for (i = 0; i < 2; ++i) { mpq_clear(rhs[i]); mpq_clear(answer[i]); }
  }
  /* Primitive row scaling, multiple permutations and shared transposed
     factors are checked against independently multiplied literal vectors. */
  {
    size_t n, trial;
    for (n = 0; n <= 8; ++n) {
      for (trial = 0; trial < 5; ++trial) {
        mpz_t* a = allocate(n*n, sizeof(mpz_t));
        mpq_t* x = rationals(n);
        mpq_t* y = rationals(n);
        mpq_t* b = rationals(n);
        mpq_t* c = rationals(n);
        mpq_t* result = rationals(n);
        mpq_t q;
        basis_factor factor;
        size_t i, j;
        mpq_init(q);
        for (i = 0; i < n; ++i) {
          mpq_set_ui(x[i], (unsigned long) i+1, (unsigned long) i+2);
          mpq_set_si(y[i], i % 2 ? -1 : 1, (unsigned long) i+1);
        }
        for (i = 0; i < n; ++i) {
          size_t row = (i+trial) % n;
          for (j = 0; j < n; ++j) {
            long value = j == row ? (long) (4*n)
              : (long) ((3*i+j+trial) % 5) - 2;
            mpz_init_set_si(a[i*n+j], value);
            mpz_mul_2exp(a[i*n+j], a[i*n+j], (mp_bitcnt_t) i+trial);
            mpq_set_z(q, a[i*n+j]);
            mpq_mul(q, q, x[j]);
            mpq_add(b[i], b[i], q);
            mpq_set_z(q, a[i*n+j]);
            mpq_mul(q, q, y[i]);
            mpq_add(c[j], c[j], q);
          }
        }
        if (!factorize(&factor, n, a)) ok = 0;
        else {
          solve(&factor, b, result, 0);
          for (i = 0; i < n; ++i) ok &= mpq_equal(result[i], x[i]);
          solve(&factor, c, result, 1);
          for (i = 0; i < n; ++i) ok &= mpq_equal(result[i], y[i]);
        }
        clear_factor(&factor);
        for (i = 0; i < n*n; ++i) mpz_clear(a[i]);
        free(a);
        mpq_clear(q);
        clear_rationals(x, n); clear_rationals(y, n);
        clear_rationals(b, n); clear_rationals(c, n);
        clear_rationals(result, n);
      }
    }
  }
  /* A floating solution approximates this equality as x=3. The exact
     certificate must reject that candidate and use the exact fallback. */
  glp_erase_prob(lp);
  glp_add_rows(lp, 1);
  glp_add_cols(lp, 1);
  val[1] = .3333333333;
  glp_set_mat_row(lp, 1, 1, ind, val);
  glp_set_row_bnds(lp, 1, GLP_FX, 1, 1);
  glp_set_col_bnds(lp, 1, GLP_LO, 0, 0);
  glp_set_obj_coef(lp, 1, 1);
  {
    glp_smcp options;
    glp_init_smcp(&options);
    options.msg_lev = GLP_MSG_OFF;
    if (glp_simplex(lp, &options) != 0 || try_certificate(lp, scratch)) ok = 0;
  }
  mpq_set_d(expected, .3333333333);
  mpq_inv(expected, expected);
  ok &= check(lp, GLP_OPT, expected);
  /* A direct certificate can avoid unrepresentable lossless scaling.
     If no certificate exists, the scaling failure remains explicit. */
  glp_erase_prob(lp);
  glp_add_rows(lp, 1);
  glp_add_cols(lp, 2);
  {
    int indices[] = {0, 1, 2};
    double values[] = {0, ldexp(1, 1000), ldexp(1, -1000)};
    int status, power;
    const char* diagnostic;
    glp_prob* copy = glp_create_prob();
    glp_set_row_bnds(lp, 1, GLP_UP, 0, 1);
    glp_set_mat_row(lp, 1, 2, indices, values);
    glp_copy_prob(copy, lp, GLP_OFF);
    if (normalize(copy, &power)) ok = 0;
    glp_delete_prob(copy);
    mpq_set_ui(expected, 0, 1);
    ok &= check(lp, GLP_OPT, expected);
    glp_set_col_bnds(lp, 1, GLP_LO, 1, 0);
    if (ppl_lpsol_exact_lp(lp, &status, scratch, &diagnostic)) ok = 0;
  }
  glp_delete_prob(lp);
  mpq_clears(expected, scratch, NULL);
  return ok ? 0 : 1;
}

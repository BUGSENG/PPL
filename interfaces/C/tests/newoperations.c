/* Literal semantic tests for newly exposed C operations.
   Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
   Distributed under the GNU Affero General Public License, version 3 only. */
#include "ppl_c_test.h"
#include <stdio.h>
#include <stdlib.h>
#define CHECK(c) do { if (!(c)) { \
  fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #c); exit(1); \
} } while (0)
#define OK(c) CHECK((c) == 0)

/* @verifies PPL-SPEC-001524 */
static ppl_Linear_Expression_t
expression(unsigned dimension, const long coefficients[], long constant) {
  ppl_Linear_Expression_t e;
  ppl_Coefficient_t c;
  mpz_t z;
  unsigned i;
  OK(ppl_new_Linear_Expression_with_dimension(&e, dimension));
  mpz_init(z);
  OK(ppl_new_Coefficient(&c));
  for (i = 0; i < dimension; ++i) {
    mpz_set_si(z, coefficients[i]);
    OK(ppl_assign_Coefficient_from_mpz_t(c, z));
    OK(ppl_Linear_Expression_add_to_coefficient(e, i, c));
  }
  mpz_set_si(z, constant);
  OK(ppl_assign_Coefficient_from_mpz_t(c, z));
  OK(ppl_Linear_Expression_add_to_inhomogeneous(e, c));
  OK(ppl_delete_Coefficient(c));
  mpz_clear(z);
  return e;
}

/* @verifies PPL-SPEC-001526 */
static void
row(ppl_Constraint_System_t cs, unsigned dimension, const long coefficients[],
    long constant, int relation) {
  ppl_Linear_Expression_t e = expression(dimension, coefficients, constant);
  ppl_Constraint_t c;
  OK(ppl_new_Constraint(&c, e, relation));
  OK(ppl_Constraint_System_insert_Constraint(cs, c));
  OK(ppl_delete_Constraint(c));
  OK(ppl_delete_Linear_Expression(e));
}

/*! @verifies PPL-SPEC-001542 Checks strict mixed-integer outcomes and invalid dimensions. */
static void
strict_feasibility(void) {
  const long x[] = {1}, minus_x[] = {-1};
  const ppl_dimension_type y[] = {1}, xy[] = {0,1}, bad[] = {2};
  ppl_Constraint_System_t cs, empty;
  ppl_dimension_type dimension;
  OK(ppl_new_Constraint_System(&cs));
  row(cs, 1, x, 0, PPL_CONSTRAINT_TYPE_GREATER_THAN);
  row(cs, 1, minus_x, 1, PPL_CONSTRAINT_TYPE_GREATER_THAN);
  CHECK(ppl_is_mixed_integer_satisfiable(2, cs, y, 1) == 1);
  CHECK(ppl_is_mixed_integer_satisfiable(2, cs, xy, 2) == 0);
  CHECK(ppl_is_mixed_integer_satisfiable(2, cs, NULL, 0) == 1);
  CHECK(ppl_is_mixed_integer_satisfiable(2, cs, bad, 1) < 0);
  CHECK(ppl_is_mixed_integer_satisfiable(0, cs, NULL, 0) < 0);
  OK(ppl_Constraint_System_space_dimension(cs, &dimension));
  CHECK(dimension == 1);
  OK(ppl_new_Constraint_System(&empty));
  CHECK(ppl_is_mixed_integer_satisfiable(2, empty, xy, 2) == 1);
  CHECK(ppl_is_mixed_integer_satisfiable(0, empty, NULL, 0) == 1);
  OK(ppl_Constraint_System_space_dimension(empty, &dimension));
  CHECK(dimension == 0);
  OK(ppl_delete_Constraint_System(empty));
  OK(ppl_delete_Constraint_System(cs));
}

#ifdef PPL_TEST_Polyhedron
/* @verifies PPL-SPEC-001554 */
static ppl_Polyhedron_t
polyhedron(ppl_Constraint_System_t cs, int nnc) {
  ppl_Polyhedron_t p;
  if (nnc) OK(ppl_new_NNC_Polyhedron_from_Constraint_System(&p, cs));
  else OK(ppl_new_C_Polyhedron_from_Constraint_System(&p, cs));
  return p;
}
/* @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001557 */
static void
same(ppl_const_Polyhedron_t p, ppl_const_Polyhedron_t q) {
  CHECK(ppl_Polyhedron_equals_Polyhedron(p,q) == 1);
  CHECK(ppl_Polyhedron_OK(p) == 1);
}
/* @verifies PPL-SPEC-001554 */
static ppl_Constraint_System_t
interval(long lower, long upper, int open) {
  const long x[] = {1}, minus_x[] = {-1};
  ppl_Constraint_System_t cs;
  OK(ppl_new_Constraint_System(&cs));
  row(cs,1,x,-lower,open ? PPL_CONSTRAINT_TYPE_GREATER_THAN : PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  row(cs,1,minus_x,upper,PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
  return cs;
}
/*! @verifies PPL-SPEC-001557 Checks literal sums, aliasing and operand preservation. */
static void
minkowski_sums(void) {
  int nnc;
  for (nnc=0;nnc<2;++nnc) {
    ppl_Constraint_System_t a=interval(0,1,nnc), b=interval(2,4,0), expected=interval(2,5,nnc);
    ppl_Polyhedron_t left=polyhedron(a,nnc), right=polyhedron(b,nnc), known=polyhedron(expected,nnc), saved=polyhedron(b,nnc);
    OK(ppl_Polyhedron_minkowski_sum_assign(left,right));
    same(left,known); same(right,saved);
    OK(ppl_Polyhedron_minkowski_sum_assign(left,left));
    OK(ppl_delete_Polyhedron(known)); OK(ppl_delete_Constraint_System(expected));
    expected=interval(4,10,nnc); known=polyhedron(expected,nnc); same(left,known);
    OK(ppl_delete_Polyhedron(known)); OK(ppl_delete_Polyhedron(left));
    OK(ppl_delete_Polyhedron(right)); OK(ppl_delete_Polyhedron(saved));
    OK(ppl_delete_Constraint_System(a)); OK(ppl_delete_Constraint_System(b)); OK(ppl_delete_Constraint_System(expected));
  }
}
/*! @verifies PPL-SPEC-001557 Checks closed extrapolations and Chvatal cuts. */
static void
closed_extrapolations_and_cuts(void) {
  typedef int (*operation)(ppl_Polyhedron_t,ppl_const_Polyhedron_t);
  operation operations[] = {ppl_C_Polyhedron_HH95_extrapolation_assign, ppl_C_Polyhedron_HPW01_extrapolation_assign};
  const long x[] = {1}, sum[] = {1,1}, difference[] = {1,-1};
  unsigned i;
  for (i=0;i<2;++i) {
    ppl_Constraint_System_t a=interval(0,1,0), b=interval(2,2,0), expected;
    ppl_Polyhedron_t left=polyhedron(a,0), right=polyhedron(b,0), nnc=polyhedron(a,1), saved=polyhedron(a,1), known;
    OK(ppl_new_Constraint_System(&expected)); row(expected,1,x,0,PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
    known=polyhedron(expected,0); OK(operations[i](left,right)); same(left,known);
    CHECK(operations[i](nnc,right)<0); same(nnc,saved);
    CHECK(operations[i](left,nnc)<0); same(left,known);
    OK(operations[i](right,right));
    OK(ppl_delete_Polyhedron(known)); known=polyhedron(b,0); same(right,known);
    OK(ppl_delete_Polyhedron(known)); OK(ppl_delete_Polyhedron(left)); OK(ppl_delete_Polyhedron(right));
    OK(ppl_delete_Polyhedron(nnc)); OK(ppl_delete_Polyhedron(saved));
    OK(ppl_delete_Constraint_System(a)); OK(ppl_delete_Constraint_System(b)); OK(ppl_delete_Constraint_System(expected));
  }
  {
    ppl_Constraint_System_t cs;
    ppl_Polyhedron_t p,saved,expected;
    OK(ppl_new_Constraint_System(&cs));
    row(cs,2,sum,0,PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
    row(cs,2,difference,-1,PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
    p=polyhedron(cs,0); saved=polyhedron(cs,0);
    OK(ppl_C_Polyhedron_refine_with_chvatal_cuts(p,0)); same(p,saved);
    OK(ppl_C_Polyhedron_refine_with_chvatal_cuts(p,1));
    { const long x2[] = {1,0}; row(cs,2,x2,-1,PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL); }
    expected=polyhedron(cs,0); same(p,expected);
    OK(ppl_delete_Polyhedron(p)); OK(ppl_delete_Polyhedron(saved)); OK(ppl_delete_Polyhedron(expected)); OK(ppl_delete_Constraint_System(cs));
  }
}
/*! @verifies PPL-SPEC-001555 Checks selected-coordinate integer predicates. */
static void
selected_integer_points(void) {
  const long x[] = {2,0}, y[] = {0,1};
  const ppl_dimension_type selected[] = {1}, all[] = {0,1}, bad[] = {2};
  ppl_Constraint_System_t cs;
  ppl_Polyhedron_t p,saved;
  OK(ppl_new_Constraint_System(&cs));
  row(cs,2,x,-1,PPL_CONSTRAINT_TYPE_EQUAL); row(cs,2,y,-1,PPL_CONSTRAINT_TYPE_EQUAL);
  p=polyhedron(cs,0); saved=polyhedron(cs,0);
  CHECK(ppl_Polyhedron_contains_integer_point_in_dimensions(p,selected,1)==1);
  CHECK(ppl_Polyhedron_contains_integer_point_in_dimensions(p,all,2)==0);
  CHECK(ppl_Polyhedron_contains_integer_point_in_dimensions(p,NULL,0)==1);
  CHECK(ppl_Polyhedron_contains_integer_point_in_dimensions(p,bad,1)<0); same(p,saved);
  OK(ppl_delete_Polyhedron(p)); OK(ppl_delete_Polyhedron(saved)); OK(ppl_delete_Constraint_System(cs));
}
/* @verifies PPL-SPEC-001528
   @verifies PPL-SPEC-001557 */
static void
generator_rates(void) {
  const long x[] = {1,0}, y[] = {0,1}, rate[] = {1,0};
  ppl_Constraint_System_t cs;
  ppl_Polyhedron_t p,known;
  ppl_Generator_System_t rates;
  ppl_Generator_t g;
  ppl_Coefficient_t one;
  ppl_Linear_Expression_t e;
  mpz_t z;
  OK(ppl_new_Constraint_System(&cs)); row(cs,2,x,-2,PPL_CONSTRAINT_TYPE_EQUAL); row(cs,2,y,-4,PPL_CONSTRAINT_TYPE_EQUAL);
  p=polyhedron(cs,0); OK(ppl_delete_Constraint_System(cs));
  OK(ppl_new_Generator_System(&rates)); e=expression(2,rate,0);
  mpz_init_set_ui(z,1); OK(ppl_new_Coefficient_from_mpz_t(&one,z));
  OK(ppl_new_Generator(&g,e,PPL_GENERATOR_TYPE_POINT,one)); OK(ppl_Generator_System_insert_Generator(rates,g));
  OK(ppl_Polyhedron_time_elapse_assign_with_generators(p,rates));
  OK(ppl_new_Constraint_System(&cs)); row(cs,2,x,-2,PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL); row(cs,2,y,-4,PPL_CONSTRAINT_TYPE_EQUAL);
  known=polyhedron(cs,0); same(p,known);
  OK(ppl_delete_Generator(g)); OK(ppl_delete_Linear_Expression(e)); OK(ppl_delete_Coefficient(one)); mpz_clear(z);
  OK(ppl_delete_Generator_System(rates)); OK(ppl_delete_Polyhedron(known)); OK(ppl_delete_Polyhedron(p)); OK(ppl_delete_Constraint_System(cs));
  /* The native overload also accepts a borrowed receiver generator view. */
  {
    ppl_const_Generator_System_t borrowed;
    const long coordinate[] = {1};
    cs=interval(2,2,0); p=polyhedron(cs,0); OK(ppl_delete_Constraint_System(cs));
    OK(ppl_Polyhedron_get_generators(p,&borrowed));
    OK(ppl_Polyhedron_time_elapse_assign_with_generators(p,borrowed));
    OK(ppl_new_Constraint_System(&cs)); row(cs,1,coordinate,-2,PPL_CONSTRAINT_TYPE_GREATER_OR_EQUAL);
    known=polyhedron(cs,0); same(p,known);
    OK(ppl_delete_Polyhedron(p)); OK(ppl_delete_Polyhedron(known)); OK(ppl_delete_Constraint_System(cs));
  }
}
#endif
/* @verifies PPL-SPEC-001524
   @verifies PPL-SPEC-001526
   @verifies PPL-SPEC-001528
   @verifies PPL-SPEC-001542
   @verifies PPL-SPEC-001554
   @verifies PPL-SPEC-001555
   @verifies PPL-SPEC-001557 */
int main(void) {
  OK(ppl_initialize());
  strict_feasibility();
#ifdef PPL_TEST_Polyhedron
  minkowski_sums(); closed_extrapolations_and_cuts(); selected_integer_points(); generator_rates();
#endif
  OK(ppl_finalize());
  return 0;
}

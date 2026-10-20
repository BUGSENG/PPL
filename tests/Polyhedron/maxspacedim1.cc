/* Test the *::max_space_dimension() methods.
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

#include "ppl_test.hh"

#define supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(T)                                      \
  do {                                                          \
    nout << #T "::max_space_dimension() = "                     \
      << T::max_space_dimension() << endl;                      \
    if (T::max_space_dimension() < max_space_dimension()) {     \
      return false;                                             \
    }                                                           \
  } while (false)

#if PPL_SUPPORTED_FLOAT
#define supported_domains_advertise_constructible_maximum_dimensions_DO_WRD_FLOAT(WRD) supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(WRD<float>)
#else
#define supported_domains_advertise_constructible_maximum_dimensions_DO_WRD_FLOAT(WRD) do { } while (false)
#endif
#if PPL_SUPPORTED_DOUBLE
#define supported_domains_advertise_constructible_maximum_dimensions_DO_WRD_DOUBLE(WRD) supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(WRD<double>)
#else
#define supported_domains_advertise_constructible_maximum_dimensions_DO_WRD_DOUBLE(WRD) do { } while (false)
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
#define supported_domains_advertise_constructible_maximum_dimensions_DO_WRD_LONG_DOUBLE(WRD) supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(WRD<long double>)
#else
#define supported_domains_advertise_constructible_maximum_dimensions_DO_WRD_LONG_DOUBLE(WRD) do { } while (false)
#endif

#define supported_domains_advertise_constructible_maximum_dimensions_DO_WRD(WRD)                      \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(WRD<int8_t>);                 \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(WRD<int16_t>);                \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(WRD<int32_t>);                \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(WRD<int64_t>);                \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(WRD<mpz_class>);              \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(WRD<mpq_class>);              \
  supported_domains_advertise_constructible_maximum_dimensions_DO_WRD_FLOAT(WRD);                     \
  supported_domains_advertise_constructible_maximum_dimensions_DO_WRD_DOUBLE(WRD);                    \
  supported_domains_advertise_constructible_maximum_dimensions_DO_WRD_LONG_DOUBLE(WRD)

#define supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(CONSTR, T)                               \
  do {                                                                  \
    nout << #CONSTR "<" #T ">::max_space_dimension() = "                \
         << CONSTR<T>::max_space_dimension() << endl;                   \
    if (CONSTR<T>::max_space_dimension() < max_space_dimension()) {     \
      return false;                                                     \
    }                                                                   \
  } while (false)

#if PPL_SUPPORTED_FLOAT
#define supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD_FLOAT(CONSTR, WRD) \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(CONSTR, WRD<float>)
#else
#define supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD_FLOAT(CONSTR, WRD) \
  do { } while (false)
#endif
#if PPL_SUPPORTED_DOUBLE
#define supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD_DOUBLE(CONSTR, WRD)        \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(CONSTR, WRD<double>)
#else
#define supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD_DOUBLE(CONSTR, WRD)        \
  do { } while (false)
#endif
#if PPL_SUPPORTED_LONG_DOUBLE
#define supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD_LONG_DOUBLE(CONSTR, WRD)   \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(CONSTR, WRD<long double>)
#else
#define supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD_LONG_DOUBLE(CONSTR, WRD)   \
  do { } while (false)
#endif

#define supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD(CONSTR, WRD)                       \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(CONSTR, WRD<int8_t>);                  \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(CONSTR, WRD<int16_t>);                 \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(CONSTR, WRD<int32_t>);                 \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(CONSTR, WRD<int64_t>);                 \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(CONSTR, WRD<mpz_class>);               \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(CONSTR, WRD<mpq_class>);               \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD_FLOAT(CONSTR, WRD);                      \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD_DOUBLE(CONSTR, WRD);                     \
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD_LONG_DOUBLE(CONSTR, WRD)

static bool
supported_domains_advertise_constructible_maximum_dimensions() {
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Variable);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Variables_Set);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Linear_Expression);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Constraint);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Congruence);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Generator);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Grid_Generator);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Constraint_System);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Congruence_System);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Generator_System);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Grid_Generator_System);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(C_Polyhedron);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(NNC_Polyhedron);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Grid);
  // Box/maxspacedim1 checks the other built-in interval specializations.
  // User-defined interval types must consult their own Box storage limit.
  supported_domains_advertise_constructible_maximum_dimensions_DO_CLASS(Rational_Box);
  supported_domains_advertise_constructible_maximum_dimensions_DO_WRD(BD_Shape);
  supported_domains_advertise_constructible_maximum_dimensions_DO_WRD(Octagonal_Shape);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(Pointset_Powerset, C_Polyhedron);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(Pointset_Powerset, NNC_Polyhedron);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(Pointset_Powerset, Grid);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD(Pointset_Powerset, BD_Shape);
  supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD(Pointset_Powerset, Octagonal_Shape);
  //supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(Pointset_Ask_Tell, C_Polyhedron);
  //supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(Pointset_Ask_Tell, NNC_Polyhedron);
  //supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_CLASS(Pointset_Ask_Tell, Grid);
  //supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD(Pointset_Ask_Tell, BD_Shape);
  //supported_domains_advertise_constructible_maximum_dimensions_DO_CONSTR_WRD(Pointset_Ask_Tell, Octagonal_Shape);

  nout << "Parma_Polyhedra_Library::max_space_dimension() = "
       << max_space_dimension() << endl;

  // 9458 is the value of max_space_dimension()
  // computed on a 32bit architecture.
  return max_space_dimension() >= 9458;
}

BEGIN_MAIN
  DO_TEST(supported_domains_advertise_constructible_maximum_dimensions);
END_MAIN

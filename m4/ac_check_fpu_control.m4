dnl A function to check for the possibility to control the FPU.
dnl Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
dnl Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
dnl
dnl This file is part of the Parma Polyhedra Library (PPL).
dnl
dnl The PPL is free software; you can redistribute it and/or modify it
dnl under the terms of the GNU Affero General Public License as published by
dnl the Free Software Foundation; version 3 of the License only.
dnl
dnl The PPL is distributed in the hope that it will be useful, but WITHOUT
dnl ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
dnl FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
dnl License for more details.
dnl
dnl You should have received a copy of the GNU Affero General Public License
dnl along with this program; if not, see <https://www.gnu.org/licenses/>.
dnl
dnl For the most up-to-date information see the Parma Polyhedra Library
dnl site: http://bugseng.com/products/ppl/ .

dnl Test one native type without making other types depend on its result.
AC_DEFUN([_PPL_CHECK_FP_ROUNDING_CONTROL],
[
AC_MSG_CHECKING([whether $1 arithmetic supports directed rounding])
AC_RUN_IFELSE([AC_LANG_SOURCE([[
#if i386

int
main() {
  return 0;
}

#elif defined(HAVE_FENV_H)

# include <fenv.h>
# include <limits>

# if !defined(FE_UPWARD) || !defined(FE_DOWNWARD)

  choke me

# elif defined(__arm__) \
  && (!defined(PPL_ARM_CAN_CONTROL_FPU) || !PPL_ARM_CAN_CONTROL_FPU)

  choke me

# else

typedef ]]$1[[ Type;
volatile Type negative = -13, positive = 13, denominator = 17;
Type lower[2], upper[2];

bool
ppl_check_function() {
  if (lower[0] == lower[1] || upper[0] == upper[1]
      || -lower[0] != upper[1] || -lower[1] != upper[0])
    return false;
  if (std::numeric_limits<Type>::has_denorm == std::denorm_present) {
    volatile Type normal = std::numeric_limits<Type>::min();
    volatile Type two = 2;
    volatile Type subnormal = normal / two;
    if (subnormal == 0)
      return false;
    volatile Type divisor = subnormal;
    volatile Type quotient = subnormal / divisor;
    if (quotient != 1)
      return false;
  }
  return true;
}

int
ppl_setround_function(int rounding_mode) {
  return fesetround(rounding_mode);
}

bool (* volatile ppl_check_function_p)() = ppl_check_function;
int (* volatile ppl_setround_function_p)(int) = ppl_setround_function;

int
main() {
  if ((*ppl_setround_function_p)(FE_DOWNWARD) != 0)
    return 255;
  lower[0] = negative / denominator;
  upper[0] = positive / denominator;
  if ((*ppl_setround_function_p)(FE_UPWARD) != 0)
    return 255;
  lower[1] = negative / denominator;
  upper[1] = positive / denominator;
  return (*ppl_check_function_p)() ? 0 : 1;
}

# endif

#elif sparc && defined(HAVE_IEEEFP_H)

int
main() {
  return 0;
}

#else

  choke me

#endif
]])],
  [AC_MSG_RESULT(yes)
   $2=1],
  [AC_MSG_RESULT(no)
   $2=0],
  [AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#if i386 || (sparc && defined(HAVE_IEEEFP_H))
int
main() {
  return 0;
}
#else
  choke me
#endif
]])],
    [AC_MSG_RESULT(yes)
     $2=1],
    [AC_MSG_RESULT(no)
     $2=0])])
])

AC_DEFUN([AC_CHECK_FPU_CONTROL],
[
AC_LANG_PUSH(C++)
AC_CHECK_HEADERS([fenv.h ieeefp.h])
_PPL_CHECK_FP_ROUNDING_CONTROL([float], [ac_cv_float_can_control_fpu])
_PPL_CHECK_FP_ROUNDING_CONTROL([double], [ac_cv_double_can_control_fpu])
_PPL_CHECK_FP_ROUNDING_CONTROL([long double], [ac_cv_long_double_can_control_fpu])
AC_MSG_CHECKING([if it is possible to control the FPU])
if test $ac_cv_float_can_control_fpu = 1 \
|| test $ac_cv_double_can_control_fpu = 1 \
|| test $ac_cv_long_double_can_control_fpu = 1
then
  AC_MSG_RESULT(yes)
  ac_cv_can_control_fpu=1
else
  AC_MSG_RESULT(no)
  ac_cv_can_control_fpu=0
fi
AC_LANG_POP(C++)
])

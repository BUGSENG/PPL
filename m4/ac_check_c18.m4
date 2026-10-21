dnl Require an explicitly selected C18 language mode.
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

AC_DEFUN([PPL_REQUIRE_C18],
[
AC_LANG_PUSH(C)
AC_MSG_CHECKING([for an option that selects C18])
ppl_c18_save_CFLAGS="$CFLAGS"
ppl_c18_works=no
for ppl_c18_flag in -std=c18 -std=c17 -std=iso9899:2018 -std=iso9899:2017 -std=gnu18 -std=gnu17
do
  # Keep the selected standard after user-supplied language options.
  CFLAGS="$ppl_c18_save_CFLAGS $ppl_c18_flag"
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ != 201710L
#error C18 language mode is required
#endif

_Static_assert(_Generic(1, int: 1, default: 0), "int selection");

int main(void) {
  return 0;
}
]])], [ppl_c18_works=yes; break])
done
if test x"$ppl_c18_works" != xyes
then
  CFLAGS="$ppl_c18_save_CFLAGS"
  AC_MSG_RESULT([no])
  AC_MSG_ERROR([a compiler supporting C18 is required; cannot select C18 with the supplied CC, CFLAGS and CPPFLAGS (see config.log)])
fi
AC_MSG_RESULT([$ppl_c18_flag])
AC_LANG_POP(C)
])

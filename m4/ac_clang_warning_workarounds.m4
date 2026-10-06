dnl Configure narrowly scoped Clang warning workarounds.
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

dnl AC_CLANG_WARNING_WORKAROUNDS(LANGUAGE, FLAGS-VARIABLE)
AC_DEFUN([AC_CLANG_WARNING_WORKAROUNDS],
[
AC_REQUIRE([AC_PROG_GREP])
AC_LANG_PUSH([$1])

# Exact floating-point equality is intentional in PPL's numerical domains.
# NRVO diagnostics concern cheap iterator/flag return values, and allocator
# wrapper diagnostics advise annotating our intentional custom operator new.
# These are not correctness checks.  Keep the other -Weverything diagnostics,
# and probe these options for compatibility with older Clang versions.
m4_if([$1], [C++],
  [ppl_clang_advisory_warnings="float-equal nrvo allocator-wrappers"],
  [ppl_clang_advisory_warnings="float-equal"])
for ppl_clang_warning in $ppl_clang_advisory_warnings
do
  AC_MSG_CHECKING([whether $1 Clang supports -Wno-$ppl_clang_warning])
  AS_VAR_COPY([ppl_save_warning_flags], [$2])
  AS_VAR_APPEND([$2], [" -Werror=unknown-warning-option -Wno-$ppl_clang_warning"])
  AC_COMPILE_IFELSE([AC_LANG_PROGRAM([], [])],
    [ppl_clang_advisory_supported=yes], [ppl_clang_advisory_supported=no])
  AS_VAR_COPY([$2], [ppl_save_warning_flags])
  AC_MSG_RESULT([$ppl_clang_advisory_supported])
  if test x"$ppl_clang_advisory_supported" = xyes
  then
    AS_VAR_APPEND([$2], [" -Wno-$ppl_clang_warning"])
  fi
done

# PPL intentionally uses exhaustive enum switches and switches over the
# three possible results of a sign comparison.  Requiring a default in
# these switches is unhelpful; retain -Wswitch to catch missing enum cases.
# Probe the option because older Clang versions do not recognize it.
AC_MSG_CHECKING([whether $1 Clang supports -Wno-switch-default])
AS_VAR_COPY([ppl_save_warning_flags], [$2])
AS_VAR_APPEND([$2], [" -Werror=unknown-warning-option -Wno-switch-default"])
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([], [])],
  [ppl_clang_switch_default=yes], [ppl_clang_switch_default=no])
AS_VAR_COPY([$2], [ppl_save_warning_flags])
AC_MSG_RESULT([$ppl_clang_switch_default])
if test x"$ppl_clang_switch_default" = xyes
then
  AS_VAR_APPEND([$2], [" -Wno-switch-default"])
fi

# Some Apple Clang drivers add /usr/local/include themselves, then warn
# that this is unsafe for cross-compilation even in a native macOS build.
# Disable this diagnostic only when that compiler actually triggers it
# while compiling a trivial native program.  Cross builds and other
# compilers retain the diagnostic, and older Clang versions are supported.
if test x"$cross_compiling" = xno && test x"$build" = x"$host"
then
  AC_MSG_CHECKING([whether native Apple $1 Clang needs the system-directory warning workaround])
  AS_VAR_COPY([ppl_save_warning_flags], [$2])
  AS_VAR_APPEND([$2], [" -Werror=unknown-warning-option -Wno-poison-system-directories"])
  ppl_clang_poison_system_directories=no
  AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[
#if !defined(__apple_build_version__) \
    || !defined(__ENVIRONMENT_MAC_OS_X_VERSION_MIN_REQUIRED__)
# error This workaround is only for Apple Clang targeting macOS.
#endif
]], [])],
  [
    AS_VAR_COPY([$2], [ppl_save_warning_flags])
    AS_VAR_APPEND([$2], [" -fdiagnostics-show-option -Werror=poison-system-directories"])
    AC_COMPILE_IFELSE([AC_LANG_PROGRAM([], [])], [],
      [
        if $GREP 'poison-system-directories' conftest.err >/dev/null 2>&1
        then
          ppl_clang_poison_system_directories=yes
        fi
      ])
  ])
  AS_VAR_COPY([$2], [ppl_save_warning_flags])
  AC_MSG_RESULT([$ppl_clang_poison_system_directories])
  if test x"$ppl_clang_poison_system_directories" = xyes
  then
    AS_VAR_APPEND([$2], [" -Wno-poison-system-directories"])
  fi
fi

AC_LANG_POP([$1])
])

dnl Check GNU Prolog's foreign-code compiler requirements.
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

AC_DEFUN([AC_CHECK_GNU_PROLOG],
[
AC_PATH_PROG(GNU_PROLOG, gprolog$EXEEXT)
AC_PATH_PROG(GPLC, gplc$EXEEXT)
have_gnu_prolog=no
GNU_PROLOG_CPPFLAGS=""
GNU_PROLOG_CXXFLAGS=""
ppl_gnu_prolog_reason="cannot find gprolog and gplc"
if test -n "$GNU_PROLOG" && test -n "$GPLC"
then
  AC_MSG_CHECKING([for GNU Prolog foreign-code compiler flags])
  # Ask the selected runtime for its ABI flags without compiling foreign code.
  # In particular, a register-enabled runtime requires the same reservations
  # in independently compiled C++ interface objects.
  cat > conftest.gnu-prolog-compiler <<'END'
#!/bin/sh
printf '%s\n' "[$]@" > "$PPL_GNU_PROLOG_ARGS"
END
  chmod +x conftest.gnu-prolog-compiler
  echo 'int main(void) { return 0; }' > conftest.gnu-prolog.c
  if PPL_GNU_PROLOG_ARGS="$ac_pwd/conftest.gnu-prolog-args" \
     "$GPLC" --c-compiler "$ac_pwd/conftest.gnu-prolog-compiler" \
       -c "$ac_pwd/conftest.gnu-prolog.c" \
       -o "$ac_pwd/conftest.gnu-prolog.o" >&AS_MESSAGE_LOG_FD 2>&1 \
     && test -s conftest.gnu-prolog-args
  then
    while IFS= read -r ppl_gnu_prolog_arg
    do
      case "$ppl_gnu_prolog_arg" in
        -ffixed-*) GNU_PROLOG_CXXFLAGS="$GNU_PROLOG_CXXFLAGS $ppl_gnu_prolog_arg";;
        -I*) GNU_PROLOG_CPPFLAGS="$GNU_PROLOG_CPPFLAGS $ppl_gnu_prolog_arg";;
      esac
    done < conftest.gnu-prolog-args
    if test -n "$GNU_PROLOG_CXXFLAGS"
    then
      AC_MSG_RESULT([$GNU_PROLOG_CXXFLAGS])
    else
      AC_MSG_RESULT([none])
    fi
    AC_LANG_PUSH([C++])
    ppl_save_CXXFLAGS="$CXXFLAGS"
    ppl_save_CPPFLAGS="$CPPFLAGS"
    ppl_save_cxx_werror_flag="$ac_cxx_werror_flag"
    CXXFLAGS="$CXXFLAGS $GNU_PROLOG_CXXFLAGS"
    # Some drivers return success even with unsupported-option diagnostics,
    # including Intel LLVM under -Werror.  Autoconf must also check stderr.
    ac_cxx_werror_flag=yes
    AC_MSG_CHECKING([whether $CXX accepts GNU Prolog's register ABI])
    AC_COMPILE_IFELSE([AC_LANG_PROGRAM([], [])],
      [AC_MSG_RESULT(yes)
       have_gnu_prolog=yes],
      [AC_MSG_RESULT(no)
       ppl_gnu_prolog_reason="the selected C++ compiler cannot reserve GNU Prolog's registers ($GNU_PROLOG_CXXFLAGS)"])
    ac_cxx_werror_flag="$ppl_save_cxx_werror_flag"
    CPPFLAGS="$CPPFLAGS $GNU_PROLOG_CPPFLAGS"
    if test x$have_gnu_prolog = xyes
    then
      AC_CHECK_HEADER([gprolog.h], [],
        [have_gnu_prolog=no
         ppl_gnu_prolog_reason="cannot compile gprolog.h"])
    fi
    CPPFLAGS="$ppl_save_CPPFLAGS"
    CXXFLAGS="$ppl_save_CXXFLAGS"
    AC_LANG_POP([C++])
  else
    AC_MSG_RESULT(no)
    ppl_gnu_prolog_reason="cannot discover gplc's foreign-code compiler flags"
  fi
  rm -f conftest.gnu-prolog-compiler conftest.gnu-prolog-args \
    conftest.gnu-prolog.c conftest.gnu-prolog.o
fi
if test x$have_gnu_prolog != xyes
then
  case "${enable_interfaces-not_specified}" in
    not_specified | all)
      AC_MSG_WARN([disabling the GNU Prolog interface: $ppl_gnu_prolog_reason]);;
    *) AC_MSG_ERROR([the requested GNU Prolog interface is unavailable: $ppl_gnu_prolog_reason; use a compatible C++ compiler or GNU Prolog built with --disable-regs]);;
  esac
fi
AC_SUBST(GNU_PROLOG_CPPFLAGS)
AC_SUBST(GNU_PROLOG_CXXFLAGS)
])

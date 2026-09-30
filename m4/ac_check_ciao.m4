dnl A function to check for the existence and usability of Ciao-Prolog.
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

AC_DEFUN([AC_CHECK_CIAO_PROLOG],
[
AC_PATH_PROG(ciao_prolog, ciao)
AC_ARG_VAR([CIAOC], [Ciao Prolog compiler])
CIAO_PROLOG=
CIAO_PROLOG_INCLUDE_OPTIONS=
CIAO_PLATFORM=
CIAO_SO_EXT=
CIAO_NEEDS_RPATH=no
case "$host_os" in
  linux*) CIAO_NEEDS_RPATH=yes ;;
esac
ciao_prolog_include_dir=
if test "x$ciao_prolog" != x
then
  ciao_prolog_bin_dir=`dirname "$ciao_prolog"`
  AC_PATH_PROG([CIAOC], [ciaoc], [], [$ciao_prolog_bin_dir])
  if test "x$CIAOC" = x
  then
    AC_MSG_WARN([cannot find ciaoc beside the selected Ciao installation])
    ciao_prolog=
  fi
fi

if test "x$ciao_prolog" != x
then
  AC_MSG_CHECKING([for Ciao foreign interface configuration])
  # Isolate the compiled query and its intermediate files.
  ppl_ciao_tmp=`(umask 077 && mktemp -d "${TMPDIR:-/tmp}/ppl_ciao_XXXXXX") 2>/dev/null`
  if test -z "$ppl_ciao_tmp" || test ! -d "$ppl_ciao_tmp"
  then
    ppl_ciao_tmp="${TMPDIR:-/tmp}/ppl_ciao_$$"
    (umask 077 && mkdir "$ppl_ciao_tmp") || AC_MSG_ERROR([cannot create a Ciao probe directory])
  fi
  cat >"$ppl_ciao_tmp/configuration.pl" <<'_CIAO_CONFIGURATION_EOF'
:- use_module(engine(system_info)).

main(_) :-
    ciao_c_headers_dir(Dir), display(Dir), nl,
    get_platform(Platform), display(Platform), nl,
    get_so_ext(Extension), display(Extension), nl.
_CIAO_CONFIGURATION_EOF
  if "$ciao_prolog" run "$ppl_ciao_tmp/configuration.pl" >"$ppl_ciao_tmp/configuration.out" 2>"$ppl_ciao_tmp/configuration.err"
  then
    ciao_prolog_include_dir=`sed -n '1p' "$ppl_ciao_tmp/configuration.out"`
    CIAO_PLATFORM=`sed -n '2p' "$ppl_ciao_tmp/configuration.out"`
    CIAO_SO_EXT=`sed -n '3p' "$ppl_ciao_tmp/configuration.out"`
  fi
  cat "$ppl_ciao_tmp/configuration.err" >&AS_MESSAGE_LOG_FD
  rm -rf "$ppl_ciao_tmp"
  if test -f "$ciao_prolog_include_dir/ciao_prolog.h" \
     && test -n "$CIAO_PLATFORM" && test -n "$CIAO_SO_EXT"
  then
    CIAO_PROLOG_INCLUDE_OPTIONS="-I${ciao_prolog_include_dir}"
    AC_MSG_RESULT([$CIAO_PLATFORM, $CIAO_SO_EXT])
  else
    AC_MSG_RESULT([not found])
    AC_MSG_WARN([cannot query the Ciao foreign interface configuration])
    ciao_prolog=
  fi
fi

if test "x$ciao_prolog" != x
then
  ac_save_CPPFLAGS="$CPPFLAGS"
  CPPFLAGS="$CPPFLAGS $CIAO_PROLOG_INCLUDE_OPTIONS"
  AC_LANG_PUSH(C++)
  AC_CHECK_HEADER([ciao_prolog.h], [], [ciao_prolog=])
  AC_LANG_POP(C++)
  CPPFLAGS="$ac_save_CPPFLAGS"
fi

AC_SUBST(CIAO_PROLOG)
AC_SUBST(CIAO_PROLOG_INCLUDE_OPTIONS)
AC_SUBST(CIAO_PLATFORM)
AC_SUBST(CIAO_SO_EXT)
AC_SUBST(CIAO_NEEDS_RPATH)

if test "x$ciao_prolog" != x
then
  CIAO_PROLOG="$ciao_prolog"
  have_ciao_prolog=yes
else
  have_ciao_prolog=no
fi
])

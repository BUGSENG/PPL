dnl Check for optional StrictDoc requirements documentation support.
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

dnl PPL_CHECK_STRICTDOC(MINIMUM_VERSION)
AC_DEFUN([PPL_CHECK_STRICTDOC],
[
AC_REQUIRE([AC_PROG_SED])
AC_ARG_VAR([STRICTDOC], [full path to the StrictDoc executable])
AC_ARG_WITH([strictdoc],
  AS_HELP_STRING([--with-strictdoc=PATH],
                 [use the StrictDoc executable at PATH]),
  [STRICTDOC="$withval"])

STRICTDOC_MIN_VERSION="$1"
STRICTDOC_VERSION=
ppl_have_strictdoc=no
ppl_strictdoc_disabled=no
case "$STRICTDOC" in
  no) ppl_strictdoc_disabled=yes ;;
  yes | '')
    STRICTDOC=
    AC_PATH_PROG([STRICTDOC], [strictdoc], [no])
    ;;
esac

AC_MSG_CHECKING([for StrictDoc >= $STRICTDOC_MIN_VERSION])
if test x"$STRICTDOC" != xno
then
  # Keep relative executable paths valid in recursive make subdirectories.
  case "$STRICTDOC" in
    /* | ?:[[\\/]]*) ;;
    *) STRICTDOC="$ac_pwd/$STRICTDOC" ;;
  esac
  if test -x "$STRICTDOC" \
      && ppl_strictdoc_output=`"$STRICTDOC" --version 2>&AS_MESSAGE_LOG_FD`
  then
    STRICTDOC_VERSION=`AS_ECHO(["$ppl_strictdoc_output"]) \
      | $SED -n 's/^\([[0-9]][[0-9]]*\.[[0-9]][[0-9]]*\.[[0-9]][[0-9]]*\)$/\1/p'`
    # Accept the numeric release version printed by StrictDoc's CLI.
    if test -n "$STRICTDOC_VERSION" \
        && test x"$STRICTDOC_VERSION" = x"$ppl_strictdoc_output"
    then
      AS_VERSION_COMPARE([$STRICTDOC_VERSION], [$STRICTDOC_MIN_VERSION],
        [], [ppl_have_strictdoc=yes], [ppl_have_strictdoc=yes])
    fi
  fi
fi
if test x"$ppl_have_strictdoc" = xyes
then
  AC_MSG_RESULT([$STRICTDOC_VERSION])
else
  if test -n "$STRICTDOC_VERSION"
  then
    AC_MSG_RESULT([no (found $STRICTDOC_VERSION)])
  else
    AC_MSG_RESULT([no])
  fi
  STRICTDOC=no
  if test x"$ppl_strictdoc_disabled" != xyes \
      && test x"$build_documentation" != xno
  then
    AC_MSG_WARN([browsable requirements will not be built. Install StrictDoc at least version $STRICTDOC_MIN_VERSION and, if it is not accessible via PATH, use --with-strictdoc=/full/path/to/strictdoc.])
  fi
fi
AC_SUBST([STRICTDOC])
AC_SUBST([STRICTDOC_MIN_VERSION])
AC_SUBST([STRICTDOC_VERSION])
AM_CONDITIONAL([HAVE_STRICTDOC], [test x"$ppl_have_strictdoc" = xyes])
])

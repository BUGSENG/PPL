dnl A function to check for the existence and usability of XSB Prolog.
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

AC_DEFUN([AC_CHECK_XSB_PROLOG],
[
AC_PATH_PROG(xsb_prolog, xsb)
if test "x$xsb_prolog" != x
then
  AC_MSG_CHECKING([for XSB version 5.0.0 or later])
  xsb_prolog_version=`"$xsb_prolog" --nobanner --quietload --noprompt \
    -e "xsb_configuration(version, X), write(X), nl, halt." 2>/dev/null`
  AS_CASE([$xsb_prolog_version],
    [*@<:@!0-9.@:>@*|""], [xsb_prolog=""],
    [AS_VERSION_COMPARE([$xsb_prolog_version], [5.0.0],
       [xsb_prolog=""], [], [])])
  if test "x$xsb_prolog" != x
  then
    AC_MSG_RESULT([$xsb_prolog_version])
  else
    AC_MSG_RESULT([no])
    AC_MSG_WARN([the XSB interface requires XSB 5.0.0 or later])
  fi
fi
if test x$xsb_prolog != x
then
  dnl The foreign language interface include file is `cinterf.h',
  dnl but this resides in the emulator directory and is not installed
  dnl in any standard place.
  xsb_emu_dir=`"$xsb_prolog" --nobanner --quietload --noprompt \
                -e "write('emudir='), \
                  xsb_configuration(emudir, X), write(X), nl, halt." \
                    2>/dev/null | sed "s/^emudir=//g"`
  xsb_config_dir=`"$xsb_prolog" --nobanner --quietload --noprompt \
                   -e "write('config_dir='), \
                     xsb_configuration(config_dir,X), write(X), nl, halt." \
                       2>/dev/null | sed "s/^config_dir=//g"`
  XSB_PROLOG_INCLUDE_OPTIONS="-I${xsb_emu_dir} -I${xsb_config_dir}"
  AC_SUBST(XSB_PROLOG_INCLUDE_OPTIONS)
  XSB_PROLOG="$xsb_prolog"
  case "$host_os" in
    darwin*)
      dnl The shell launcher loses DYLD_LIBRARY_PATH under macOS SIP.
      dnl Invoke the native executable so libtool can find the uninstalled PPL.
      if test -x "$xsb_config_dir/bin/xsb"; then
        XSB_PROLOG="$xsb_config_dir/bin/xsb"
      fi
      ;;
  esac
  AC_SUBST(XSB_PROLOG)
fi

if test x$xsb_prolog != x
then
  have_xsb_prolog=yes
else
  have_xsb_prolog=no
fi
])

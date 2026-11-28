dnl A function to test for the existence and usability of particular
dnl versions of the PPL, defining macros containing the required paths.
dnl Copyright (C) 1997 Owen Taylor
dnl Copyright (C) 2001-2010 Roberto Bagnara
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
dnl site: https://bugseng.com/ppl .

dnl AM_PATH_PPL([MINIMUM-VERSION, [ACTION-IF-FOUND [, ACTION-IF-NOT-FOUND]]])
dnl Test for PPL, and define PPL_CPPFLAGS, PPL_LDFLAGS, ... what else?

AC_DEFUN([AM_PATH_PPL],
[
dnl Get the required information from the ppl-config program.
AC_ARG_WITH(ppl-prefix,
  AS_HELP_STRING([--with-ppl-prefix=PREFIX],
    [prefix used to configure the PPL]),
  ppl_prefix="$withval",
  ppl_prefix="")
AC_ARG_WITH(ppl-exec-prefix,
  AS_HELP_STRING([--with-ppl-exec-prefix=PREFIX],
    [exec-prefix used to configure the PPL]),
  ppl_exec_prefix="$withval",
  ppl_exec_prefix="")
AC_ARG_ENABLE([ppl-test], [], [legacy_ppltest=$enableval], [legacy_ppltest=yes])
AC_ARG_ENABLE([ppltest],
  AS_HELP_STRING([--disable-ppltest],
    [do not try to compile and run a test PPL program]),
  [enable_ppltest=$enableval], [enable_ppltest=$legacy_ppltest])

if test "x$ppl_exec_prefix" != x
then
  if test "x${PPL_CONFIG+set}" != xset
  then
    PPL_CONFIG="$ppl_exec_prefix/bin/ppl-config"
  fi
fi
if test "x$ppl_prefix" != x
then
  if test "x${PPL_CONFIG+set}" != xset
  then
    PPL_CONFIG="$ppl_prefix/bin/ppl-config"
  fi
fi

dnl Keep each optional directory override as one argument. Function positional
dnl parameters are local to the function, leaving configure's arguments intact.
ppl_config_query () {
  if test "x$ppl_prefix" != x; then
    set -- "--prefix=$ppl_prefix" "[$]@"
  fi
  if test "x$ppl_exec_prefix" != x; then
    set -- "--exec-prefix=$ppl_exec_prefix" "[$]@"
  fi
  "$PPL_CONFIG" "[$]@"
}

dnl Put the selected installation's flags before the user's CPPFLAGS and
dnl LDFLAGS in an Autoconf compile or link command, so that another PPL on a
dnl habitual search path is not found first.  PPL_CPPFLAGS moves before
dnl $CPPFLAGS; only the -L words of PPL_LDFLAGS are copied before $LDFLAGS,
dnl and the complete PPL_LDFLAGS still follows the test object.  The inserted
dnl text keeps the shell quoting of the metadata, which is interpreted only
dnl when Autoconf evaluates the command.
ppl_quote_word () {
  dnl Some sed implementations discard an unterminated input line.
  ppl_quoted=$(printf '%s\n' "[$]1" | sed "s/'/'\\\\''/g")
  ppl_quoted="'$ppl_quoted'"
}
ppl_collect_library_dirs () {
  ppl_first_ldflags=
  eval "set -- [$]1"
  while test "[$]#" -gt 0; do
    case [$]1 in
      -L)
        shift
        test "[$]#" -gt 0 || break
        ppl_word="-L[$]1"
        ;;
      -L*)
        ppl_word=[$]1
        ;;
      *)
        shift
        continue
        ;;
    esac
    ppl_quote_word "$ppl_word"
    ppl_first_ldflags="$ppl_first_ldflags$ppl_quoted "
    shift
  done
}
ppl_prefer_selected () {
  ppl_command=[$]1
  case $ppl_command in
    *'$CPPFLAGS'*)
      ppl_command=${ppl_command%%'$CPPFLAGS'*}"$PPL_CPPFLAGS "'$CPPFLAGS'${ppl_command#*'$CPPFLAGS'}
      ;;
    *)
      ppl_command="$ppl_command $PPL_CPPFLAGS"
      ;;
  esac
  case $ppl_command in
    *'$LDFLAGS'*)
      ppl_command=${ppl_command%%'$LDFLAGS'*}$ppl_first_ldflags'$LDFLAGS'${ppl_command#*'$LDFLAGS'}
      ;;
  esac
}

AC_PATH_PROG(PPL_CONFIG, ppl-config, no)
min_ppl_version=ifelse([$1], ,0.0,$1)
if test \( "x$min_ppl_version" = "x0.0" \) -o \( "x$min_ppl_version" = "x0.0.0" \)
then
  AC_MSG_CHECKING([for the Parma Polyhedra Library])
else
  AC_MSG_CHECKING([for the Parma Polyhedra Library, version >= $min_ppl_version])
fi
no_ppl=""
if test "x$PPL_CONFIG" = xno
then
  no_ppl=yes
else
  PPL_CPPFLAGS=`ppl_config_query --cppflags`
  PPL_LDFLAGS=`ppl_config_query --ldflags`
  ppl_config_version="`ppl_config_query --version`"

  if test "x$enable_ppltest" = xyes
  then
    ac_save_CPPFLAGS="$CPPFLAGS"
    ac_save_LDFLAGS="$LDFLAGS"

dnl Now check if the installed PPL is sufficiently new.
dnl (Also sanity checks the results of ppl-config to some extent.)

    AC_LANG_PUSH(C++)

    ppl_save_ac_compile=$ac_compile
    ppl_save_ac_link=$ac_link
dnl Insert shell-quoted metadata before Autoconf evaluates the commands.
    ppl_collect_library_dirs "$PPL_LDFLAGS"
    ppl_prefer_selected "$ac_compile"
    ac_compile=$ppl_command
    ppl_prefer_selected "$ac_link"
    ac_link="$ppl_command $PPL_LDFLAGS"

    rm -f conf.ppltest
    AC_RUN_IFELSE([AC_LANG_SOURCE([[
#include <ppl.hh>
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace PPL = Parma_Polyhedra_Library;

using std::cout;
using std::endl;
using std::strcmp;

int
main() {
  system("touch conf.ppltest");

  unsigned min_ppl_major, min_ppl_minor, min_ppl_revision, min_ppl_beta;
  int n = sscanf("$min_ppl_version",
                 "%u.%u.%upre%u%*c",
                 &min_ppl_major, &min_ppl_minor,
                 &min_ppl_revision, &min_ppl_beta);
  bool min_ppl_version_ok = true;
  if (n == 4) {
    if (min_ppl_beta == 0)
      min_ppl_version_ok = false;
  }
  else if (n == 3) {
    n = sscanf("$min_ppl_version",
               "%u.%u.%u%*c",
               &min_ppl_major, &min_ppl_minor, &min_ppl_revision);
    if (n != 3)
      min_ppl_version_ok = false;
    else
      min_ppl_beta = 0;
  }
  else if (n == 2) {
    n = sscanf("$min_ppl_version",
               "%u.%upre%u%*c",
               &min_ppl_major, &min_ppl_minor, &min_ppl_beta);
    if (n == 3) {
      if (min_ppl_beta == 0)
        min_ppl_version_ok = false;
      else
        min_ppl_revision = 0;
    }
    else if (n == 2) {
      n = sscanf("$min_ppl_version",
                 "%u.%u%*c",
                 &min_ppl_major, &min_ppl_minor);
      if (n != 2)
        min_ppl_version_ok = false;
      else {
        min_ppl_revision = 0;
        min_ppl_beta = 0;
      }
    }
    else
      min_ppl_version_ok = false;
  }
  else
    min_ppl_version_ok = false;

  if (!min_ppl_version_ok) {
    cout << "illegal version string '$min_ppl_version'"
         << endl;
    return 1;
  }

  if (strcmp("$ppl_config_version", PPL::version()) != 0) {
    cout << "\n*** 'ppl-config --version' returned $ppl_config_version, "
            "but PPL version "
         << PPL::version()
         << "\n*** was found. Select PPL_CONFIG from the intended installation."
            "\n*** Use its matching headers and libraries, and check the platform's"
            "\n*** run-time library search paths."
            "\n*** Remove a stale config.cache before rerunning configure."
         << endl;
      return 1;
  }
  else if (strcmp(PPL_VERSION, PPL::version()) != 0) {
    cout << "\n*** PPL header file (version " PPL_VERSION ") does not match"
         << "\n*** library (version " << PPL::version() << ")"
         << endl;
      return 1;
  }
  else if (PPL_VERSION_MAJOR < min_ppl_major
           || (PPL_VERSION_MAJOR == min_ppl_major
              && PPL_VERSION_MINOR < min_ppl_minor)
           || (PPL_VERSION_MAJOR == min_ppl_major
              && PPL_VERSION_MINOR == min_ppl_minor
              && PPL_VERSION_REVISION < min_ppl_revision)
           || (PPL_VERSION_MAJOR == min_ppl_major
              && PPL_VERSION_MINOR == min_ppl_minor
              && PPL_VERSION_REVISION == min_ppl_revision
              && PPL_VERSION_BETA != 0
              && (min_ppl_beta == 0
                  || PPL_VERSION_BETA < min_ppl_beta))) {
      cout << "\n*** An old version of PPL (" PPL_VERSION ") was found."
              "\n*** You need at least PPL version $min_ppl_version."
              "\n*** PPL downloads: https://bugseng.com/ppl/download/"
              "\n*** If a suitable version is already installed, set PPL_CONFIG"
              "\n*** to its ppl-config and use its matching headers and libraries."
              "\n*** Check the platform's run-time library search paths."
              "\n*** Remove a stale config.cache before rerunning configure."
           << endl;
      return 1;
  }
  return 0;
}
]])], [], [no_ppl=yes],
      [echo $ac_n "cross compiling; assumed OK... $ac_c"])

    ac_compile=$ppl_save_ac_compile
    ac_link=$ppl_save_ac_link
    AC_LANG_POP

    CPPFLAGS="$ac_save_CPPFLAGS"
    LDFLAGS="$ac_save_LDFLAGS"
  fi
fi

if test "x$no_ppl" = x
then
  AC_MSG_RESULT(yes)
  ifelse([$2], , :, [$2])
else
  AC_MSG_RESULT(no)
  if test x"$PPL_CONFIG" = xno
  then
    echo "*** The ppl-config script installed by PPL could not be found."
    echo "*** If the PPL was installed in PREFIX, make sure PREFIX/bin is in"
    echo "*** your path, or set the PPL_CONFIG environment variable to the"
    echo "*** full path to ppl-config."
  else
    if test -f conf.ppltest
    then
      :
    else
      echo "*** Could not run PPL test program, checking why..."
      AC_LANG_PUSH([C++])
      ppl_save_ac_link=$ac_link
      ppl_collect_library_dirs "$PPL_LDFLAGS"
      ppl_prefer_selected "$ac_link"
      ac_link="$ppl_command $PPL_LDFLAGS"
      AC_LINK_IFELSE([AC_LANG_PROGRAM([[
#include <ppl.hh>
using namespace Parma_Polyhedra_Library;
]],
[[
  return version_major() || version_minor()
  || version_revision() || version_beta();
]])],
[
  echo "*** The test program compiled, but did not run. Check config.log"
  echo "*** for the exact failure. The run-time loader may be unable to find"
  echo "*** the intended PPL library or one of its dependencies."
  echo "*** Select PPL_CONFIG from the intended installation and use its"
  echo "*** matching headers and libraries. Check the platform's run-time"
  echo "*** library search paths and loader diagnostics."
  echo "***"
  echo "*** Multiple PPL installations can coexist when configuration and"
  echo "*** library discovery consistently select the intended installation."
  echo "*** Remove a stale config.cache before rerunning configure."
],
[
  echo "*** The test program failed to compile or link. See config.log"
  echo "*** for the exact error. Select PPL_CONFIG from the intended"
  echo "*** installation and check its header and library paths, compiler"
  echo "*** compatibility and required dependencies. Repair the installation"
  echo "*** if those files are missing or inconsistent."
])
      ac_link=$ppl_save_ac_link
      AC_LANG_POP([C++])
      CPPFLAGS="$ac_save_CPPFLAGS"
      LDFLAGS="$ac_save_LDFLAGS"
    fi
  fi
  PPL_CPPFLAGS=""
  PPL_LDFLAGS=""
  ifelse([$3], , :, [$3])
fi
AC_SUBST(PPL_CPPFLAGS)
AC_SUBST(PPL_LDFLAGS)
rm -f conf.ppltest
])

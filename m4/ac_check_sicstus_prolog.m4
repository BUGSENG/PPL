dnl A function to check for the existence and usability of SICStus Prolog.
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

AC_DEFUN([AC_CHECK_SICSTUS_PROLOG],
[
AC_PATH_PROG(sicstus_prolog, sicstus)
SICSTUS_PROLOG=
SICSTUS_SPLFR=
SICSTUS_SPLD=
SICSTUS_FOREIGN_RESOURCE_SUFFIX=
SICSTUS_TOOL_CXX_OPTIONS=
SICSTUS_SPLD_RUNTIME_OPTIONS=
SICSTUS_RUNTIME_DIR=
if test "x$sicstus_prolog" != x
then
  AC_MSG_CHECKING([for the SICStus installation directory])
  if sicstus_prolog_app_dir=`"$sicstus_prolog" -f --goal "use_module(library(system)), environ('SP_APP_DIR', X), write(X), nl, halt." 2>/dev/null` \
     && test -d "$sicstus_prolog_app_dir"
  then
    sicstus_prolog_base=`dirname "$sicstus_prolog_app_dir"`
    AC_MSG_RESULT([$sicstus_prolog_base])
  else
    AC_MSG_RESULT([not found])
    AC_MSG_WARN([cannot query the SICStus installation directory])
    sicstus_prolog=""
  fi
fi

if test "x$sicstus_prolog" != x
then
  SICSTUS_PROLOG_INCLUDE_OPTIONS="-I${sicstus_prolog_base}/include"
  ac_save_CPPFLAGS="$CPPFLAGS"
  CPPFLAGS="$CPPFLAGS $SICSTUS_PROLOG_INCLUDE_OPTIONS"
  AC_LANG_PUSH(C++)
  # We require SICStus Prolog 3.9.1 or later.
  AC_CHECK_HEADER(sicstus/sicstus.h,
                  AC_MSG_CHECKING([for SICStus version 3.9.1 or later])
                  AC_EGREP_CPP(yes,
                    [
                      #include <sicstus/sicstus.h>
                      #if SICSTUS_MAJOR_VERSION > 3 || (SICSTUS_MAJOR_VERSION == 3 && SICSTUS_MINOR_VERSION > 9) || (SICSTUS_MAJOR_VERSION == 3 && SICSTUS_MINOR_VERSION == 9 && SICSTUS_REVISION_VERSION >= 1)
                      yes
                      #endif
                    ],
                    AC_MSG_RESULT(yes),
                    sicstus_prolog=""
                    AC_MSG_RESULT(no)
                  ),
                  sicstus_prolog="")
  AC_LANG_POP(C++)
  CPPFLAGS="$ac_save_CPPFLAGS"
fi

if test "x$sicstus_prolog" != x
then
  AC_MSG_CHECKING([for the SICStus foreign resource tools])
  sicstus_prolog_bin_dir=`dirname "$sicstus_prolog"`
  for sicstus_prolog_tool_dir in "$sicstus_prolog_app_dir" "$sicstus_prolog_bin_dir"
  do
    if test -x "$sicstus_prolog_tool_dir/splfr" \
       && test -x "$sicstus_prolog_tool_dir/spld"
    then
      SICSTUS_SPLFR="${sicstus_prolog_tool_dir%/}/splfr"
      SICSTUS_SPLD="${sicstus_prolog_tool_dir%/}/spld"
      break
    fi
  done
  if test "x$SICSTUS_SPLFR" != x
  then
    AC_MSG_RESULT([$SICSTUS_SPLFR and $SICSTUS_SPLD])
  else
    AC_MSG_RESULT([not found])
    AC_MSG_WARN([cannot find splfr and spld beside the selected SICStus installation])
    sicstus_prolog=""
  fi
fi

if test "x$sicstus_prolog" != x
then
  AC_MSG_CHECKING([for the SICStus foreign resource suffix])
  if sicstus_prolog_resource=`"$sicstus_prolog" -f --goal "absolute_file_name('conftest', X, [[file_type(foreign_resource),access(none)]]), write(X), nl, halt." 2>/dev/null`
  then
    SICSTUS_FOREIGN_RESOURCE_SUFFIX="${sicstus_prolog_resource##*conftest}"
  fi
  case "$SICSTUS_FOREIGN_RESOURCE_SUFFIX" in
    .[[a-zA-Z0-9]]*)
      AC_MSG_RESULT([$SICSTUS_FOREIGN_RESOURCE_SUFFIX])
      ;;
    *)
      AC_MSG_RESULT([not found])
      AC_MSG_WARN([cannot query the SICStus foreign resource suffix])
      SICSTUS_FOREIGN_RESOURCE_SUFFIX=
      sicstus_prolog=""
      ;;
  esac
fi

if test "x$sicstus_prolog" != x
then
  AC_MSG_CHECKING([whether the SICStus tools support C++ compiler selection])
  dnl --cxx was added in SICStus 4.7, after --conf.  Keep the legacy
  dnl invocation for older supported versions that do not have these options.
  if "$SICSTUS_SPLFR" --help 2>&1 | $GREP -e '--cxx ' >/dev/null \
     && "$SICSTUS_SPLD" --help 2>&1 | $GREP -e '--cxx ' >/dev/null
  then
    SICSTUS_TOOL_CXX_OPTIONS='--cxx --conf CC="$(CC)" --conf CXX="$(CXX)" --cxxflag="$(AM_CXXFLAGS) $(CXXFLAGS)"'
    SICSTUS_SPLD_RUNTIME_OPTIONS=--no-moveable
    AC_MSG_RESULT([yes])
  else
    AC_MSG_RESULT([no])
  fi
fi

if test "x$sicstus_prolog" != x
then
  case "$host_os" in
    darwin*)
      dnl The dynamic runtime uses a loader-relative install name on macOS.
      dnl Link this runtime statically without changing libtool's PPL selection.
      AC_MSG_CHECKING([for a SICStus static runtime on macOS])
      sicstus_prolog_static_runtime=
      for sicstus_prolog_archive in "$sicstus_prolog_base"/lib/libsprt*.a
      do
        if test -f "$sicstus_prolog_archive"
        then
          sicstus_prolog_static_runtime="$sicstus_prolog_archive"
          break
        fi
      done
      if test "x$sicstus_prolog_static_runtime" != x
      then
        AC_MSG_RESULT([$sicstus_prolog_static_runtime])
        SICSTUS_SPLD_RUNTIME_OPTIONS="$SICSTUS_SPLD_RUNTIME_OPTIONS -Wc,--static"
        AC_MSG_CHECKING([for the SICStus runtime directory])
        if sicstus_prolog_library_dir=`"$sicstus_prolog" -f --goal "absolute_file_name(library('.'), X, [[file_type(directory),access(read)]]), write(X), nl, halt." 2>/dev/null` \
           && SICSTUS_RUNTIME_DIR=`cd "$sicstus_prolog_library_dir/.." && pwd -P` \
           && test -r "$SICSTUS_RUNTIME_DIR/bin/spds.sav"
        then
          AC_MSG_RESULT([$SICSTUS_RUNTIME_DIR])
        else
          AC_MSG_RESULT([not found])
          AC_MSG_WARN([cannot locate the SICStus development boot files])
          SICSTUS_RUNTIME_DIR=
          sicstus_prolog=""
        fi
      else
        AC_MSG_RESULT([not found])
        AC_MSG_WARN([the SICStus interface on macOS requires the SICStus static runtime])
        sicstus_prolog=""
      fi
      ;;
  esac
fi

AC_SUBST(SICSTUS_PROLOG)
AC_SUBST(SICSTUS_SPLFR)
AC_SUBST(SICSTUS_SPLD)
AC_SUBST(SICSTUS_PROLOG_INCLUDE_OPTIONS)
AC_SUBST(SICSTUS_FOREIGN_RESOURCE_SUFFIX)
AC_SUBST(SICSTUS_TOOL_CXX_OPTIONS)
AC_SUBST(SICSTUS_SPLD_RUNTIME_OPTIONS)
AC_SUBST(SICSTUS_RUNTIME_DIR)
AC_SUBST(SICSTUS_DYNAMIC_DOMAIN_OBJECTS)

dnl The selected domain objects are computed later in configure.ac.
AC_CONFIG_COMMANDS_PRE([
  SICSTUS_DYNAMIC_DOMAIN_OBJECTS=
  for sicstus_prolog_object in $required_instantiations_prolog_cxx_objects
  do
    SICSTUS_DYNAMIC_DOMAIN_OBJECTS="$SICSTUS_DYNAMIC_DOMAIN_OBJECTS libppl_sicstus_dynamic_la-$sicstus_prolog_object"
  done
])

if test "x$sicstus_prolog" != x
then
  SICSTUS_PROLOG="$sicstus_prolog"
  have_sicstus_prolog=yes
else
  have_sicstus_prolog=no
fi
])

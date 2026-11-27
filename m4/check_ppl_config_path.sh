#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
# Exercise selected ppl-config executable paths without a PPL installation.
set -eu
LC_ALL=C
export LC_ALL
command -v autoconf >/dev/null 2>&1 || exit 77
: "${CC:?Configured C compiler is required}"
: "${CXX:?Configured C++ compiler is required}"
source_directory=$(cd "$srcdir" && pwd)
macro_directory=${PPL_AUTOCONF_TEST_MACRO_DIR:-$source_directory}
work=$(pwd)/ppl-config-path-$$
(umask 077 && mkdir "$work") || exit 1
cleanup () {
  if test "${PPL_AUTOCONF_TEST_KEEP-no}" = yes; then
    echo "PPL executable path evidence: $work"
  else
    rm -rf "$work"
  fi
}
trap cleanup 0
trap 'exit 1' 1 2 3 15
mkdir "$work/include" "$work/stale" "$work/ordinary" \
  "$work/with spaces 'and' [brackets]"
cat >"$work/include/ppl.hh" <<'HEADER'
#include <cstring>
#define PPL_VERSION "2.0pre1"
#define PPL_VERSION_MAJOR 2
#define PPL_VERSION_MINOR 0
#define PPL_VERSION_REVISION 0
#define PPL_VERSION_BETA 1
namespace Parma_Polyhedra_Library {
inline const char* version() { return PPL_VERSION; }
inline int version_major() { return 2; }
inline int version_minor() { return 0; }
inline int version_revision() { return 0; }
inline int version_beta() { return 1; }
}
HEADER
cat >"$work/include/ppl_c.h" <<'HEADER'
#include <string.h>
#define PPL_VERSION "2.0pre1"
#define PPL_VERSION_MAJOR 2
#define PPL_VERSION_MINOR 0
#define PPL_VERSION_REVISION 0
#define PPL_VERSION_BETA 1
static inline int ppl_version(const char** s) { *s = PPL_VERSION; return 0; }
static inline int ppl_version_major(void) { return 2; }
static inline int ppl_version_minor(void) { return 0; }
static inline int ppl_version_revision(void) { return 0; }
static inline int ppl_version_beta(void) { return 1; }
HEADER
# An older installation reached through the caller's CPPFLAGS must not be
# found before the headers selected by ppl-config.
for header in ppl.hh ppl_c.h; do
  sed -e 's/"2\.0pre1"/"1.2"/' -e 's/MINOR 0/MINOR 2/' -e 's/MAJOR 2/MAJOR 1/' \
    -e 's/BETA 1/BETA 0/' "$work/include/$header" >"$work/stale/$header"
done
cat >"$work/ppl-config" <<'CONFIG'
#!/bin/sh
printf '%s\n' "$*" >>"$PPL_PATH_TEST_LOG"
case "$*" in
  --cppflags) printf '%s\n' '-I../include' ;;
  --ldflags|--interface=C\ --ldflags) printf '%s\n' "$PPL_PATH_TEST_LDFLAGS" ;;
  --version) printf '%s\n' 2.0pre1 ;;
  *) exit 1 ;;
esac
CONFIG
for directory in ordinary "with spaces 'and' [brackets]"; do
  cp "$work/ppl-config" "$work/$directory/ppl-config"
  chmod +x "$work/$directory/ppl-config"
done
for interface in c cxx; do
  case "$interface" in
    c) macro=ppl_c.m4; probe=AM_PATH_PPL_C ;;
    cxx) macro=ppl.m4; probe=AM_PATH_PPL ;;
  esac
  driver="$work/driver-$interface"
  mkdir "$driver"
  cp "$macro_directory/$macro" "$driver/ppl-probe.m4"
  cat >"$driver/configure.ac" <<'AUTOCONF'
AC_INIT([PPL executable path regression], [1])
AC_PROG_CC
AC_PROG_CXX
m4_include([ppl-probe.m4])
ppl_path_saved_CPPFLAGS=$CPPFLAGS
ppl_path_saved_LDFLAGS=$LDFLAGS
AUTOCONF
  printf '%s([2.0pre1], [ppl_path_found=yes], [ppl_path_found=no])\n' \
    "$probe" >>"$driver/configure.ac"
  cat >>"$driver/configure.ac" <<'AUTOCONF'
AC_LANG_ASSERT([C])
AS_IF([test "x$ppl_path_found" != "x$PPL_PATH_EXPECT_FOUND"],
  [AC_MSG_ERROR([selected executable path gave the wrong result])])
AS_IF([test "x$CPPFLAGS" != "x$ppl_path_saved_CPPFLAGS" ||
       test "x$LDFLAGS" != "x$ppl_path_saved_LDFLAGS"],
  [AC_MSG_ERROR([executable path probe did not restore caller flags])])
AS_IF([test "x$ppl_path_found" = xyes], [
  AS_IF([test "x$PPL_CPPFLAGS" != x-I../include ||
         test "x$PPL_LDFLAGS" != "x$PPL_PATH_TEST_LDFLAGS"],
    [AC_MSG_ERROR([selected executable flags were not retained])])
])
AC_OUTPUT
AUTOCONF
  if ! (cd "$driver" && autoconf >autoconf.log 2>&1); then
    cat "$driver/autoconf.log" >&2
    exit 1
  fi
  for path_kind in ordinary spaces missing stale split_ldflags; do
    case "$path_kind" in
      ordinary) directory=ordinary; expected=yes; selections='explicit path' ;;
      stale|split_ldflags) directory=ordinary; expected=yes; selections=explicit ;;
      spaces) directory="with spaces 'and' [brackets]"; expected=yes; selections='explicit path' ;;
      missing) directory=ordinary; expected=no; selections=missing ;;
    esac
    for selection in $selections; do
      case_directory="$work/$interface-$path_kind-$selection"
      mkdir "$case_directory"
      if ! (
        cd "$case_directory"
        unset PPL_CONFIG
        PPL_PATH_TEST_LDFLAGS=-L../include
        if test "$path_kind" = split_ldflags; then
          PPL_PATH_TEST_LDFLAGS='-L ../include'
        fi
        export PPL_PATH_TEST_LDFLAGS
        if test "$path_kind" = stale; then
          CPPFLAGS=-I../stale; export CPPFLAGS
        fi
        case "$selection" in
          explicit) PPL_CONFIG="$work/$directory/ppl-config"; export PPL_CONFIG ;;
          path) PATH="$work/$directory:$PATH"; export PATH ;;
          missing) PPL_CONFIG=no; export PPL_CONFIG ;;
        esac
        CONFIG_SITE=/dev/null PPL_PATH_EXPECT_FOUND="$expected" \
          PPL_PATH_TEST_LOG="$case_directory/queries.log" \
          "$driver/configure" --cache-file=/dev/null >configure.log 2>&1
      ); then
        cat "$case_directory/configure.log" >&2
        exit 1
      fi
      if test "$expected" = yes; then
        {
          printf '%s\n' --cppflags
          case "$interface" in
            c) printf '%s\n' '--interface=C --ldflags' ;;
            cxx) printf '%s\n' --ldflags ;;
          esac
          printf '%s\n' --version
        } >"$case_directory/expected-queries.log"
        if ! cmp "$case_directory/expected-queries.log" \
                  "$case_directory/queries.log"; then
          cat "$case_directory/queries.log" >&2
          exit 1
        fi
      else
        test ! -f "$case_directory/queries.log" || exit 1
      fi
      printf 'PASS: PPL executable path interface=%s path=%s selection=%s\n' \
        "$interface" "$path_kind" "$selection"
    done
  done
done

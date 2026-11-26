#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
# Exercise the real C and C++ version probes with private version-query APIs.
# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu
LC_ALL=C
export LC_ALL
command -v autoconf >/dev/null 2>&1 || exit 77
: "${CC:?Configured C compiler is required}"
: "${CXX:?Configured C++ compiler is required}"
source_directory=$(cd "$srcdir" && pwd)
macro_directory=${PPL_AUTOCONF_TEST_MACRO_DIR:-$source_directory}
work=$(pwd)/ppl-version-$$
(umask 077 && mkdir "$work") || exit 1
cleanup () {
  if test "${PPL_AUTOCONF_TEST_KEEP-no}" = yes; then
    echo "PPL version probe evidence: $work"
  else
    rm -rf "$work"
  fi
}
trap cleanup 0
trap 'exit 1' 1 2 3 15
mkdir "$work/include" "$work/run"
cp "$macro_directory/ppl.m4" "$macro_directory/ppl_c.m4" "$work/run/"
cat >"$work/include/ppl.hh" <<'HEADER'
#include "fixture-version.h"
#include <cstring>
namespace Parma_Polyhedra_Library {
inline const char* version() { return PPL_VERSION; }
inline int version_major() { return PPL_VERSION_MAJOR; }
inline int version_minor() { return PPL_VERSION_MINOR; }
inline int version_revision() { return PPL_VERSION_REVISION; }
inline int version_beta() { return PPL_VERSION_BETA; }
}
HEADER
cat >"$work/include/ppl_c.h" <<'HEADER'
#include "fixture-version.h"
#include <string.h>
static inline int ppl_version(const char** s) { *s = PPL_VERSION; return 0; }
static inline int ppl_version_major(void) { return PPL_VERSION_MAJOR; }
static inline int ppl_version_minor(void) { return PPL_VERSION_MINOR; }
static inline int ppl_version_revision(void) { return PPL_VERSION_REVISION; }
static inline int ppl_version_beta(void) { return PPL_VERSION_BETA; }
HEADER
cat >"$work/ppl-config" <<'CONFIG'
#!/bin/sh
case "$*" in
  *--cppflags*) printf '%s\n' '-I../include' ;;
  *--ldflags*) printf '%s\n' '-L../include' ;;
  *--version*) cat ../include/version-string ;;
  *) exit 1 ;;
esac
CONFIG
chmod +x "$work/ppl-config"
cat >"$work/pairs" <<'PAIRS'
2.0pre1 2.0 no
2.0 2.0pre1 yes
2.0 2.0 yes
2.0pre1 2.0pre1 yes
2.0pre1 2.0pre2 no
2.0pre2 2.0pre1 yes
2.0pre2 2.0pre10 no
2.0pre10 2.0pre2 yes
2.0pre1 1.2 yes
1.2 2.0pre1 no
2.1pre1 2.0 yes
2.0 2.1pre1 no
2.0.1pre1 2.0 yes
2.0 2.0.1pre1 no
2.0.1 2.0.1pre2 yes
2.0.1pre2 2.0.1 no
2.0.1pre2 2.0.1pre10 no
2.0.1pre10 2.0.1pre2 yes
2.0.0 2.0 yes
2.0 2.0.0 yes
PAIRS
cat >"$work/run/configure.ac" <<'AUTOCONF'
AC_INIT([PPL version probe regression], [1])
AC_PROG_CC
AC_PROG_CXX
m4_include([ppl.m4])
m4_include([ppl_c.m4])
ppl_version_saved_CPPFLAGS=$CPPFLAGS
ppl_version_saved_LDFLAGS=$LDFLAGS
set_fixture_version () {
  ppl_fixture_version=$1
  ppl_fixture_base=${ppl_fixture_version%pre*}
  if test "$ppl_fixture_base" = "$ppl_fixture_version"; then
    ppl_fixture_beta=0
  else
    ppl_fixture_beta=${ppl_fixture_version##*pre}
  fi
  ppl_fixture_major=${ppl_fixture_base%%.*}
  ppl_fixture_rest=${ppl_fixture_base#*.}
  ppl_fixture_minor=${ppl_fixture_rest%%.*}
  case "$ppl_fixture_rest" in
    *.*) ppl_fixture_revision=${ppl_fixture_rest#*.} ;;
    *) ppl_fixture_revision=0 ;;
  esac
  cat >../include/fixture-version.h <<HEADER
#define PPL_VERSION "$ppl_fixture_version"
#define PPL_VERSION_MAJOR $ppl_fixture_major
#define PPL_VERSION_MINOR $ppl_fixture_minor
#define PPL_VERSION_REVISION $ppl_fixture_revision
#define PPL_VERSION_BETA $ppl_fixture_beta
HEADER
  printf '%s\n' "$ppl_fixture_version" >../include/version-string
}
AUTOCONF
for probe in AM_PATH_PPL AM_PATH_PPL_C; do
  case "$probe" in
    AM_PATH_PPL) interface=C++ ;;
    AM_PATH_PPL_C) interface=C ;;
  esac
  while read -r installed required expected; do
    printf 'set_fixture_version %s\n' "$installed" >>"$work/run/configure.ac"
    printf '%s([%s], [ppl_version_found=yes], [ppl_version_found=no])\n' \
      "$probe" "$required" >>"$work/run/configure.ac"
    cat >>"$work/run/configure.ac" <<'AUTOCONF'
AC_LANG_ASSERT([C])
AS_IF([test "x$CPPFLAGS" != "x$ppl_version_saved_CPPFLAGS" ||
       test "x$LDFLAGS" != "x$ppl_version_saved_LDFLAGS"],
  [AC_MSG_ERROR([version probe did not restore caller flags])])
AUTOCONF
    printf 'AS_IF([test "x$ppl_version_found" != "x%s"], [AC_MSG_ERROR([PPL %s version installed %s required %s: expected %s])])\n' \
      "$expected" "$interface" "$installed" "$required" "$expected" \
      >>"$work/run/configure.ac"
    printf 'AC_MSG_NOTICE([PASS: PPL %s version installed=%s required=%s found=%s])\n' \
      "$interface" "$installed" "$required" "$expected" >>"$work/run/configure.ac"
  done <"$work/pairs"
done
printf '%s\n' AC_OUTPUT >>"$work/run/configure.ac"
if ! (cd "$work/run" && autoconf >autoconf.log 2>&1 &&
      CONFIG_SITE=/dev/null PPL_CONFIG="$work/ppl-config" \
      ./configure --cache-file=/dev/null >configure.log 2>&1); then
  cat "$work/run/autoconf.log" >&2
  test ! -f "$work/run/configure.log" || cat "$work/run/configure.log" >&2
  exit 1
fi
$GREP 'PASS: PPL .* version' "$work/run/configure.log"

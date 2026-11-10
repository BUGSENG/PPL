#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
# Exercise both downstream fallbacks from C and C++ calling contexts.
set -eu
LC_ALL=C
export LC_ALL
: "${GREP:=grep}"
command -v autoconf >/dev/null 2>&1 || exit 77
: "${CC:?Configured C compiler is required}"
: "${CXX:?Configured C++ compiler is required}"
source_directory=$(cd "$srcdir" && pwd)
macro_directory=${PPL_AUTOCONF_TEST_MACRO_DIR:-$source_directory}
work=$(pwd)/ppl-fallbacks-$$
(umask 077 && mkdir "$work") || exit 1
cleanup () {
  if test "${PPL_AUTOCONF_TEST_KEEP-no}" = yes; then
    echo "PPL fallback evidence: $work"
  else
    rm -rf "$work"
  fi
}
trap cleanup 0
trap 'exit 1' 1 2 3 15
mkdir "$work/good" "$work/bad"
cat >"$work/good/ppl.hh" <<'HEADER'
#ifndef __cplusplus
#error The PPL C++ probe requires a C++ compiler.
#endif
namespace Parma_Polyhedra_Library {
inline int version_major() { return 2; }
inline int version_minor() { return 0; }
inline int version_revision() { return 0; }
inline int version_beta() { return 1; }
}
HEADER
cat >"$work/good/ppl_c.h" <<'HEADER'
#ifdef __cplusplus
#error The PPL C probe requires a C compiler.
#endif
static inline int ppl_version_major(void) { return 2; }
static inline int ppl_version_minor(void) { return 0; }
static inline int ppl_version_revision(void) { return 0; }
static inline int ppl_version_beta(void) { return 1; }
HEADER
for header in ppl.hh ppl_c.h; do
  printf '%s\n' '#error Deliberately unavailable PPL header.' >"$work/bad/$header"
done
cat >"$work/ppl-config" <<'CONFIG'
#!/bin/sh
case "$*" in
  *--cppflags*) printf '%s\n' "-I../$PPL_FALLBACK_TEST_HEADERS" ;;
  *--ldflags*) printf '%s\n' '-L../good' ;;
  *--version*) printf '%s\n' 2.0pre1 ;;
  *) exit 1 ;;
esac
CONFIG
chmod +x "$work/ppl-config"
for interface in c cxx; do
  case "$interface" in
    c) macro=ppl_c.m4; probe=AM_PATH_PPL_C ;;
    cxx) macro=ppl.m4; probe=AM_PATH_PPL ;;
  esac
  for caller in C C++; do
    for headers in good bad; do
      case_directory="$work/$interface-$caller-$headers"
      mkdir "$case_directory"
      cp "$macro_directory/$macro" "$case_directory/ppl-probe.m4"
      cat >"$case_directory/configure.ac" <<'AUTOCONF'
AC_INIT([PPL fallback regression], [1])
AC_PROG_CC
AC_PROG_CXX
AUTOCONF
      printf 'AC_LANG([%s])\n' "$caller" >>"$case_directory/configure.ac"
      cat >>"$case_directory/configure.ac" <<'AUTOCONF'
m4_include([ppl-probe.m4])
ppl_fallback_saved_CPPFLAGS=$CPPFLAGS
ppl_fallback_saved_LDFLAGS=$LDFLAGS
# Simulate failure before the initial probe can run or create conf.ppltest.
# Each fallback must still compile and link in its interface language.
m4_pushdef([AC_RUN_IFELSE], [$3])
PROBE([2.0pre1], [AC_MSG_ERROR([unexpected PPL probe success])], [
  AS_IF([test "x$CPPFLAGS" != "x$ppl_fallback_saved_CPPFLAGS" ||
         test "x$LDFLAGS" != "x$ppl_fallback_saved_LDFLAGS"],
    [AC_MSG_ERROR([PPL probe did not restore caller flags])])
AUTOCONF
      printf '  AC_LANG_ASSERT([%s])\n' "$caller" >>"$case_directory/configure.ac"
      cat >>"$case_directory/configure.ac" <<'AUTOCONF'
  AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[
#ifndef PPL_CALLER_FLAGS
#error The caller compilation flags were lost.
#endif
  ]], [[return 0;]])], [],
    [AC_MSG_ERROR([caller compilation after the PPL probe failed])])
])
m4_popdef([AC_RUN_IFELSE])
AC_OUTPUT
AUTOCONF
      sed "s/^PROBE(/$probe(/" "$case_directory/configure.ac" \
        >"$case_directory/configure.ac.new"
      mv "$case_directory/configure.ac.new" "$case_directory/configure.ac"
      if ! (cd "$case_directory" && autoconf >autoconf.log 2>&1 &&
            CONFIG_SITE=/dev/null PPL_CONFIG="$work/ppl-config" \
            PPL_FALLBACK_TEST_HEADERS="$headers" \
            CPPFLAGS="${CPPFLAGS-} -DPPL_CALLER_FLAGS=1" \
            ./configure --cache-file=/dev/null >configure.log 2>&1); then
        cat "$case_directory/autoconf.log" >&2
        test ! -f "$case_directory/configure.log" || cat "$case_directory/configure.log" >&2
        exit 1
      fi
      case "$headers" in
        good) expected='The test program compiled, but did not run.' ;;
        bad) expected='The test program failed to compile or link.' ;;
      esac
      if ! (set -f; $GREP -F "$expected" \
          "$case_directory/configure.log") >/dev/null; then
        cat "$case_directory/configure.log" >&2
        exit 1
      fi
      printf 'PASS: PPL fallback interface=%s caller=%s headers=%s\n' \
        "$interface" "$caller" "$headers"
    done
  done
done

#!/bin/sh
#/** @file
# @verifies PPL-SPEC-001701 Checks prefixed compilers and quoted flags in native probes.
# */
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
# Exercise prefix arguments and quoted metadata in native Autoconf probes.
# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
: "${FGREP:=$GREP -F}"
export GREP FGREP

set -eu
LC_ALL=C
export LC_ALL
command -v autoconf >/dev/null 2>&1 || exit 77
: "${CC:?Configured C compiler is required}"
: "${CXX:?Configured C++ compiler is required}"
source_directory=$(cd "$srcdir" && pwd)
macro_directory=${PPL_AUTOCONF_TEST_MACRO_DIR:-$source_directory}
work=$(pwd)/ppl-prefix-flags-$$
(umask 077 && mkdir "$work") || exit 1
cleanup () {
  if test "${PPL_AUTOCONF_TEST_KEEP-no}" = yes; then
    echo "PPL prefix and flag evidence: $work"
  else
    rm -rf "$work"
  fi
}
trap cleanup 0
trap 'exit 1' 1 2 3 15
mkdir "$work/include" "$work/lib" "$work/tool with spaces"
quoted_include="$work/include with spaces 'and' [brackets] \$literal"
quoted_lib="$work/lib with spaces 'and' [brackets] \$literal"
mkdir "$quoted_include" "$quoted_lib"
cp "$source_directory/../src/ppl-config-flags.hh" "$work/"
cat >"$work/ppl-config.cc" <<'SOURCE'
#include "ppl-config-flags.hh"
#include <cstdlib>
#include <fstream>
#include <iostream>
int main(int argc, char** argv) {
  const std::string prefix = std::getenv("PPL_PREFIX_TEST_PREFIX");
  const std::string exec_prefix = std::getenv("PPL_PREFIX_TEST_EXEC_PREFIX");
  unsigned prefix_count = 0;
  unsigned exec_count = 0;
  std::string query;
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (!prefix.empty() && arg == "--prefix=" + prefix) ++prefix_count;
    else if (!exec_prefix.empty() && arg == "--exec-prefix=" + exec_prefix) ++exec_count;
    else if (arg == "--interface=C") {}
    else if (arg == "--cppflags" || arg == "--ldflags" || arg == "--version") query = arg;
    else { std::cerr << "unexpected argument: " << arg << '\n'; return 2; }
  }
  if (prefix_count != unsigned(!prefix.empty())
      || exec_count != unsigned(!exec_prefix.empty())) return 2;
  std::vector<std::string> words;
  const char* receipt = nullptr;
  if (query == "--cppflags") {
    words.push_back("-I" + std::string(std::getenv("PPL_PREFIX_TEST_INCLUDE")));
    receipt = "expected-cppflags";
  } else if (query == "--ldflags") {
    const std::string lib = std::getenv("PPL_PREFIX_TEST_LIB");
    words = {"-L" + lib, lib + "/fixture.o"};
    receipt = "expected-ldflags";
  } else if (query == "--version") {
    std::cout << "2.0pre1\n";
    return 0;
  } else return 2;
  const std::string flags = PPL_Config::join_flags(words);
  std::ofstream(receipt) << flags << '\n';
  std::cout << flags << '\n';
}
SOURCE
cat >"$work/fixture.c" <<'SOURCE'
int ppl_prefix_fixture(void) { return 17; }
SOURCE
if ! (
  set -f
  $CXX ${CPPFLAGS-} ${CXXFLAGS-} "$work/ppl-config.cc" \
    ${LDFLAGS-} ${LIBS-} -o "$work/ppl-config" &&
  $CC ${CPPFLAGS-} ${CFLAGS-} -c "$work/fixture.c" -o "$work/lib/fixture.o"
) >"$work/build.log" 2>&1; then
  cat "$work/build.log" >&2
  exit 1
fi
cp "$work/ppl-config" "$work/tool with spaces/ppl-config"
cp "$work/lib/fixture.o" "$quoted_lib/fixture.o"
cat >"$work/include/ppl.hh" <<'HEADER'
#define PPL_VERSION "2.0pre1"
#define PPL_VERSION_MAJOR 2
#define PPL_VERSION_MINOR 0
#define PPL_VERSION_REVISION 0
#define PPL_VERSION_BETA 1
extern "C" int ppl_prefix_fixture(void);
namespace Parma_Polyhedra_Library {
inline const char* version() { return ppl_prefix_fixture() == 17 ? PPL_VERSION : "bad"; }
inline int version_major() { return ppl_prefix_fixture() == 17 ? 2 : 0; }
inline int version_minor() { return 0; }
inline int version_revision() { return 0; }
inline int version_beta() { return 1; }
}
HEADER
cat >"$work/include/ppl_c.h" <<'HEADER'
#define PPL_VERSION "2.0pre1"
#define PPL_VERSION_MAJOR 2
#define PPL_VERSION_MINOR 0
#define PPL_VERSION_REVISION 0
#define PPL_VERSION_BETA 1
int ppl_prefix_fixture(void);
static inline int ppl_version(const char** s) {
  *s = ppl_prefix_fixture() == 17 ? PPL_VERSION : "bad";
  return 0;
}
static inline int ppl_version_major(void) { return ppl_prefix_fixture() == 17 ? 2 : 0; }
static inline int ppl_version_minor(void) { return 0; }
static inline int ppl_version_revision(void) { return 0; }
static inline int ppl_version_beta(void) { return 1; }
HEADER
cp "$work/include/ppl.hh" "$work/include/ppl_c.h" "$quoted_include/"
run_case () {
  interface=$1 caller=$2 layout=$3 mode=$4
  prefix= exec_prefix= include="$work/include" lib="$work/lib"
  config="$work/ppl-config"
  case "$layout" in
    prefix|both|full) prefix="$work/prefix with spaces 'and' [brackets]" ;;
  esac
  case "$layout" in
    exec|both|full) exec_prefix="$work/exec prefix with spaces 'and' [brackets]" ;;
  esac
  case "$layout" in
    flags|full) include="$quoted_include"; lib="$quoted_lib" ;;
  esac
  case "$layout" in full) config="$work/tool with spaces/ppl-config" ;; esac
  directory="$work/$interface-$caller-$layout-$mode"
  mkdir "$directory"
  cp "$macro_directory/ppl.m4" "$macro_directory/ppl_c.m4" "$directory/"
  cat >"$directory/configure.ac" <<'AUTOCONF'
AC_INIT([PPL prefix and flag regression], [1])
AC_PROG_CC
AC_PROG_CXX
m4_include([ppl.m4])
m4_include([ppl_c.m4])
AUTOCONF
  printf 'AC_LANG([%s])\n' "$caller" >>"$directory/configure.ac"
  cat >>"$directory/configure.ac" <<'AUTOCONF'
ppl_prefix_saved_CPPFLAGS=$CPPFLAGS
ppl_prefix_saved_LDFLAGS=$LDFLAGS
ppl_prefix_saved_compile=$ac_compile
ppl_prefix_saved_link=$ac_link
AUTOCONF
  if test "$mode" = fallback; then
    printf '%s\n' 'm4_pushdef([AC_RUN_IFELSE], [$3])' >>"$directory/configure.ac"
    expected=no
  else
    expected=yes
  fi
  case "$interface" in
    c) probes=AM_PATH_PPL_C ;;
    cxx) probes=AM_PATH_PPL ;;
    both) probes='AM_PATH_PPL AM_PATH_PPL_C' ;;
  esac
  for probe in $probes; do
    printf '%s([2.0pre1], [ppl_prefix_found=yes], [ppl_prefix_found=no])\n' \
      "$probe" >>"$directory/configure.ac"
    printf 'AS_IF([test "x$ppl_prefix_found" != "x%s"], [AC_MSG_ERROR([prefix/flag probe gave the wrong result])])\n' \
      "$expected" >>"$directory/configure.ac"
  done
  if test "$mode" = fallback; then
    printf '%s\n' 'm4_popdef([AC_RUN_IFELSE])' >>"$directory/configure.ac"
  fi
  printf 'AC_LANG_ASSERT([%s])\n' "$caller" >>"$directory/configure.ac"
  cat >>"$directory/configure.ac" <<'AUTOCONF'
AS_IF([test "x$CPPFLAGS" != "x$ppl_prefix_saved_CPPFLAGS" ||
       test "x$LDFLAGS" != "x$ppl_prefix_saved_LDFLAGS" ||
       test "x$ac_compile" != "x$ppl_prefix_saved_compile" ||
       test "x$ac_link" != "x$ppl_prefix_saved_link"],
  [AC_MSG_ERROR([prefix/flag probe did not restore caller state])])
if command -v ppl_config_query >/dev/null 2>&1; then
  ppl_prefix_saved_argc=[$]#
  printf '%s\n' "[$]@" >arguments-before
  ppl_config_query --version >query-version
  printf '%s\n' "[$]@" >arguments-after
  cmp arguments-before arguments-after || AC_MSG_ERROR([helper changed caller arguments])
  AS_IF([test "[$]#" != "$ppl_prefix_saved_argc"],
    [AC_MSG_ERROR([helper changed the caller argument count])])
fi
printf '%s\n' "$PPL_CPPFLAGS" >actual-cppflags
printf '%s\n' "$PPL_LDFLAGS" >actual-ldflags
AC_COMPILE_IFELSE([AC_LANG_PROGRAM([], [[return 0;]])], [],
  [AC_MSG_ERROR([caller compilation after the probe failed])])
AC_OUTPUT
AUTOCONF
  set -- --cache-file=/dev/null
  test -z "$prefix" || set -- "$@" "--with-ppl-prefix=$prefix"
  test -z "$exec_prefix" || set -- "$@" "--with-ppl-exec-prefix=$exec_prefix"
  if ! (
    cd "$directory"
    autoconf >autoconf.log 2>&1 &&
    CONFIG_SITE=/dev/null PPL_CONFIG="$config" \
      PPL_PREFIX_TEST_PREFIX="$prefix" PPL_PREFIX_TEST_EXEC_PREFIX="$exec_prefix" \
      PPL_PREFIX_TEST_INCLUDE="$include" PPL_PREFIX_TEST_LIB="$lib" \
      ./configure "$@" >configure.log 2>&1
  ); then
    cat "$directory/autoconf.log" "$directory/configure.log" >&2
    exit 1
  fi
  if test "$expected" = yes; then
    cmp "$directory/expected-cppflags" "$directory/actual-cppflags"
    cmp "$directory/expected-ldflags" "$directory/actual-ldflags"
  else
    $FGREP 'The test program compiled, but did not run.' \
      "$directory/configure.log" >/dev/null
  fi
  printf 'PASS: PPL prefix/flags interface=%s caller=%s layout=%s mode=%s\n' \
    "$interface" "$caller" "$layout" "$mode"
}
for interface in c cxx; do
  for layout in ordinary prefix exec both flags full; do
    run_case "$interface" C "$layout" native
  done
  for caller in C C++; do
    run_case "$interface" "$caller" full fallback
  done
done
run_case both C++ full native

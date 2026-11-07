#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
# Exercise the real GMP macro in an isolated Autoconf driver.  The unsafe
# header case is fault injection; real system-prefix checks run separately.
set -eu
LC_ALL=C
export LC_ALL
# This override is an executable path, not a shell command.  AUTOCONF also
# permits a verified provider selected by the build environment.
autoconf_program=${PPL_GMP_TEST_AUTOCONF:-${AUTOCONF:-autoconf}}
if ! command -v "$autoconf_program" >/dev/null 2>&1; then
  echo "GMP include regression: Autoconf is unavailable: $autoconf_program"
  exit 77
fi
: "${SED:=sed}"
: "${GREP:=grep}"
export GREP
: "${CC:?Configured C compiler is required}"
: "${CXX:?Configured C++ compiler is required}"
: "${GMP_TEST_CPPFLAGS:=}"
: "${GMP_TEST_LIBS:=}"
: "${GMP_TEST_LIBTOOL:=}"
: "${CPPFLAGS:=}"
: "${CFLAGS:=}"
: "${CXXFLAGS:=}"
: "${LDFLAGS:=}"
: "${LIBS:=}"
source_directory=$(cd "$srcdir" && pwd)
macro=${PPL_GMP_TEST_MACRO:-$source_directory/ac_check_gmp.m4}
work=$(pwd)/gmp-include-$$
(umask 077 && mkdir "$work") || exit 1
cleanup () {
  if test "${PPL_GMP_TEST_KEEP-no}" = yes; then
    echo "GMP include regression evidence: $work"
  else
    rm -rf "$work"
  fi
}
trap cleanup 0
trap 'exit 1' 1 2 3 15
fail () {
  echo "GMP include regression: $*" >&2
  if test -n "${case_directory-}" && test -r "$case_directory/configure.log"; then
    cat "$case_directory/configure.log" >&2
    if test -r "$case_directory/config.log"; then
      cat "$case_directory/config.log" >&2
    fi
  fi
  exit 1
}

# Configure tool variables may contain a command and arguments.
configured_sed () {
  (set -f; $SED "$@") || fail 'the configured sed command failed'
}
grep_fixed () {
  gmp_grep_status=0
  (set -f; $GREP -F "$@") || gmp_grep_status=$?
  case $gmp_grep_status in
    0|1) return "$gmp_grep_status" ;;
    *) echo "GMP include regression: configured grep failed ($gmp_grep_status)" >&2
       exit "$gmp_grep_status" ;;
  esac
}

# A generator that reports fatal configure errors as success invalidates
# every positive and negative case below.  Check its generated exit handling
# independently of compilers, GMP and the PPL macro.
mkdir "$work/autoconf-sanity"
cat >"$work/autoconf-sanity/configure.ac" <<'EOF_SANITY'
AC_INIT([PPL GMP Autoconf exit regression], [1])
AC_MSG_ERROR([PPL_GMP_TEST_EXPECTED_AUTOCONF_REJECTION])
AC_OUTPUT
EOF_SANITY
"$autoconf_program" --version >"$work/autoconf-version.log" 2>&1 \
  || fail 'cannot identify the selected Autoconf'
(cd "$work/autoconf-sanity" && "$autoconf_program" >autoconf.log 2>&1) \
  || fail 'cannot generate the Autoconf exit-status control'
test -s "$work/autoconf-sanity/configure" \
  || fail 'Autoconf did not generate its exit-status control'
(cd "$work/autoconf-sanity" && CONFIG_SITE=/dev/null ./configure \
  >configure.log 2>&1) && sanity_status=0 || sanity_status=$?
printf '%s\n' "$sanity_status" >"$work/autoconf-sanity/exit-status"
if test "$sanity_status" -ne 1; then
  cat "$work/autoconf-sanity/configure.log" >&2
  fail "selected Autoconf does not preserve fatal configure status (expected 1, got $sanity_status)"
fi
grep_fixed 'PPL_GMP_TEST_EXPECTED_AUTOCONF_REJECTION' \
  "$work/autoconf-sanity/configure.log" >/dev/null \
  || fail 'the Autoconf exit-status control did not exercise its rejection'
echo "GMP include regression Autoconf: $autoconf_program"

cp "$macro" "$work/ac_check_gmp.m4"

# Discover and copy the actual configured headers, without assuming /usr,
# Homebrew, a particular multiarch layout, or a GMP installation version.
printf '%s\n' '#include <gmpxx.h>' >"$work/headers.cc"
(
  # Compiler/flag variables follow configure's command-plus-arguments rules.
  set -f
  $CXX $CPPFLAGS $GMP_TEST_CPPFLAGS $CXXFLAGS -E "$work/headers.cc"
) >"$work/headers.preprocessed" 2>"$work/headers.log" \
  || fail 'cannot preprocess the configured GMP headers'
configured_sed -n 's/^#[[:space:]]*[0-9][0-9]*[[:space:]]*"\([^"]*\/gmp\.h\)".*/\1/p' \
  "$work/headers.preprocessed" >"$work/gmp-header-paths"
gmp_header=$(configured_sed -n '1p' "$work/gmp-header-paths")
configured_sed -n 's/^#[[:space:]]*[0-9][0-9]*[[:space:]]*"\([^"]*\/gmpxx\.h\)".*/\1/p' \
  "$work/headers.preprocessed" >"$work/gmpxx-header-paths"
gmpxx_header=$(configured_sed -n '1p' "$work/gmpxx-header-paths")
test -r "$gmp_header" && test -r "$gmpxx_header" \
  || fail 'cannot locate the real GMP headers in preprocessor line markers'
gmp_header=$(cd "$(dirname "$gmp_header")" && pwd)/$(basename "$gmp_header")
for prefix in safe unsafe; do
  mkdir "$work/$prefix" "$work/$prefix/include" "$work/$prefix/lib"
  cp "$gmp_header" "$work/$prefix/include/gmp.h"
  cp "$gmpxx_header" "$work/$prefix/include/gmpxx.h"
done
cat >"$work/unsafe/include/cstdlib" <<'EOF_HEADER'
#ifndef PPL_GMP_TEST_CSTDLIB_WRAPPER
#define PPL_GMP_TEST_CSTDLIB_WRAPPER
#ifdef PPL_GMP_TEST_UNSAFE_ISYSTEM
#error PPL_GMP_TEST selected -isystem header fault
#else
#include_next <cstdlib>
#endif
#endif
EOF_HEADER
{
  printf '#include "%s"\n' "$gmp_header"
  printf '%s\n' '#undef __GNU_MP_VERSION' '#define __GNU_MP_VERSION 5'
} >"$work/old-version.h"

# Target conftests need the selected GMP runtime path. Compiler helpers can
# have a different ABI (for example, AIX 32-bit cc1 with a 64-bit target).
# Preserve the caller's exact unset/empty/set LIBPATH for compiler children.
PPL_GMP_TEST_RUNTIME_SYSTEM=$(uname -s)
PPL_GMP_TEST_COMPILER_LIBPATH_SET=${LIBPATH+set}
PPL_GMP_TEST_COMPILER_LIBPATH=${LIBPATH-}
export PPL_GMP_TEST_RUNTIME_SYSTEM PPL_GMP_TEST_COMPILER_LIBPATH_SET
export PPL_GMP_TEST_COMPILER_LIBPATH
REAL_GMP_TEST_CC=$CC
REAL_GMP_TEST_CXX=$CXX
PPL_GMP_TEST_UNSAFE_INCLUDE=$work/unsafe/include
PPL_GMP_TEST_OLD_HEADER=$work/old-version.h
export REAL_GMP_TEST_CC REAL_GMP_TEST_CXX GMP_TEST_LIBTOOL
export PPL_GMP_TEST_UNSAFE_INCLUDE PPL_GMP_TEST_OLD_HEADER
cat >"$work/compiler" <<'EOF_COMPILER'
#!/bin/sh
set -eu
set -f
if test "$PPL_GMP_TEST_RUNTIME_SYSTEM" = AIX; then
  case $PPL_GMP_TEST_COMPILER_LIBPATH_SET in
    set)
      LIBPATH=$PPL_GMP_TEST_COMPILER_LIBPATH
      export LIBPATH ;;
    '') unset LIBPATH ;;
    *) echo 'Invalid original compiler LIBPATH state' >&2; exit 1 ;;
  esac
fi
grep_fixed () {
  gmp_grep_status=0
  $GREP -F "$@" || gmp_grep_status=$?
  case $gmp_grep_status in
    0|1) return "$gmp_grep_status" ;;
    *) echo "GMP include regression compiler: configured grep failed ($gmp_grep_status)" >&2
       exit "$gmp_grep_status" ;;
  esac
}
case $0 in *cxx) real=$REAL_GMP_TEST_CXX ;; *) real=$REAL_GMP_TEST_CC ;; esac
link=yes
unsafe=no
previous=
stream_probe=no
for argument do
  case $argument in -c|-E|-S) link=no ;; esac
  if test "$previous" = -isystem && test "$argument" = "$PPL_GMP_TEST_UNSAFE_INCLUDE"; then
    unsafe=yes
  fi
  if test "$argument" = "-isystem$PPL_GMP_TEST_UNSAFE_INCLUDE"; then
    unsafe=yes
  fi
  case $argument in
    *.cpp|*.cc|*.cxx)
      if test -r "$argument" && grep_fixed 'input >> integer >> rational' "$argument" >/dev/null; then
        stream_probe=yes
      fi ;;
  esac
  previous=$argument
done
if test "${PPL_GMP_TEST_INJECT-no}" = yes && test "$unsafe" = yes; then
  # A real header compilation fails, rather than faking the compiler status.
  # Force inclusion so this also catches an old macro without the new probe.
  set -- "$@" -DPPL_GMP_TEST_UNSAFE_ISYSTEM \
    -include "$PPL_GMP_TEST_UNSAFE_INCLUDE/cstdlib"
  printf '%s\n' unsafe-isystem-header >>"$PPL_GMP_TEST_EVENTS"
fi
if test "${PPL_GMP_TEST_OLD_VERSION-no}" = yes; then
  set -- "$@" -include "$PPL_GMP_TEST_OLD_HEADER"
fi
if test "${PPL_GMP_TEST_MISSING_STREAMS-no}" = yes \
   && test "$link" = yes && test "$stream_probe" = yes; then
  # Keep the real source and compiler.  Removing libgmpxx from just the
  # required stream-link probe produces genuine unresolved stream symbols.
  count=$#
  while test "$count" -gt 0; do
    argument=$1
    shift
    case $argument in
      -lgmpxx|*/libgmpxx.la|*/libgmpxx.a|*/libgmpxx.so*|*/libgmpxx.dylib) ;;
      *) set -- "$@" "$argument" ;;
    esac
    count=$((count - 1))
  done
  printf '%s\n' missing-real-gmpxx-stream-link >>"$PPL_GMP_TEST_EVENTS"
fi
needs_libtool=no
for argument do
  case $argument in *.la) needs_libtool=yes ;; esac
done
if test "$link" = yes && test "$needs_libtool" = yes; then
  test -r "$GMP_TEST_LIBTOOL" || {
    echo 'An existing configured libtool is required for noninstalled GMP .la files.' >&2
    exit 1
  }
  exec "$GMP_TEST_LIBTOOL" --tag=CXX --mode=link $real "$@"
fi
exec $real "$@"
EOF_COMPILER
cp "$work/compiler" "$work/cc"
cp "$work/compiler" "$work/cxx"
chmod +x "$work/cc" "$work/cxx"
cat >"$work/configure.ac" <<'EOF_AC'
AC_INIT([PPL GMP include selection regression], [1])
AC_PREREQ([2.69])
AC_CONFIG_SRCDIR([ac_check_gmp.m4])
AC_PROG_CC
AC_PROG_CXX
# Prime the C++ link helper outside the cross-only branch of AC_RUN_IFELSE.
# The full PPL configure already performs C++ link probes before AC_CHECK_GMP.
AC_LANG_PUSH([C++])
AC_LINK_IFELSE([AC_LANG_PROGRAM([], [])], [],
  [AC_MSG_ERROR([the configured C++ compiler cannot link])])
AC_LANG_POP([C++])
m4_include([ac_check_gmp.m4])
GMP_TEST_ORIGINAL_CPPFLAGS=$CPPFLAGS
GMP_TEST_ORIGINAL_LIBS=$LIBS
coefficient_kind=unbounded
AC_CHECK_GMP
AS_IF([test x"$have_gmp" != xyes],
  [AC_MSG_ERROR([Cannot find GMP version 6.3.0 or higher.])])
GMP_TEST_SELECTED=$gmp_include_options
GMP_TEST_ISYSTEM=$ppl_cv_c_cxx_isystem
AC_SUBST([GMP_TEST_SELECTED])
AC_SUBST([GMP_TEST_ISYSTEM])
AC_SUBST([GMP_TEST_ORIGINAL_CPPFLAGS])
AC_SUBST([GMP_TEST_ORIGINAL_LIBS])
AC_CONFIG_FILES([result])
AC_OUTPUT
EOF_AC
cat >"$work/result.in" <<'EOF_RESULT'
includes=@GMP_TEST_SELECTED@
isystem=@GMP_TEST_ISYSTEM@
cppflags_before=@GMP_TEST_ORIGINAL_CPPFLAGS@
cppflags_after=@CPPFLAGS@
libs_before=@GMP_TEST_ORIGINAL_LIBS@
libs_after=@LIBS@
EOF_RESULT
(cd "$work" && "$autoconf_program" >autoconf.log 2>&1) \
  || fail 'cannot generate the isolated configure driver'

# AC_PROG_CC also links with the configured GMP libraries in this fixture.
# Its native conftests have no Libtool executable wrapper to supply their
# runtime lookup.  Use only directories from the configured library flags,
# and extend the loader environment solely inside each private configure.
gmp_runtime_paths=
append_runtime_directory () {
  test -d "$1" || return 0
  case :$gmp_runtime_paths: in
    *:"$1":*) ;;
    *) gmp_runtime_paths=${gmp_runtime_paths:+$gmp_runtime_paths:}$1 ;;
  esac
}
case $- in
  *f*) gmp_restore_globbing=no ;;
  *) gmp_restore_globbing=yes; set -f ;;
esac
gmp_library_directory_next=no
for gmp_library_argument in $GMP_TEST_LIBS; do
  if test "$gmp_library_directory_next" = yes; then
    append_runtime_directory "$gmp_library_argument"
    gmp_library_directory_next=no
    continue
  fi
  case $gmp_library_argument in
    -L) gmp_library_directory_next=yes ;;
    -L*) append_runtime_directory "${gmp_library_argument#-L}" ;;
    *.la)
      gmp_la_directory=$(dirname "$gmp_library_argument")
      append_runtime_directory "$gmp_la_directory/.libs"
      append_runtime_directory "$gmp_la_directory" ;;
  esac
done
if test "$gmp_restore_globbing" = yes; then
  set +f
fi
test "$gmp_library_directory_next" = no \
  || fail 'configured GMP library flags end with a bare -L'
gmp_runtime_system=$PPL_GMP_TEST_RUNTIME_SYSTEM

base_cppflags="$CPPFLAGS${GMP_TEST_CPPFLAGS:+ $GMP_TEST_CPPFLAGS}"
base_libs="$LIBS${GMP_TEST_LIBS:+ $GMP_TEST_LIBS}"
run () {
  name=$1
  expected=$2
  inject=$3
  old_version=$4
  missing_streams=$5
  cache=$6
  shift 6
  case_directory=$work/$name
  mkdir "$case_directory"
  (
    cd "$case_directory"
    unset ppl_cv_c_cxx_isystem
    if test -n "$gmp_runtime_paths"; then
      case $gmp_runtime_system in
        AIX)
          LIBPATH=$gmp_runtime_paths${LIBPATH:+:$LIBPATH}
          export LIBPATH ;;
        Darwin)
          DYLD_LIBRARY_PATH=$gmp_runtime_paths${DYLD_LIBRARY_PATH:+:$DYLD_LIBRARY_PATH}
          export DYLD_LIBRARY_PATH ;;
        *)
          LD_LIBRARY_PATH=$gmp_runtime_paths${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
          export LD_LIBRARY_PATH ;;
      esac
    fi
    if test "$cache" != auto; then
      ppl_cv_c_cxx_isystem=$cache
      export ppl_cv_c_cxx_isystem
    fi
    CC="$work/cc" CXX="$work/cxx" \
      CPPFLAGS="$base_cppflags" LIBS="$base_libs" \
      CFLAGS="$CFLAGS" CXXFLAGS="$CXXFLAGS" LDFLAGS="$LDFLAGS" \
      PPL_GMP_TEST_INJECT="$inject" PPL_GMP_TEST_OLD_VERSION="$old_version" \
      PPL_GMP_TEST_MISSING_STREAMS="$missing_streams" \
      PPL_GMP_TEST_EVENTS="$case_directory/events" \
      CONFIG_SITE=/dev/null "$work/configure" "$@" >configure.log 2>&1
  ) && status=0 || status=$?
  printf '%s\n' "$status" >"$case_directory/exit-status"
  printf 'GMP include regression case %s: exit %s (expected %s)\n' \
    "$name" "$status" "$expected"
  test "$status" -eq "$expected" || fail "$name expected status $expected, got $status"
  if test "$expected" -eq 0; then
    test -s "$case_directory/result" \
      || fail "$name returned success without generating its result"
    before=$(configured_sed -n 's/^cppflags_before=//p' "$case_directory/result")
    after=$(configured_sed -n 's/^cppflags_after=//p' "$case_directory/result")
    test "$before" = "$after" || fail "$name changed CPPFLAGS"
    before=$(configured_sed -n 's/^libs_before=//p' "$case_directory/result")
    after=$(configured_sed -n 's/^libs_after=//p' "$case_directory/result")
    test "$before" = "$after" || fail "$name changed LIBS"
    grep_fixed 'checking for the GMP library version 6.3.0 or above... yes' \
      "$case_directory/configure.log" >/dev/null || fail "$name did not pass the real GMP version check"
    grep_fixed 'checking whether the GMP C++ interface is link-compatible... yes' \
      "$case_directory/configure.log" >/dev/null || fail "$name did not pass the real GMP stream check"
    grep_fixed 'checking whether GMP has been compiled with support for exceptions...' \
      "$case_directory/configure.log" >/dev/null || fail "$name skipped the real exception probe"
  fi
}
selected () {
  value=$(configured_sed -n 's/^includes=//p' "$case_directory/result")
  test "$value" = "$1" || fail "$(basename "$case_directory") selected '$value', expected '$1'"
}
cache_is () {
  grep_fixed "isystem=$1" "$case_directory/result" >/dev/null \
    || fail "$(basename "$case_directory") changed generic -isystem support"
}

run no-selected-path 0 no no no auto
selected ''
generic_support=$(configured_sed -n 's/^isystem=//p' "$case_directory/result")
case $generic_support in
  yes) private_flag='-isystem ' ;;
  no)
    private_flag=-I
    # Such compilers need not implement the GNU include_next extension.
    # Keep all ordinary/version/ABI cases; only the injected header is unused.
    rm "$work/unsafe/include/cstdlib" ;;
  *) fail 'unknown compiler support result' ;;
esac
run private-prefix 0 no no no auto --with-gmp="$work/safe"
selected "${private_flag}$work/safe/include"
cache_is "$generic_support"

run unsafe-prefix 0 yes no no auto --with-gmp="$work/unsafe"
selected "-I$work/unsafe/include"
cache_is "$generic_support"
if test "$generic_support" = yes; then
  grep_fixed 'unsafe-isystem-header' "$case_directory/events" >/dev/null \
    || fail 'unsafe prefix did not exercise the injected header failure'
  grep_fixed 'PPL_GMP_TEST selected -isystem header fault' "$case_directory/config.log" >/dev/null \
    || fail 'unsafe prefix did not cause an actual compiler header error'
else
  echo 'Compiler has no -isystem support; selected -I path tested without injection.'
fi

run final-include-unsafe 0 yes no no auto \
  --with-gmp="$work/safe" --with-gmp-include="$work/unsafe/include"
selected "-I$work/unsafe/include"
cache_is "$generic_support"
run final-include-safe 0 yes no no auto \
  --with-gmp="$work/unsafe" --with-gmp-include="$work/safe/include"
selected "${private_flag}$work/safe/include"
cache_is "$generic_support"
test ! -s "$case_directory/events" || fail 'overridden unsafe prefix was still probed'

run unsupported-system-flag 0 yes no no no --with-gmp="$work/unsafe"
selected "-I$work/unsafe/include"
cache_is no
test ! -s "$case_directory/events" || fail 'unsupported -isystem was still used'

run old-gmp-version 1 no yes no auto --with-gmp="$work/safe"
grep_fixed 'GMP version 6.3.0 or higher is required' "$case_directory/config.log" >/dev/null \
  || fail 'the real version guard did not reject the old-version header control'
grep_fixed 'Cannot find GMP version 6.3.0 or higher.' "$case_directory/configure.log" >/dev/null \
  || fail 'the old-version control was not rejected through the real GMP result'

run missing-stream-abi 1 no no yes auto --with-gmp="$work/safe"
grep_fixed 'checking for the GMP library version 6.3.0 or above... yes' \
  "$case_directory/configure.log" >/dev/null || fail 'stream control failed before the real version check'
grep_fixed 'missing-real-gmpxx-stream-link' "$case_directory/events" >/dev/null \
  || fail 'the real stream-link probe was not exercised'
grep_fixed 'Cannot link GMP C++ stream operations' "$case_directory/configure.log" >/dev/null \
  || fail 'the real stream compatibility guard did not reject missing libgmpxx'
echo 'GMP include selection, flag restoration, version and stream guards passed (8 cases).'

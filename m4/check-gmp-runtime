#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
# Exercise the real GMP macro and its exported flags with an installed DSO
# whose SONAME is absent from the system loader's search path.
set -eu
LC_ALL=C
export LC_ALL
case $(uname -s) in
  Linux) ;;
  *) echo 'GMP runtime regression requires an ELF/Linux loader'; exit 77 ;;
esac
autoconf_program=${PPL_GMP_TEST_AUTOCONF:-${AUTOCONF:-autoconf}}
command -v "$autoconf_program" >/dev/null 2>&1 || exit 77
: "${CC:?Configured C compiler is required}"
: "${CXX:?Configured C++ compiler is required}"
: "${CPPFLAGS:=}"
: "${CFLAGS:=}"
: "${CXXFLAGS:=}"
: "${LDFLAGS:=}"
: "${LIBS:=}"
: "${GMP_TEST_CPPFLAGS:=}"
: "${GMP_TEST_LIBS:=}"
source_directory=$(cd "$srcdir" && pwd)
macro=${PPL_GMP_TEST_MACRO:-$source_directory/ac_check_gmp.m4}
work=$(pwd)/gmp-runtime-$$
(umask 077 && mkdir "$work") || exit 1
cleanup () {
  if test "${PPL_GMP_TEST_KEEP-no}" = yes; then
    echo "GMP runtime regression evidence: $work"
  else
    rm -rf "$work"
  fi
}
trap cleanup 0
trap 'exit 1' 1 2 3 15
fail () {
  echo "GMP runtime regression: $*" >&2
  echo "See $work for configure and linker logs." >&2
  PPL_GMP_TEST_KEEP=yes
  exit 1
}
mkdir "$work/aux" "$work/prefix" "$work/prefix/include" \
  "$work/prefix/lib" "$work/override" "$work/fixture-build"
for file in config.guess config.sub ltmain.sh; do
  cp "$source_directory/../$file" "$work/aux/"
done
for file in libtool.m4 ltoptions.m4 ltsugar.m4 ltversion.m4 lt~obsolete.m4 \
  ac_use_libtool.m4; do
  cp "$source_directory/$file" "$work/"
done
cp "$macro" "$work/ac_check_gmp.m4"
cat >"$work/configure.ac" <<'EOF_AC'
AC_INIT([PPL GMP runtime regression], [1])
AC_CONFIG_AUX_DIR([aux])
AC_PROG_CC
AC_PROG_CXX
m4_include([libtool.m4])
m4_include([ltoptions.m4])
m4_include([ltsugar.m4])
m4_include([ltversion.m4])
m4_include([lt~obsolete.m4])
m4_include([ac_use_libtool.m4])
m4_include([ac_check_gmp.m4])
LT_INIT([disable-static])
AC_USE_LIBTOOL
coefficient_kind=unbounded
AC_CHECK_GMP
AS_IF([test x"$have_gmp" != xyes], [AC_MSG_ERROR([GMP check failed])])
AC_SUBST([gmp_library_options])
AC_CONFIG_FILES([flags])
AC_OUTPUT
EOF_AC
printf '%s\n' '@gmp_library_options@' >"$work/flags.in"
(cd "$work" && "$autoconf_program" >autoconf.log 2>&1) \
  || fail 'cannot generate configure'

# Do not supply a loader environment to the configure probes or witnesses.
# The real GMP flags come from this build's configuration; the test's
# additional private library must be found using the macro's selected path.
unset LD_LIBRARY_PATH LD_RUN_PATH
base_cppflags="$CPPFLAGS${GMP_TEST_CPPFLAGS:+ $GMP_TEST_CPPFLAGS}"
base_libs="$LIBS${GMP_TEST_LIBS:+ $GMP_TEST_LIBS}"
configure_case () {
  case_name=$1
  shift
  case_directory=$work/case-$case_name
  mkdir "$case_directory"
  (cd "$case_directory" && CONFIG_SITE=/dev/null \
    CPPFLAGS="$base_cppflags" LIBS="$base_libs" \
    "$work/configure" "$@" >configure.log 2>&1) \
    || fail "$case_name configure failed"
}
configure_case default
fixture_libtool=$case_directory/libtool
for fixture in prefix/lib override; do
  case $fixture in prefix/lib) value=17 ;; override) value=29 ;; esac
  printf 'int ppl_gmp_runtime_fixture(void) { return %s; }\n' "$value" \
    >"$work/fixture-build/fixture.c"
  (
    cd "$work/fixture-build"
    set -f
    "$fixture_libtool" --mode=compile --tag=CC $CC $CPPFLAGS $CFLAGS \
      -c fixture.c -o fixture.lo || exit 1
    "$fixture_libtool" --mode=link --tag=CC $CC $CFLAGS $LDFLAGS \
      -o libppl_gmp_runtime_fixture.la fixture.lo \
      -rpath "$work/$fixture" -version-info 0:0:0 || exit 1
    "$fixture_libtool" --mode=install cp libppl_gmp_runtime_fixture.la \
      "$work/$fixture/libppl_gmp_runtime_fixture.la" || exit 1
  ) >"$work/fixture-build/$value.log" 2>&1 \
    || fail 'cannot build and install the private shared-library fixture'
  test -f "$work/$fixture/libppl_gmp_runtime_fixture.so" \
    || { echo 'Libtool cannot build the required shared fixture'; exit 77; }
done
cat >"$work/probe.cc" <<'EOF_PROBE'
extern "C" int ppl_gmp_runtime_fixture(void);
int main() { return ppl_gmp_runtime_fixture() == EXPECTED_VALUE ? 0 : 1; }
EOF_PROBE
(
  set -f
  $CXX $CPPFLAGS $CXXFLAGS -DEXPECTED_VALUE=17 "$work/probe.cc" \
    $LDFLAGS -L"$work/prefix/lib" -lppl_gmp_runtime_fixture -o "$work/control"
) >"$work/control-link.log" 2>&1 || fail 'cannot link the -L-only control'
if "$work/control" >"$work/control-run.log" 2>&1; then
  fail 'the -L-only control unexpectedly found the private runtime library'
fi

check_programs () {
  expected=$1
  selected_flags=$(cat "$case_directory/flags")
  (
    set -f
    # Test both Libtool and ordinary compiler consumers of extra_libraries.
    for mode in native libtool; do
      if test "$mode" = libtool; then
        set -- "$case_directory/libtool" --mode=link --tag=CXX
      else
        set --
      fi
      "$@" $CXX $CPPFLAGS $CXXFLAGS -DEXPECTED_VALUE="$expected" \
        "$work/probe.cc" $LDFLAGS $selected_flags \
        -lppl_gmp_runtime_fixture $base_libs -o "$case_directory/$mode" || exit 1
      "$case_directory/$mode" || exit 1
    done
  ) >"$case_directory/programs.log" 2>&1 \
    || fail "$(basename "$case_directory") failed to load the selected library"
  echo "GMP runtime regression $(basename "$case_directory"): passed"
}
configure_case prefix --with-gmp="$work/prefix"
check_programs 17
configure_case lib --with-gmp-lib="$work/override"
check_programs 29
configure_case override --with-gmp="$work/prefix" --with-gmp-lib="$work/override"
check_programs 29
configure_case relative --with-gmp-lib=../prefix/lib
check_programs 17
echo 'GMP runtime paths passed for native and Libtool consumers (4 cases).'

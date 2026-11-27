#!/bin/sh
#/** @file
# @verifies PPL-SPEC-001703 Compiles and loads clients using only installed artifacts.
# */
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

# Exercise only installed files, from a private client working directory.
# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu
work=$(pwd)/installed-consumers-$$
mkdir "$work"
finish() {
  status=$?
  trap - 0
  if test "$status" -eq 0; then rm -rf "$work"
  else
    echo "Installed consumer failed; evidence in $work" >&2
    test ! -f "$work/prolog.out" || cat "$work/prolog.out" >&2
  fi
  exit "$status"
}
trap finish 0
trap 'exit 1' 1 2 3 15
cd "$work"
installed_library() {
  for suffix in a so dylib sl dll.a lib; do
    test ! -f "$PPL_INSTALLED_LIBDIR/lib$1.$suffix" || return 0
  done
  echo "Missing installed lib$1 in $PPL_INSTALLED_LIBDIR" >&2
  return 1
}
if test "$PPL_INSTALLED_CXX" = yes; then
  test -f "$PPL_INSTALLED_INCLUDEDIR/ppl.hh"
  installed_library ppl
fi
for interface in "$@"; do
  if test "$interface" = c; then
    test -f "$PPL_INSTALLED_INCLUDEDIR/ppl_c.h"
    installed_library ppl_c
    installed_library ppl
  fi
done
ppl_original_ld_path=${LD_LIBRARY_PATH-}
ppl_original_dyld_path=${DYLD_LIBRARY_PATH-}
ppl_original_libpath=${LIBPATH-}
ppl_original_shlib_path=${SHLIB_PATH-}
export LD_LIBRARY_PATH="$PPL_INSTALLED_LIBDIR:$PPL_INSTALLED_PKGLIBDIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export DYLD_LIBRARY_PATH="$PPL_INSTALLED_LIBDIR:$PPL_INSTALLED_PKGLIBDIR${DYLD_LIBRARY_PATH:+:$DYLD_LIBRARY_PATH}"
export LIBPATH="$PPL_INSTALLED_LIBDIR:$PPL_INSTALLED_PKGLIBDIR${LIBPATH:+:$LIBPATH}"
export SHLIB_PATH="$PPL_INSTALLED_LIBDIR:$PPL_INSTALLED_PKGLIBDIR${SHLIB_PATH:+:$SHLIB_PATH}"

# Do not let the native-module directory mask a public loader's search bug.
run_public_loader() (
  export LD_LIBRARY_PATH="$PPL_INSTALLED_LIBDIR${ppl_original_ld_path:+:$ppl_original_ld_path}"
  export DYLD_LIBRARY_PATH="$PPL_INSTALLED_LIBDIR${ppl_original_dyld_path:+:$ppl_original_dyld_path}"
  export LIBPATH="$PPL_INSTALLED_LIBDIR${ppl_original_libpath:+:$ppl_original_libpath}"
  export SHLIB_PATH="$PPL_INSTALLED_LIBDIR${ppl_original_shlib_path:+:$ppl_original_shlib_path}"
  "$@"
)

prolog_quote() { printf '%s' "$1" | sed "s/'/''/g"; }
native_module() {
  for suffix in so dylib dll; do
    for directory in "$PPL_INSTALLED_PKGLIBDIR" "$PPL_INSTALLED_DATADIR"; do
      if test -f "$directory/$1.$suffix"; then
        printf '%s\n' "$directory/$1.$suffix"
        return
      fi
    done
  done
  echo "Missing installed native module: $1" >&2
  return 1
}
goal="ppl_initialize, ppl_version(V), V == '$PPL_INSTALLED_VERSION', ppl_finalize, write('ppl-installed-ok'), nl, halt(0)"

if test "$PKG_CONFIG" != no && test "$PYTHON3" != no; then
  "$PYTHON3" "$PPL_INSTALLED_PKG_TEST" "$@"
else
  echo "Installed pkg-config checks skipped: pkg-config or Python 3 unavailable."
fi

for interface in "$@"; do
  rm -f prolog.out
  case $interface in
  c)
    cat >consumer.c <<'EOF'
#include <ppl_c.h>
#include <string.h>
int main(int argc, char** argv) {
  ppl_Coefficient_t value;
  const char* version;
  if (argc != 2 || ppl_initialize() < 0) return 1;
  if (ppl_version(&version) < 0 || strcmp(version, argv[1]) != 0) return 1;
  if (ppl_new_Coefficient(&value) < 0 || ppl_delete_Coefficient(value) < 0)
    return 1;
  return ppl_finalize() < 0;
}
EOF
    $CC -I"$PPL_INSTALLED_INCLUDEDIR" $CPPFLAGS $PPL_INSTALLED_INCLUDES $CFLAGS \
      -c consumer.c -o consumer.o
    $CC $CFLAGS -L"$PPL_INSTALLED_LIBDIR" $LDFLAGS consumer.o \
      -lppl_c -lppl $PPL_INSTALLED_LIBS -o consumer-c
    ./consumer-c "$PPL_INSTALLED_VERSION"
    ;;
  java)
    cat >InstalledConsumer.java <<'EOF'
import parma_polyhedra_library.Parma_Polyhedra_Library;
public class InstalledConsumer {
  public static void main(String[] args) {
    System.loadLibrary("ppl_java");
    Parma_Polyhedra_Library.initialize_library();
    if (!Parma_Polyhedra_Library.version().equals(args[0]))
      throw new AssertionError("installed Java/native version mismatch");
    Parma_Polyhedra_Library.finalize_library();
  }
}
EOF
    "$JAVAC" -cp "$PPL_INSTALLED_PKGLIBDIR/ppl_java.jar" InstalledConsumer.java
    "$JAVA" "-Djava.library.path=$PPL_INSTALLED_PKGLIBDIR" \
      -cp ".:$PPL_INSTALLED_PKGLIBDIR/ppl_java.jar" InstalledConsumer "$PPL_INSTALLED_VERSION"
    ;;
  ocaml)
    "$SHELL" "$PPL_INSTALLED_OCAML_TEST"
    ;;
  gnu_prolog)
    printf '%s\n' "(($goal) -> true; halt(1))." \
      | "$PPL_INSTALLED_BINDIR/ppl_gprolog" >prolog.out 2>&1
    $GREP 'ppl-installed-ok' prolog.out >/dev/null
    cat >consumer-gnu.pl <<EOF
:- initialization(main).
main :- (($goal) -> true; halt(1)).
EOF
    adapter=$PPL_INSTALLED_PKGLIBDIR/libppl_gprolog.a
    test -f "$adapter" || adapter=$(native_module libppl_gprolog)
    "$GPLC" --c-compiler "$CXX" --no-top-level -o consumer-gnu \
      "$PPL_INSTALLED_DATADIR/ppl_gprolog.pl" consumer-gnu.pl "$adapter" \
      -L "-L$PPL_INSTALLED_LIBDIR $CXXFLAGS $LDFLAGS -lppl $PPL_INSTALLED_LIBS" \
      >prolog.out 2>&1
    ./consumer-gnu >>prolog.out 2>&1
    $GREP 'ppl-installed-ok' prolog.out >/dev/null
    ;;
  swi_prolog)
    if test "$PPL_INSTALLED_SHARED" = yes; then
      module=$(native_module libppl_swiprolog)
      module=$(prolog_quote "$module")
      run_public_loader "$SWI_PROLOG" -q -f none -g \
        "load_foreign_library('$module'), (($goal) -> true; halt(1))" \
        </dev/null >prolog-native.out 2>&1
      $GREP 'ppl-installed-ok' prolog-native.out >/dev/null
      loader=$(prolog_quote "$PPL_INSTALLED_DATADIR/ppl_swiprolog.pl")
      run_public_loader "$SWI_PROLOG" -q -f none -g \
        "consult('$loader'), (($goal) -> true; halt(1))" \
        </dev/null >prolog.out 2>&1
    else
      "$PPL_INSTALLED_BINDIR/ppl_pl" -q -f none -g \
        "(($goal) -> true; halt(1))" </dev/null >prolog.out 2>&1
    fi
    $GREP 'ppl-installed-ok' prolog.out >/dev/null
    ;;
  xsb_prolog)
    module=$(prolog_quote "$PPL_INSTALLED_DATADIR/ppl_xsb")
    native_module ppl_xsb >/dev/null
    printf '%s\n' "catch((consult('$module'), (($goal) -> true; halt(1))), E, (writeln(E), halt(1)))." \
      | "$XSB_PROLOG" >prolog.out 2>&1
    $GREP 'ppl-installed-ok' prolog.out >/dev/null
    ;;
  ciao_prolog)
    module=$(prolog_quote "$PPL_INSTALLED_PKGLIBDIR/ppl_ciao")
    cat >consumer.pl <<EOF
:- module(consumer, [main/0], [assertions]).
:- use_module(library(write)).
:- use_module(library(streams)).
:- use_module('$module').
main :- (($goal) -> true; halt(1)).
EOF
    "$CIAOC" -S -o consumer-ciao consumer.pl >prolog.out 2>&1
    ./consumer-ciao >>prolog.out 2>&1
    $GREP 'ppl-installed-ok' prolog.out >/dev/null
    ;;
  sicstus_prolog)
    "$PPL_INSTALLED_BINDIR/ppl_sicstus" \
      -l "$PPL_INSTALLED_PKGLIBDIR/ppl_sicstus.pl" --goal \
      "(($goal) -> true; halt(1))." </dev/null >prolog.out 2>&1
    $GREP 'ppl-installed-ok' prolog.out >/dev/null
    ;;
  yap_prolog)
    native_module ppl_yap >/dev/null
    loader=$(prolog_quote "$PPL_INSTALLED_DATADIR/ppl_yap.pl")
    cat >consumer-yap.pl <<EOF
:- consult('$loader').
:- initialization(main).
main :- (($goal) -> true; halt(1)).
EOF
    run_public_loader "$YAP_PROLOG" -l consumer-yap.pl </dev/null >prolog.out 2>&1
    $GREP 'ppl-installed-ok' prolog.out >/dev/null
    ;;
  *) echo "Unknown installed interface: $interface" >&2; exit 1 ;;
  esac
  echo "Installed $interface consumer passed."
done

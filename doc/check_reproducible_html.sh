#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

# Use the configured core template and actual input-alias rules, with small
# documented inputs in distinct source/build roots.  Directory-page names
# and every generated file must be reproducible too.
set -eu
if ! command -v "$DOXYGEN" >/dev/null 2>&1; then
  echo "Doxygen is unavailable"
  exit 77
fi
if ! command -v "$PERL" >/dev/null 2>&1; then
  echo "Perl is unavailable"
  exit 77
fi
navigation_tool=`cd "$srcdir" && pwd`/fix_html_navigation.pl
doxygen_wrapper=`cd "$srcdir" && pwd`/run_doxygen.sh
work=reproducible-html-$$
mkdir "$work"
trap 'rm -rf "$work"' 0
trap 'exit 1' 1 2 3 15
work=`cd "$work" && pwd`
for variant in first second; do
  source_root=$work/source-$variant
  build_root=$work/build-$variant
  mkdir -p "$source_root/doc" "$build_root/doc" "$build_root/src"
  cp "$srcdir/user.tex" "$source_root/doc/"
  printf '/** @mainpage Reproducible documentation */\n' > "$source_root/doc/definitions.dox"
  printf '/** @page AGPL License */\n' > "$source_root/doc/agpl.dox"
  printf '/** @page GFDL License */\n' > "$source_root/doc/fdl.dox"
  printf '/*! \\requirement PPL-SPEC-900001 A reproducible specification.\n*/\n' \
    > "$build_root/doc/requirements.dox"
  cat > "$build_root/src/ppl.hh" <<'EOF'
/** @file ppl.hh A header. */
/** A class. */
class Example {
public:
  /** A value.
      @satisfies PPL-SPEC-900001
  */
  int value;
  /** Destructor. */
  ~Example();
};
EOF
  (
    cd "$build_root/doc"
    "$MAKE" -f "$abs_builddir/Makefile" abs_top_srcdir="$source_root" \
      abs_top_builddir="$build_root" doxygen-source doxygen-build &
    alias_first=$!
    "$MAKE" -f "$abs_builddir/Makefile" abs_top_srcdir="$source_root" \
      abs_top_builddir="$build_root" doxygen-source doxygen-build &
    alias_second=$!
    wait "$alias_first"
    wait "$alias_second"
    cp "$abs_builddir/user.doxyconf-html" Doxyfile
    # Diagrams are irrelevant to the input-path regression; preserve all
    # configured INPUT paths, page generation and directory navigation.
    printf '\nHAVE_DOT=NO\nGENERATE_TAGFILE=\nHTML_OUTPUT=html\n' >> Doxyfile
    # A reproducible pair must also contain valid requirement links.
    printf 'WARN_AS_ERROR=FAIL_ON_WARNINGS\n' >> Doxyfile
    SOURCE_DATE_EPOCH=1609459200 "$SHELL" "$doxygen_wrapper" "$DOXYGEN" Doxyfile
    "$PERL" "$navigation_tool" html
    "$PERL" -0777 -ne 'exit !/id="PPL-SPEC-900001"/' html/requirements.html
    "$PERL" -0777 -ne 'exit !/href="requirements\.html#PPL-SPEC-900001"/' \
      html/classExample.html
  )
done
diff -r "$work/build-first/doc/html" "$work/build-second/doc/html"

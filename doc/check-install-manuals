#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.
set -eu
work=manual-install-$$
mkdir "$work"
trap 'rm -rf "$work"' 0
trap 'exit 1' 1 2 3 15
work=$(cd "$work" && pwd)
makefile=$abs_builddir/Makefile
configured_install=$(sed -n 's/^automatic_manual_install_targets *= *//p' "$makefile")
configured_installdirs=$(sed -n 's/^automatic_manual_installdirs_targets *= *//p' "$makefile")
configured_uninstall=$(sed -n 's/^automatic_manual_uninstall_targets *= *//p' "$makefile")
case $INSTALL_MANUALS:$configured_install:$configured_installdirs:$configured_uninstall in
  'yes:install-html install-pdf install-ps:installdirs-html installdirs-pdf installdirs-ps:uninstall-html uninstall-pdf uninstall-ps'|'no:::') ;;
  *) echo 'Configured manual-install policy is inconsistent' >&2; exit 1 ;;
esac
mkdir -p "$work/source/doc" "$work/archive/manual-html/ocamldoc"
for name in BUGS.md COPYING CREDITS.md ChangeLog NEWS.md README.md README.configure.md README.packaging.md TODO.md; do
  printf '%s\n' "$name notice" >"$work/source/$name"
done
for name in agpl.txt gpl.txt fdl.txt README.doc.md; do
  printf '%s\n' "$name notice" >"$work/source/doc/$name"
done
printf '<html>API</html>\n' >"$work/archive/manual-html/index.html"
printf '<html>OCaml</html>\n' >"$work/archive/manual-html/ocamldoc/index.html"
(cd "$work/archive" && tar cf - manual-html) \
  | gzip -n >"$work/source/doc/manual-html.tar.gz"
printf '%s\n' 'prebuilt PDF' >"$work/source/doc/manual.pdf"
printf '%s\n' 'prebuilt PS' | gzip -n >"$work/source/doc/manual.ps.gz"

run_make() {
  "$MAKE" -s -f "$makefile" srcdir="$work/source/doc" \
    DESTDIR="$stage" docdir=/share/doc/ppl htmldir=/share/doc/ppl \
    pdfdir=/share/doc/ppl psdir=/share/doc/ppl txtdir=/share/doc/ppl \
    INSTALL_HTML_DOCS=manual-html.tar.gz INSTALL_PDF_DOCS=manual.pdf \
    INSTALL_PS_DOCS=manual.ps.gz CONTINUE_IF_NO_DOC=continue \
    "automatic_manual_install_targets=$install_targets" \
    "automatic_manual_installdirs_targets=$installdirs_targets" \
    "automatic_manual_uninstall_targets=$uninstall_targets" "$@"
}
for scenario in enabled disabled explicit absent; do
  stage="$work/stage $scenario"
  mkdir -p "$work/build-$scenario"
  install_targets='install-html install-pdf install-ps'
  installdirs_targets='installdirs-html installdirs-pdf installdirs-ps'
  uninstall_targets='uninstall-html uninstall-pdf uninstall-ps'
  case $scenario in
    disabled|explicit)
      install_targets=
      installdirs_targets=
      uninstall_targets= ;;
  esac
  if test "$scenario" = absent; then
    rm "$work/source/doc/manual-html.tar.gz" \
      "$work/source/doc/manual.pdf" "$work/source/doc/manual.ps.gz"
  fi
  (
    cd "$work/build-$scenario"
    run_make installdirs-local
    run_make install-data-local
    if test "$scenario" = explicit; then
      run_make install-html install-pdf install-ps
    fi
    for name in BUGS.md COPYING CREDITS.md ChangeLog NEWS.md README.md \
        README.configure.md README.packaging.md agpl.txt gpl.txt \
        fdl.txt README.doc.md; do
      test -f "$stage/share/doc/ppl/$name"
    done
    test ! -e "$stage/share/doc/ppl/TODO.md"
    if test "$scenario" = enabled || test "$scenario" = explicit; then
      test -f "$stage/share/doc/ppl/manual-html/index.html"
      test -f "$stage/share/doc/ppl/manual-html/ocamldoc/index.html"
      test -f "$stage/share/doc/ppl/manual.pdf"
      test -f "$stage/share/doc/ppl/manual.ps.gz"
    else
      if test -d "$stage/share/doc/ppl/manual-html"; then
        test -z "$(find "$stage/share/doc/ppl/manual-html" -type f -print)"
      fi
      if test "$scenario" = disabled; then
        test ! -e "$stage/share/doc/ppl/manual-html"
      fi
      test ! -e "$stage/share/doc/ppl/manual.pdf"
      test ! -e "$stage/share/doc/ppl/manual.ps.gz"
    fi
    if test "$scenario" = explicit; then
      run_make uninstall-html uninstall-pdf uninstall-ps
    fi
    run_make uninstall-local
    test -z "$(find "$stage" -type f -print)"
  )
done
echo 'Manual-install policy regressions passed.'

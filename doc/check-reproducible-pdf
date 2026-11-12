#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

# Use the real PDF rule, including its date environment, with different
# source-resource paths.  In particular, PDF image metadata must not leak
# those paths into otherwise identical manuals.
# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu
if ! command -v pdflatex >/dev/null 2>&1; then
  echo "pdflatex is unavailable"
  exit 77
fi
source_dir=`cd "$srcdir" && pwd`
work=reproducible-pdf-$$
mkdir "$work"
trap 'rm -rf "$work"' 0
trap 'exit 1' 1 2 3 15
work=`cd "$work" && pwd`
for variant in first second; do
  mkdir "$work/$variant" "$work/resources-$variant"
  cp "$source_dir/ppl.sty" "$source_dir/ppl_logo.pdf" \
    "$work/resources-$variant/"
  (
    cd "$work/$variant"
    cat > manual.tex <<'TEX'
\documentclass{article}
\usepackage{graphicx}
\usepackage{ppl}
\typeout{PPL-TEX-DATE: \the\year-\the\month-\the\day}
\begin{document}
\today
\includegraphics[width=2cm]{ppl_logo.pdf}
\end{document}
TEX
    if test "$variant" = first; then
      zone=Pacific/Honolulu
    else
      zone=Asia/Tokyo
    fi
    SOURCE_DATE_EPOCH=1609459200 TZ=$zone FORCE_SOURCE_DATE=0 \
      "$MAKE" -f "$abs_builddir/Makefile" \
      abs_srcdir="$work/resources-$variant" manual.pdf
    $GREP 'PPL-TEX-DATE: 2021-1-1' manual.log
  )
done
cmp "$work/first/manual.pdf" "$work/second/manual.pdf"

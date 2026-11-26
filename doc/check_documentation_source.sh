#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.
# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu
work=documentation-source-$$
mkdir "$work"
trap 'rm -rf "$work"' 0
trap 'exit 1' 1 2 3 15
printf '<script>unsafe & text</script>\nlast line\n' >"$work/example.dox"
cp "$work/example.dox" "$work/original"
printf '' >"$work/doxygen.css"
"$PERL" "$srcdir/publish_documentation_source.pl" "$work/example.dox" "$work/example.html"
cmp "$work/example.dox" "$work/original"
$GREP '&lt;script&gt;unsafe &amp; text&lt;/script&gt;' "$work/example.html" >/dev/null
if $GREP '<script>' "$work/example.html"; then
  echo 'Documentation source was not escaped' >&2; exit 1
fi
printf '<a href="example.html#l00002">Actual last source line</a>\n' >"$work/index.html"
"$PERL" "$srcdir/fix_html_navigation.pl" --check "$work"
printf '<a href="example.html#l00003">Nonexistent source line</a>\n' >"$work/index.html"
if "$PERL" "$srcdir/fix_html_navigation.pl" --check "$work" >"$work/errors" 2>&1; then
  echo 'A nonexistent source line was accepted' >&2; exit 1
fi
$GREP 'missing anchor: example.html#l00003' "$work/errors" >/dev/null
echo 'Verbatim documentation-source regression passed.'

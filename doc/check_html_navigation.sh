#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu
if ! command -v "$PERL" >/dev/null 2>&1; then
  echo 'Perl is unavailable'
  exit 77
fi
tool=$srcdir/fix_html_navigation.pl
work=html-navigation-$$
mkdir "$work"
trap 'rm -rf "$work"' 0
trap 'exit 1' 1 2 3 15
mkdir "$work/html" "$work/other"
cat >"$work/html/functions.html" <<'EOF'
<html><div class="qindex"><a class="qindex" href="functions_~.html#index_~">~</a></div>
<a href="functions_vars.html#index_p">Variables</a>
<a href="api.html#member">API</a>
<a href="named%20page.html?query=1#old%20anchor">Named anchor</a>
<a href="../other/external.html#external">Another manual</a>
<a href="https://example.invalid/#unchecked">Online</a>
</html>
EOF
cat >"$work/html/functions_~.html" <<'EOF'
<html><h3><a id="index__7E"></a>- ~ -</h3><ul><li>~Example()</li></ul></html>
EOF
cat >"$work/html/functions_vars.html" <<'EOF'
<html><div class="qindex"><a class="qindex" href="#index_n">N</a><a class="qindex" href="#index_p">P</a></div>
<ul><li>name&#160;: <a href="api.html#member">Example</a></li>
<li>pointer&#160;: <a href="api.html#member">Example</a></li></ul></html>
EOF
cat >"$work/html/functions_short.html" <<'EOF'
<html><a class="qindex" href="#index_~">~</a><ul><li>~Small()</li></ul></html>
EOF
cat >"$work/html/Example__defs_8hh_source.html" <<'EOF'
<html><div class="ttc" id="api_html_member"><div class="ttname"><a href="api.html#member">Example::member</a></div><div class="ttdeci">void member()</div><div class="ttdef"><b>Definition</b> <a href="Example__inlines_8hh_source.html#l00999">Example_inlines.hh:999</a></div></div></html>
EOF
cat >"$work/html/Example__inlines_8hh_source.html" <<'EOF'
<html><div class="line"><a id="l00042" name="l00042"></a><span class="lineno"><a class="line" href="api.html#member">42</a></span>void Example::member() {}</div></html>
<div class="line"><a id="l00999"></a><span class="lineno">999</span>unrelated code</div>
EOF
printf '<html><a id="member"></a>Public API contract</html>\n' >"$work/html/api.html"
cat >>"$work/html/api.html" <<'EOF'
<a id="macro" name="macro"></a><h2 class="memtitle">Macro member</h2>
<p class="definition">Definition at line <a href="Example__inlines_8hh_source.html#l00042">42</a> of file Example_inlines.hh.</p>
EOF
cat >"$work/html/macro_source.html" <<'EOF'
<div class="ttc"><div class="ttname"><a href="api.html#macro">Macro member</a></div><div class="ttdef"><b>Definition</b> <a href="Example__inlines_8hh_source.html#l09999">Example_inlines.hh:9999</a></div></div>
EOF
printf '<html><a name="old anchor"></a></html>\n' >"$work/html/named page.html"
printf '<html><a id="external"></a></html>\n' >"$work/other/external.html"
cat >"$work/html/namespaceRelated.html" <<'EOF'
<a id="related" name="related"></a><h2 class="memtitle">related</h2>
<p class="definition">Definition at line <a href="related_source.html#l00007">7</a> of file related.cc.</p>
EOF
cat >"$work/html/related_source.html" <<'EOF'
<div class="line"><a id="l00007"></a><span class="lineno"><a class="line" href="namespaceRelated.html#related">7</a></span>void related() {}</div>
<div class="line"><a id="l00008"></a>unrelated code</div>
EOF
for location in missing existing; do
  line=09999
  if test "$location" = existing; then line=00008; fi
  cat >"$work/html/related-$location.html" <<EOF
<a id="related" name="related"></a><h2 class="memtitle">related</h2>
<p class="definition">Definition at line <a href="related_source.html#l$line">$line</a> of file related.cc.</p>
EOF
done
if "$PERL" "$tool" --check "$work/html" >"$work/out" 2>&1; then
  echo 'Broken navigation was accepted before repair' >&2
  exit 1
fi
"$PERL" "$tool" "$work/html"
"$PERL" "$tool" --check "$work/html"
$GREP 'functions_~.html#index__7E' "$work/html/functions.html" >/dev/null
$GREP '<li id="index_n">name' "$work/html/functions_vars.html" >/dev/null
$GREP '<li id="index_p">pointer' "$work/html/functions_vars.html" >/dev/null
$GREP 'href="#index__7E"' "$work/html/functions_short.html" >/dev/null
$GREP '<li id="index__7E">~Small' "$work/html/functions_short.html" >/dev/null
$GREP 'Example__inlines_8hh_source.html#l00042">Example_inlines.hh:42' \
  "$work/html/Example__defs_8hh_source.html" >/dev/null
$GREP 'Public API contract' "$work/html/api.html" >/dev/null
$GREP 'Example__inlines_8hh_source.html#l00042">Example_inlines.hh:42' \
  "$work/html/macro_source.html" >/dev/null
for location in missing existing; do
  $GREP 'href="related_source.html#l00007">7</a>' \
    "$work/html/related-$location.html" >/dev/null
done
cp -R "$work/html" "$work/repaired"
"$PERL" "$tool" "$work/html"
diff -r "$work/html" "$work/repaired"

# StrictDoc UID links use a resolver, but must still reach a real page/anchor.
mkdir -p "$work/other/requirements/_static"
cat >"$work/other/requirements/index.html" <<'EOF'
<meta name="strictdoc-export-type" content="static">
<script src="_static/stable_uri_forwarder.js" id="stable_uri_forwarder"></script>
EOF
printf 'project_map.js; window.location.replace(page);\n' \
  >"$work/other/requirements/_static/stable_uri_forwarder.js"
cat >"$work/other/requirements/_static/project_map.js" <<'EOF'
window.StrictDoc.project.map = {"spec.html": [
  {"UID": "PPL-SPEC-900001", "_LINK": "actual-contract"},
]};
EOF
printf '<a id="actual-contract"></a>Contract\n' >"$work/other/requirements/spec.html"
printf '<a href="../other/requirements/index.html#PPL-SPEC-900001">Contract</a>\n' \
  >"$work/html/requirements.html"
"$PERL" "$tool" --check "$work/html"
for defect in unknown_uid absent_anchor absent_map absent_resolver; do
  cp -R "$work/other/requirements" "$work/saved-requirements"
  case $defect in
    unknown_uid) sed 's/900001/900002/g' "$work/html/requirements.html" >"$work/new";
      cp "$work/new" "$work/html/requirements.html" ;;
    absent_anchor) printf '<html>Missing anchor</html>\n' >"$work/other/requirements/spec.html" ;;
    absent_map) rm "$work/other/requirements/_static/project_map.js" ;;
    absent_resolver) rm "$work/other/requirements/_static/stable_uri_forwarder.js" ;;
  esac
  if "$PERL" "$tool" --check "$work/html" >"$work/out" 2>&1; then
    echo "Broken StrictDoc target accepted: $defect" >&2; exit 1
  fi
  rm -rf "$work/other/requirements"
  mv "$work/saved-requirements" "$work/other/requirements"
  sed 's/900002/900001/g' "$work/html/requirements.html" >"$work/new"
  cp "$work/new" "$work/html/requirements.html"
done

# A related member with two namespace source locations is ambiguous.
cp "$work/html/related_source.html" "$work/related-source"
cat >>"$work/html/related_source.html" <<'EOF'
<div class="line"><a id="l00009"></a><a class="line" href="namespaceRelated.html#related">9</a>void related() {}</div>
EOF
cat >"$work/html/related-ambiguous.html" <<'EOF'
<a id="related" name="related"></a><h2 class="memtitle">related</h2>
<p class="definition">Definition at line <a href="related_source.html#l09999">9999</a> of file related.cc.</p>
EOF
cp "$work/html/related-ambiguous.html" "$work/related-ambiguous"
if "$PERL" "$tool" "$work/html" >"$work/out" 2>&1; then
  echo 'Ambiguous related-member definition was accepted' >&2; exit 1
fi
cmp "$work/related-ambiguous" "$work/html/related-ambiguous.html"
rm "$work/html/related-ambiguous.html"
cp "$work/related-source" "$work/html/related_source.html"

# Unknown defects must fail the build, with no discarded links, fabricated
# source anchors, or partially rewritten output.
printf '<a href="api.html#missing">Broken</a>\n' >"$work/html/broken.html"
if "$PERL" "$tool" "$work/html" >"$work/out" 2>&1; then
  echo 'Unknown missing anchor was accepted' >&2
  exit 1
fi
$GREP 'missing anchor: api.html#missing' "$work/out" >/dev/null
rm "$work/html/broken.html"
printf '<a href="absent.html">Broken</a>\n' >"$work/html/broken.html"
if "$PERL" "$tool" --check "$work/html" >"$work/out" 2>&1; then
  echo 'Missing local file was accepted' >&2
  exit 1
fi
$GREP 'missing file: absent.html' "$work/out" >/dev/null
rm "$work/html/broken.html"
printf '<a class="qindex" href="#index_z">Z</a><ul><li>apple</li></ul>\n' \
  >"$work/html/functions_bad.html"
cp "$work/html/functions_bad.html" "$work/unrepairable"
if "$PERL" "$tool" "$work/html" >"$work/out" 2>&1; then
  echo 'Index anchor with no corresponding entry was invented' >&2
  exit 1
fi
cmp "$work/unrepairable" "$work/html/functions_bad.html"
rm "$work/html/functions_bad.html"

# Two possible definition lines are insufficient evidence to change a link.
cat >>"$work/html/Example__inlines_8hh_source.html" <<'EOF'
<div class="line"><a id="l00043"></a><span class="lineno"><a class="line" href="api.html#member">43</a></span>ambiguous definition</div>
EOF
sed 's/l00042/l00888/g; s/\.hh:42/.hh:888/g' \
  "$work/html/Example__defs_8hh_source.html" >"$work/original"
cp "$work/original" "$work/html/Example__defs_8hh_source.html"
if "$PERL" "$tool" "$work/html" >"$work/out" 2>&1; then
  echo 'Ambiguous source definition was accepted' >&2
  exit 1
fi
cmp "$work/original" "$work/html/Example__defs_8hh_source.html"
echo 'HTML navigation regressions passed.'

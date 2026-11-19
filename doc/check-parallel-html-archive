#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.
# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu
work=parallel-html-$$
mkdir "$work"
trap 'rm -rf "$work"' 0
trap 'exit 1' 1 2 3 15
work=$(cd "$work" && pwd)
makefile=$abs_builddir/Makefile
source=$(cd "$srcdir" && pwd)
manual=$(sed -n 's/^USER_CORE_HTML_MANUAL = //p' "$makefile")
directory=$(sed -n 's/^USER_CORE_HTML_DIR = //p' "$makefile")
cat > "$work/doxygen" <<'EOF'
#!/bin/sh
if test "${1-}" = --version; then echo 1.18.0; exit 0; fi
if ! mkdir rendering; then echo 'Concurrent rendering of one manual' >&2; exit 1; fi
trap 'rmdir rendering' 0
printf 'render\n' >> renders
sleep 1
mkdir -p "$PPL_TEST_HTML_DIR"
printf '<html>Complete manual</html>\n' > "$PPL_TEST_HTML_DIR/index.html"
printf '<tagfile/>\n' > "$PPL_TEST_HTML_DIR.tag"
EOF
chmod +x "$work/doxygen"
printf 'consumer: %s\n\t@test -f %s/index.html\n\t@test -s %s.tag\n' \
  "$directory" "$directory" "$directory" > "$work/fixture.mk"
: > "$work/user.doxyconf-html"
(
 cd "$work"
 export PPL_TEST_HTML_DIR=$directory
 build_fixture() {
   "$MAKE" -j8 -o "$makefile" -f "$makefile" -f fixture.mk \
     "MAKE=$MAKE -o $makefile -f $makefile" "srcdir=$source" \
     "top_builddir=$(dirname "$abs_builddir")" "top_srcdir=$(dirname "$source")" \
     USER_CORE_STUFF= PPL_SOURCE_FILES= manual_registry_sources= \
     HTML_DIRS= doxygen_latex_dirs= "DOXYGEN=$work/doxygen" HTML_NAVIGATION=: \
     "$manual" consumer
 }
 build_fixture
 test "$(wc -l < renders | tr -d ' ')" = 1
 "$DOC_TAR" -xOf "$manual" "$directory/index.html" \
   | $GREP 'Complete manual' >/dev/null

 # A prebuilt directory can be newer than its sources but lack the tag
 # file needed by importing manuals. All consumers must await one repair.
 rm "$directory.tag"
 : > renders
 build_fixture
 test "$(wc -l < renders | tr -d ' ')" = 1

 # A complete cached render must not be needlessly regenerated.
 : > renders
 build_fixture
 test ! -s renders
)
echo 'Parallel HTML consumers share one render, repair missing tags, and reuse complete output.'

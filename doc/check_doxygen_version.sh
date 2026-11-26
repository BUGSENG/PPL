#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.
# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
: "${FGREP:=$GREP -F}"
export GREP FGREP

set -eu
wrapper=`cd "$srcdir" && pwd`/run_doxygen.sh
work=doxygen-version-$$
mkdir "$work"
trap 'rm -rf "$work"' 0
trap 'exit 1' 1 2 3 15
cat >"$work/fake doxygen" <<'EOF'
#!/bin/sh
if test "$1" = --version; then
  printf '%s\n' "$TEST_DOXYGEN_VERSION"
else
  test "$#" -eq 1 && test "$1" = 'configuration with spaces'
  touch "$TEST_DOXYGEN_MARKER"
fi
EOF
chmod +x "$work/fake doxygen"
TEST_DOXYGEN_MARKER=`pwd`/$work/ran
export TEST_DOXYGEN_MARKER
for TEST_DOXYGEN_VERSION in 1.18.0 '1.18.0 (hash)' 1.19.0 2.0.0; do
  export TEST_DOXYGEN_VERSION
  sh "$wrapper" "$work/fake doxygen" 'configuration with spaces'
  test -f "$TEST_DOXYGEN_MARKER"
  rm "$TEST_DOXYGEN_MARKER"
done
for TEST_DOXYGEN_VERSION in 1.17.0 1.9.8 nonsense; do
  export TEST_DOXYGEN_VERSION
  if sh "$wrapper" "$work/fake doxygen" 'configuration with spaces' >"$work/log" 2>&1; then
    echo "Unsupported Doxygen version accepted: $TEST_DOXYGEN_VERSION" >&2
    exit 1
  fi
  test ! -e "$TEST_DOXYGEN_MARKER"
  $GREP '1.18.0 or later is required' "$work/log" >/dev/null
done

# Reproduce Doxygen 1.18's shared citation scratch-file collision. The first
# process owns the temporary directory before the second invocation starts.
mkdir "$work/parallel"
parallel=`cd "$work/parallel" && pwd`
cat >"$parallel/fake-doxygen" <<'EOF'
#!/bin/sh
if test "$1" = --version; then printf '1.18.0\n'; exit 0; fi
mkdir citation-scratch || exit 9
touch "$1-ready"
if test "$1" = first; then
  while test ! -f release-first; do sleep 1; done
fi
test -d citation-scratch || exit 10
rmdir citation-scratch
touch "$1-complete"
EOF
chmod +x "$parallel/fake-doxygen"
(
  cd "$parallel"
  sh "$wrapper" ./fake-doxygen first >first.log 2>&1 &
  first=$!
  remaining=10
  while test ! -f first-ready; do
    remaining=`expr "$remaining" - 1`
    test "$remaining" -gt 0 || { cat first.log; exit 1; }
    sleep 1
  done
  sh "$wrapper" ./fake-doxygen second >second.log 2>&1 &
  second=$!
  sleep 1
  touch release-first
  wait "$first" || { cat first.log; exit 1; }
  wait "$second" || { cat second.log; exit 1; }
  test -f first-complete && test -f second-complete
)

# Doxygen can print an error and still return success. Do not accept its
# incomplete manual, while retaining the diagnostic for the build log.
cat >"$work/error-doxygen" <<'EOF'
#!/bin/sh
if test "$1" = --version; then printf '1.18.0\n'; exit 0; fi
printf 'error: could not open citelist.doc for reading\n' >&2
exit 0
EOF
chmod +x "$work/error-doxygen"
if sh "$wrapper" "$work/error-doxygen" configuration >"$work/error.log" 2>&1; then
  echo 'Doxygen error with zero exit status was accepted' >&2
  exit 1
fi
$FGREP 'error: could not open citelist.doc' "$work/error.log" >/dev/null

# With the selected real tool, verify that concurrent manuals retain their
# own bibliography in both formats, not another invocation's scratch data.
if test -n "${DOXYGEN:-}"; then
  mkdir "$work/real"
  real=`cd "$work/real" && pwd`
  cat >"$real/books.bib" <<'BIB'
@article{PPLParallelA, author={Alice Author}, title={alphauniquebibliography}, year={2026}, journal={First Journal}}
@article{PPLParallelB, author={Bob Author}, title={betauniquebibliography}, year={2026}, journal={Second Journal}}
BIB
  printf '/** \\mainpage First manual\n * Reference: \\cite PPLParallelA\n */\n' >"$real/first.dox"
  printf '/** \\mainpage Second manual\n * Reference: \\cite PPLParallelB\n */\n' >"$real/second.dox"
  for name in first second; do
    cat >"$real/$name.conf" <<CONF
PROJECT_NAME = $name
OUTPUT_DIRECTORY = .
INPUT = $name.dox
QUIET = YES
GENERATE_HTML = YES
HTML_OUTPUT = $name-html
GENERATE_LATEX = YES
LATEX_OUTPUT = $name-latex
CITE_BIB_FILES = "$real/books.bib"
CONF
  done
  (
    cd "$real"
    sh "$wrapper" "$DOXYGEN" first.conf >first.log 2>&1 &
    first=$!
    sh "$wrapper" "$DOXYGEN" second.conf >second.log 2>&1 &
    second=$!
    wait "$first" || { cat first.log; exit 1; }
    wait "$second" || { cat second.log; exit 1; }
    for format in html tex; do
      case "$format" in html) suffix=html ;; tex) suffix=latex ;; esac
      $FGREP alphauniquebibliography "first-$suffix/citelist.$format" >/dev/null
      $FGREP betauniquebibliography "second-$suffix/citelist.$format" >/dev/null
      if $FGREP betauniquebibliography "first-$suffix/citelist.$format" >/dev/null ||
         $FGREP alphauniquebibliography "second-$suffix/citelist.$format" >/dev/null; then
        echo 'Concurrent manual bibliographies were mixed' >&2
        exit 1
      fi
    done
    $FGREP 'DoxyCite{' first-latex/index.tex >/dev/null
    $FGREP 'DoxyCite{' second-latex/index.tex >/dev/null
  )
fi

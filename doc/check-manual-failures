#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

# Exercise real configured recipes with generators that leave partial output.
# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
: "${FGREP:=$GREP -F}"
export GREP FGREP

set -eu
work=manual-failures-$$
mkdir "$work"
trap 'rm -rf "$work"' 0
trap 'exit 1' 1 2 3 15
work=`cd "$work" && pwd`
source_dir=`cd "$srcdir" && pwd`
makefile=${PPL_DOC_TEST_MAKEFILE:-$abs_builddir/Makefile}
cat >"$work/fake-doxygen" <<'EOF'
#!/bin/sh
if test "$1" = --version; then
  printf '1.18.0\n'
  exit 0
fi
printf 'doxygen\n' >>"$PPL_DOC_TEST_CALLS"
case "$1" in
  Doxyfile.*-c-interface-latex|Doxyfile.*-java-interface-latex|Doxyfile.*-ocaml-interface-latex|Doxyfile.*-prolog-interface-latex)
    for setting in GENERATE_REQUIREMENTS ALWAYS_DETAILED_SEC MARKDOWN_SUPPORT; do
      awk -v setting="$setting" '$1 == setting { value = $3 } END { exit(value != "YES") }' "$1" || exit 1
    done
    awk '$1 == "REQ_TRACEABILITY_INFO" { value = $3 } END { exit(value != "NO") }' "$1" || exit 1
    ;;
esac
case "$1" in
  Doxyfile.*-java-interface-latex)
    awk '$1 == "CASE_SENSE_NAMES" { value = $3 } END { exit(value != "NO") }' "$1" || exit 1
    header=`awk '$1 == "LATEX_HEADER" { print $3 }' "$1"`
    $FGREP '\hyperlink{_g_f_d_l}' "$header" >/dev/null || exit 1
    $FGREP '\hyperlink{_a_g_p_l}' "$header" >/dev/null || exit 1
    ;;
esac
mkdir -p "$PPL_DOC_TEST_TARGET"
printf '<html>Generated content</html>\n' >"$PPL_DOC_TEST_TARGET/index.html"
if test "$PPL_DOC_TEST_DOXYGEN_STATUS" -eq 0; then
  tagfile=`awk '$1 == "GENERATE_TAGFILE" { value = $3 } END { print value }' "$1"`
  if test -n "$tagfile"; then
    printf '<tagfile/>\n' >"$tagfile"
  fi
fi
exit "$PPL_DOC_TEST_DOXYGEN_STATUS"
EOF
cat >"$work/fake-ocamldoc" <<'EOF'
#!/bin/sh
printf 'ocamldoc\n' >>"$PPL_DOC_TEST_CALLS"
printf 'Generated API content\n' >"$PPL_DOC_TEST_TARGET/typed-api.txt"
exit "$PPL_DOC_TEST_OCAMLDOC_STATUS"
EOF
cat >"$work/fake-latex-manual" <<'EOF'
#!/bin/sh
printf 'latex\n' >>"$PPL_DOC_TEST_CALLS"
exit "$PPL_DOC_TEST_LATEX_STATUS"
EOF
chmod +x "$work/fake-doxygen" "$work/fake-ocamldoc" "$work/fake-latex-manual"

run_make() {
  if test "$interface" != core; then
    set -- -o "ppl-user-$PPL_DOC_TEST_VERSION-html" \
      -o "ppl-devref-$PPL_DOC_TEST_VERSION-html" "$@"
  fi
  "$MAKE" -f "$makefile" --no-print-directory \
    srcdir="$source_dir" abs_srcdir="$source_dir" \
    top_srcdir="$source_dir/.." abs_top_srcdir="$source_dir/.." \
    top_builddir="$abs_builddir/.." abs_top_builddir="$abs_builddir/.." \
    USER_CORE_STUFF= DEVREF_CORE_STUFF= \
    USER_C_INTERFACE_STUFF= DEVREF_C_INTERFACE_STUFF= \
    USER_JAVA_INTERFACE_STUFF= DEVREF_JAVA_INTERFACE_STUFF= \
    USER_PROLOG_INTERFACE_STUFF= DEVREF_PROLOG_INTERFACE_STUFF= \
    USER_OCAML_INTERFACE_STUFF= DEVREF_OCAML_INTERFACE_STUFF= \
    DOXYGEN="$work/fake-doxygen" OCAMLDOC="$work/fake-ocamldoc" \
    HTML_NAVIGATION=: LATEX_MANUAL="$work/fake-latex-manual" "$target" "$@"
}

cases=0
for family in user devref; do
  for format in html latex; do
    for interface in core c java prolog ocaml; do
      for stage in doxygen ocamldoc latex; do
        if test "$stage" = ocamldoc && test "$interface" != ocaml; then
          continue
        fi
        if test "$stage" = latex && { test "$format" != latex || { test "$interface" != core && test "$interface" != c && test "$interface" != java && test "$interface" != ocaml && test "$interface" != prolog; }; }; then
          continue
        fi
        cases=`expr "$cases" + 1`
        case_dir=$work/case-$cases
        mkdir "$case_dir"
        cp "$abs_builddir/user.doxyconf-html" "$case_dir/"
        cp "$abs_builddir/devref.doxyconf-html" "$case_dir/"
        cp "$abs_builddir/user.doxyconf-latex" "$case_dir/"
        cp "$abs_builddir/devref.doxyconf-latex" "$case_dir/"
        cp "$abs_builddir/user-language-interface.doxyconf" "$case_dir/"
        cp "$abs_builddir/devref-language-interface.doxyconf" "$case_dir/"
        if test "$format" = html; then
          if test "$interface" = core; then
            target=ppl-$family-$PPL_DOC_TEST_VERSION-html
          else
            target=ppl-$family-$interface-interface-$PPL_DOC_TEST_VERSION-html
          fi
        else
          if test "$interface" = core; then
            target=$family.latex-dir
          else
            target=$family-$interface-interface.latex-dir
          fi
        fi
        (
          cd "$case_dir"
          PPL_DOC_TEST_TARGET=$target
          PPL_DOC_TEST_CALLS=$case_dir/calls
          PPL_DOC_TEST_DOXYGEN_STATUS=0
          PPL_DOC_TEST_OCAMLDOC_STATUS=0
          PPL_DOC_TEST_LATEX_STATUS=0
          export PPL_DOC_TEST_TARGET PPL_DOC_TEST_CALLS
          export PPL_DOC_TEST_DOXYGEN_STATUS PPL_DOC_TEST_OCAMLDOC_STATUS PPL_DOC_TEST_LATEX_STATUS
          if test "$stage" = doxygen; then
            PPL_DOC_TEST_DOXYGEN_STATUS=7
          elif test "$stage" = ocamldoc; then
            PPL_DOC_TEST_OCAMLDOC_STATUS=9
          else
            PPL_DOC_TEST_LATEX_STATUS=11
          fi
          for attempt in first second; do
            if run_make >"$attempt.log" 2>&1; then
              echo "Failed $stage generation accepted: $target ($attempt)" >&2
              cat "$attempt.log" >&2
              exit 1
            fi
            if test -e "$target"; then
              echo "Incomplete output retained: $target ($stage)" >&2
              exit 1
            fi
          done
          # The second make must run the failed generator again.
          test -f "$PPL_DOC_TEST_CALLS" || { cat first.log >&2; exit 1; }
          calls=`$GREP -c "^$stage\$" "$PPL_DOC_TEST_CALLS"`
          test "$calls" -eq 2
          PPL_DOC_TEST_DOXYGEN_STATUS=0
          PPL_DOC_TEST_OCAMLDOC_STATUS=0
          PPL_DOC_TEST_LATEX_STATUS=0
          run_make >success.log 2>&1 || { cat success.log >&2; exit 1; }
          test -f "$target/index.html"
          run_make -q >up-to-date.log 2>&1 || { cat up-to-date.log >&2; exit 1; }
        )
      done
    done
  done
done
printf 'Manual failure recovery: %s scenarios passed\n' "$cases"

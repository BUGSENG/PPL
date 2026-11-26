#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
: "${FGREP:=$GREP -F}"
: "${EGREP:=$GREP -E}"
export GREP FGREP EGREP

set -eu
source_dir=`cd "$srcdir" && pwd`
work=latex-manual-$$
mkdir "$work"
trap 'rm -rf "$work"' 0
trap 'exit 1' 1 2 3 15
work=`cd "$work" && pwd`
mkdir "$work/manual"
cat >"$work/manual/refman.tex" <<'EOF'
\input{summary}
\input{classExample}
\input{example_8hh_source}
\input{requirements}
\input{longline}
\input{classLimits}
\input{limits_8hh_source}
\input{classRelated}
\input{related_8cc_source}
\input{ocamldoc}
\input{prolog}
  \newpage
  \phantomsection
  \clearemptydoublepage
  \addcontentsline{toc}{section}{\indexname}
  \printindex
EOF
cat >"$work/manual/prolog.tex" <<'EOF'
{\ttfamily ppl\+\_\+Grid\+\_\+wrap\+\_\+assign(+Handle, +List\+\_\+of\+\_\+PPL\+\_\+Var, +Width, +Representation, +Overflow)}~\newline
\DoxyCodeLine{\Hypertarget{prolog_source_l00012}00012\ Native::unlinked\_identifier;\ \textcolor{stringliteral}{"ppl\_long\_predicate/3"};\ \hyperlink{classExample_member}{link\_label}}
EOF
cat >"$work/manual/ocamldoc.tex" <<'EOF'
\Hypertarget{index_OCaml_Interface_Overview}Overview.
\Hypertarget{index_OCaml_Domain_Contracts}Contracts.
See the interface overview[\url{../index.html#OCaml_Interface_Overview}] and
domain operation contracts[\url{../index.html#OCaml_Domain_Contracts}].
\index{unchanged-ocaml-sort-key@\verb`ppl_PIP_Problem_add_to_parameter_space_dimensions`}
\begin{ocamldoccode}
val ppl_PIP_Problem_add_constraint : pip_problem -> linear_constraint -> unit
\end{ocamldoccode}
EOF
cat >"$work/manual/summary.tex" <<'EOF'
\Hypertarget{classExample_member}\label{classExample_member}Summary text.
\doxylink{classExample_member}{Example::nested\_type}
\hyperlink{classExample_member}{\texttt{Example::nested\_type}$<$T$>$}
\texorpdfstring{Very\_Long::Printed\_Heading()}{Very\_Long::Printed\_Heading()}
Unicode text: café λ.
EOF
cat >"$work/manual/classExample.tex" <<'EOF'
\Hypertarget{classExample_member}\label{classExample_member}Brief entry.
\Hypertarget{classExample_member}\index{member}
\doxyparagraph{Member}\label{classExample_member}Detailed contract.
\index{unchanged-sort-key@{Example::nested\_type}}
\[x + y\]
\Hypertarget{example_8hh_source_l00042}Inline source excerpt.
EOF
cat >"$work/manual/example_8hh_source.tex" <<'EOF'
\Hypertarget{example_8hh_source_l00042}Full source line.
EOF
cat >"$work/manual/classLimits.tex" <<'EOF'
Definition at line \doxymbox{\hyperlink{limits_8hh_source_l00042}{42}}.
EOF
cat >"$work/manual/limits_8hh_source.tex" <<'EOF'
\DoxyCodeLine{\Hypertarget{limits_8hh_source_l00043}00043\ \textcolor{keyword}{template} <typename T>}
\DoxyCodeLine{\Hypertarget{limits_8hh_source_l00044}00044\ \textcolor{keyword}{class}}
EOF
cat >"$work/manual/classRelated.tex" <<'EOF'
\Hypertarget{namespaceExample_a0123456789abcdef0123456789abcdef}Namespace function.
\Hypertarget{namespaceExample_afedcba9876543210fedcba9876543210}Another namespace function.
\Hypertarget{classRelated_a0123456789abcdef0123456789abcdef}Related function.
Definition at line \doxymbox{\hyperlink{related_8cc_source_l00999}{999}}.
\Hypertarget{classRelated_afedcba9876543210fedcba9876543210}Another function.
Definition at line \doxymbox{\hyperlink{related_8cc_source_l00010}{10}}.
EOF
cat >"$work/manual/related_8cc_source.tex" <<'EOF'
\DoxyCodeLine{\Hypertarget{related_8cc_source_l00010}00010\ Earlier unrelated line.}
\DoxyCodeLine{\Hypertarget{related_8cc_source_l00020}\doxymbox{\hyperlink{namespaceExample_a0123456789abcdef0123456789abcdef}{00020}}\ Definition.}
\DoxyCodeLine{\Hypertarget{related_8cc_source_l00030}\doxymbox{\hyperlink{namespaceExample_afedcba9876543210fedcba9876543210}{00030}}\ Another definition.}
EOF
"$PERL" - "$work/manual/requirements.tex" <<'PERL'
use strict; use warnings;
open my $out, '>', shift or die $!;
print {$out} "\\begin{DoxyTable}{2}{}{}{1}\n",
    "\\SetCell{bg=\\tableheadbgcolor,font=\\bfseries}ID&",
    "\\SetCell{bg=\\tableheadbgcolor,font=\\bfseries}Title\\\\\n";
for my $i (1..130) {
    printf {$out} "\\SetCell{h}\\label{requirements_PPL-SPEC-%06d}\n\\Hypertarget{requirements_PPL-SPEC-%06d}PPL-SPEC-%06d &Title %d. ", $i, $i, $i, $i;
    # Fewer than 64 rows can already exceed the old regex register limit.
    print {$out} 'Long requirement text with complete relation metadata. ' x 12;
    if ($i == 1) {
        print {$out} "~\\newline\n~\\newline\nSatisfied by ";
        print {$out} join(', ', map { "\\doxylink{classExample_member}{Relation$_}" } 1..20);
        print {$out} ".~\\newline\n";
    }
    if ($i == 2) {
        # Current Doxygen places the relation list immediately after the
        # authoritative-contract line, without an extra blank line.
        print {$out} "~\\newline\n\\href{https://bugseng.com/ppl/requirements/}{Authoritative contract}.~\\newline\nSatisfied by ";
        print {$out} join(', ', map { "\\doxylink{classExample_member}{SingleRelation$_}" } 1..20);
        print {$out} ", \\doxylink{classExample_member}{\\texttt{café, λ}}";
        print {$out} ".~\\newline\n";
    }
    print {$out} "\\\\\n";
}
print {$out} "\\end{DoxyTable}\n";
PERL
"$PERL" - "$work/manual/longline.tex" <<'PERL'
open my $out, '>', shift or die $!;
print {$out} ('\\doxylink{classExample_member}{Example}' x 1000), "\n";
PERL
"$PERL" "$source_dir/fix_latex_manual.pl" "$work/manual"
"$PERL" - "$work/manual" <<'PERL'
use strict; use warnings;
my $dir = shift;
sub read_file { open my $f, '<', "$dir/$_[0]" or die $!; local $/; return <$f>; }
my $requirements = read_file('requirements.tex');
my $tables = () = $requirements =~ /\\begin\{PPLRequirementsTable\}/g;
$tables == 3 or die "Large requirement index not split into bounded tables\n";
my $ids = () = $requirements =~ /\\Hypertarget\{requirements_PPL-SPEC-/g;
$ids == 130 or die "Requirement index lost records\n";
my $continuations = () = $requirements =~ /% PPL requirement relation continuation/g;
$continuations >= 6 or die "A page-tall relation list was not continued\n";
my $relations = () = $requirements =~ /\\doxylink\{classExample_member\}\{Relation[0-9]+\}/g;
$relations == 20 or die "Relation continuation lost or duplicated links\n";
my $single_relations = () = $requirements =~ /\\doxylink\{classExample_member\}\{SingleRelation[0-9]+\}/g;
$single_relations == 20 or die "Single-break relation continuation lost or duplicated links\n";
index($requirements, '\doxylink{classExample_member}{\texttt{café, λ}}') >= 0
    or die "UTF-8 payload or nested comma in a relation was changed\n";
my $large = 0;
while ($requirements =~ /\\begin\{PPLRequirementsTable\}(.*?)\\end\{PPLRequirementsTable\}/gs) {
    my $body = $1;
    my $rows = () = $body =~ /\\label\{requirements_|% PPL requirement relation continuation/g;
    $rows <= 64 or die "Continuation exceeded the table row budget\n";
    $large = 1 if length($body) > 32768;
}
$large or die "The fixture did not exercise a table beyond the old register limit\n";
$requirements !~ /\\SetCell|\\begin\{DoxyTable\}/
    or die "Requirement index retained tabularray commands\n";
my $long = read_file('longline.tex');
length($_) <= 32768 or die "Generated input exceeds the line budget\n" for split /\n/, $long;
$long =~ s/%\n//g;
$long eq ('\\doxylink{classExample_member}{Example}' x 1000) . "\n"
    or die "Input-buffer wrapping changed the TeX token stream\n";
index(read_file('classLimits.tex'), '\hyperlink{limits_8hh_source_l00043}{43}') >= 0
    or die "Definition link was not repaired from source evidence\n";
my $related = read_file('classRelated.tex');
index($related, '\hyperlink{related_8cc_source_l00020}{20}') >= 0
    or die "Missing related-function definition was not repaired\n";
index($related, '\hyperlink{related_8cc_source_l00030}{30}') >= 0
    or die "Existing but incorrect related-function definition was not repaired\n";
my $summary = read_file('summary.tex');
index($summary, 'Unicode text: café λ.') >= 0
    or die "UTF-8 prose was changed\n";
$summary !~ /\\(?:Hypertarget|label)\{/ or die "Summary retained duplicate target\n";
index($summary, '\doxylink{classExample_member}{Example::\allowbreak{}nested\_\allowbreak{}type}') >= 0
    or die "Link target or C++ label damaged\n";
index($summary, '\texorpdfstring{Very\_\allowbreak{}Long::\allowbreak{}Printed\_\allowbreak{}Heading()}{Very\_Long::Printed\_Heading()}') >= 0
    or die "Printed heading did not wrap or PDF bookmark text was changed\n";
my $detail = read_file('classExample.tex');
index($detail, '\index{unchanged-sort-key@{Example::nested\_type}}') >= 0
    or die "Index sorting key or display was damaged\n";
index($detail, '\ppldisplaymath{x + y}') >= 0 or die "Display contents were changed\n";
$detail =~ /\\Hypertarget\{classExample_member\}\\index\{member\}/
    or die "Detailed contract lost its canonical target\n";
my $labels = () = $detail =~ /\\label\{classExample_member\}/g;
$labels == 1 or die "Detailed contract needs one label\n";
$detail !~ /\\Hypertarget\{example_8hh_source_l00042\}/
    or die "Source excerpt retained the full-file target\n";
read_file('example_8hh_source.tex') =~ /\\Hypertarget\{example_8hh_source_l00042\}/
    or die "Full source line lost its target\n";
my $ocaml = read_file('ocamldoc.tex');
index($ocaml, '\index{unchanged-ocaml-sort-key@{\texttt{ppl\_PIP\_Problem\_add\_to\_parameter\_space\_dimensions}}}') >= 0
    or die "OCaml index identifier or sorting key changed\n";
index($ocaml, '\hyperlink{index_OCaml_Interface_Overview}{interface overview}') >= 0
    or die "OCaml overview link is not internal\n";
index($ocaml, '\hyperlink{index_OCaml_Domain_Contracts}{domain operation contracts}') >= 0
    or die "OCaml contract link is not internal\n";
$ocaml !~ /\.\.\/index\.html/ or die "Relative HTML link in OCaml PDF\n";
index($ocaml, 'ppl_\allowbreak{}PIP_\allowbreak{}Problem_\allowbreak{}add_\allowbreak{}constraint') >= 0
    or die "OCaml signature cannot wrap at identifier boundaries\n";
my $prolog = read_file('prolog.tex');
index($prolog, '{\ttfamily\raggedright ppl\+\_\+Grid') >= 0
    or die "Prolog signature is not a wrapping paragraph\n";
index($prolog, '+Representation, +Overflow)\par}') >= 0
    or die "Prolog signature changed its parameters\n";
index($prolog, '\Hypertarget{prolog_source_l00012}00012') >= 0
    or die "Unlinked-source wrapping changed a source target or line number\n";
index($prolog, 'Native::\allowbreak{}unlinked\_\allowbreak{}identifier') >= 0
    or die "Unlinked source identifier cannot wrap\n";
index($prolog, '"ppl\_\allowbreak{}long\_\allowbreak{}predicate/3"') >= 0
    or die "Source string contents changed or cannot wrap\n";
index($prolog, '\hyperlink{classExample_member}{link\_\allowbreak{}label}') >= 0
    or die "Source hyperlink target changed\n";
my $refman = read_file('refman.tex');
index($refman, '\renewcommand{\theindex}{\pploriginalindex\phantomsection') >= 0
    or die "OCaml index anchor is outside its own page\n";
PERL
cp -R "$work/manual" "$work/once"
"$PERL" "$source_dir/fix_latex_manual.pl" "$work/manual"
diff -r "$work/once" "$work/manual"

# Invalid and escaping inputs must fail before any file is changed.
for invalid in missing escaping unbalanced unresolved ambiguous; do
  mkdir "$work/$invalid"
  case "$invalid" in
    ambiguous)
      printf '\\input{related_8cc_source}\n\\Hypertarget{classRelated_a0123456789abcdef0123456789abcdef}Definition at line \\doxymbox{\\hyperlink{related_8cc_source_l00999}{999}}.\n' >"$work/$invalid/refman.tex"
      cat >"$work/$invalid/related_8cc_source.tex" <<'EOF'
\DoxyCodeLine{\Hypertarget{related_8cc_source_l00020}\doxymbox{\hyperlink{namespaceExample_a0123456789abcdef0123456789abcdef}{00020}}\ First.}
\DoxyCodeLine{\Hypertarget{related_8cc_source_l00030}\doxymbox{\hyperlink{namespaceExample_a0123456789abcdef0123456789abcdef}{00030}}\ Second.}
EOF
      ;;
    missing) printf '\\input{absent}\n' >"$work/$invalid/refman.tex" ;;
    escaping) printf '\\input{../manual/summary}\n' >"$work/$invalid/refman.tex" ;;
    unresolved) printf '\\hyperlink{absent}{Unresolved}\n' >"$work/$invalid/refman.tex" ;;
    unbalanced) printf '\\hyperlink{target}{unclosed\n' >"$work/$invalid/refman.tex" ;;
  esac
  cp "$work/$invalid/refman.tex" "$work/original"
  if "$PERL" "$source_dir/fix_latex_manual.pl" "$work/$invalid" >"$work/error" 2>&1; then
    echo "Invalid LaTeX input accepted: $invalid" >&2
    exit 1
  fi
  cmp "$work/original" "$work/$invalid/refman.tex"
done

# Index formatting must not alter the sorting/display records written to
# .idx. Exercise the style separately from Doxygen's generation machinery.
if command -v pdflatex >/dev/null 2>&1 && command -v makeindex >/dev/null 2>&1; then
  mkdir "$work/index"
  cat >"$work/index/manual.tex" <<'EOF'
\documentclass{article}
\usepackage{hyperref}
\usepackage{makeidx}
\newcommand{\doxymbox}[1]{#1}
\providecommand{\+}{}
\usepackage{ppl-manual}
\makeindex
\begin{document}
Index fixture.
\index{sort-key@{Long\_Namespace::Long\_Container::Really\_Long\_Type}}
\index{ocaml-sort-key@{\texttt{ppl\_PIP\_Problem\_add\_to\_parameter\_space\_dimensions}}}
\printindex
\end{document}
EOF
  (
    cd "$work/index"
    TEXINPUTS=".:$source_dir:" pdflatex -halt-on-error -interaction=nonstopmode manual >first.log
    $FGREP 'sort-key@{Long\_Namespace::Long\_Container::Really\_Long\_Type}' manual.idx >/dev/null
    $FGREP 'ocaml-sort-key@{\texttt{ppl\_PIP\_Problem\_add\_to\_parameter\_space\_dimensions}}' manual.idx >/dev/null
    if $EGREP 'allowbreak|pplindexterm|penalty' manual.idx >/dev/null; then
      echo 'Formatting changed the index records' >&2
      exit 1
    fi
    makeindex manual.idx >makeindex.log 2>&1
    TEXINPUTS=".:$source_dir:" pdflatex -halt-on-error -interaction=nonstopmode manual >second.log
    if $FGREP 'Overfull \hbox' manual.log >/dev/null; then
      echo 'Long index label did not wrap' >&2
      exit 1
    fi
  )

  # Compile the large index, rather than only inspecting its rewritten TeX.
  # This exercises the old TeX Live/tabularray failure without depending on
  # Doxygen's other table environments or on a full library build.
  cp "$work/manual/requirements.tex" "$work/index/requirements.tex"
  cat >"$work/index/requirements-only.tex" <<'EOF'
\documentclass{article}
\usepackage[table]{xcolor}
\usepackage{hyperref}
\usepackage{makeidx}
\newcommand{\doxymbox}[1]{#1}
\providecommand{\+}{}
\newcommand{\doxylink}[2]{\hyperlink{#1}{#2}}
\newcommand{\Hypertarget}[1]{\hypertarget{#1}{}}
\newcommand{\tableheadbgcolor}{gray!20}
\usepackage{ppl-manual}
\DeclareUnicodeCharacter{03BB}{\ensuremath{\lambda}}
\begin{document}
\hypertarget{classExample_member}{Relation target.}
\input{requirements}
\end{document}
EOF
  (
    cd "$work/index"
    TEXINPUTS=".:$source_dir:" pdflatex -halt-on-error -interaction=nonstopmode \
      requirements-only >requirements-only-build.log || {
        cat requirements-only-build.log
        exit 1
      }
    test -s requirements-only.pdf
  )

  # Older tabularray uses fonts as table storage. A small process-local
  # font limit reproduces exhaustion without generating a full API manual.
  if command -v kpsewhich >/dev/null 2>&1 \
      && test -n "$(kpsewhich tabularray.sty)"; then
    cat >"$work/index/table-storage.tex" <<'EOF'
\documentclass{article}
\usepackage{tabularray}
\usepackage{hyperref}
\usepackage{makeidx}
\newcommand{\doxymbox}[1]{#1}
\providecommand{\+}{}
\usepackage{ppl-manual}
\newcommand{\pplremembertablekeys}{}
\newcommand{\pplchecktablekeys}{}
\ExplSyntaxOn
\bool_lazy_and:nnT
  { \cs_if_exist_p:N \g_tblr_level_int }
  {
    \bool_lazy_or_p:nn
      { \cs_if_exist_p:N \g__tblr_data_cell_count_tl }
      { \cs_if_exist_p:N \c__tblr_data_cell_count_tl }
  }
  {
    \int_new:N \l__ppl_test_table_keys_int
    \cs_new:Npn \__ppl_test_table_keys:
      {
        \clist_count:c { g__tblr_text_1_clist }
        + \clist_count:c { g__tblr_hline_1_clist }
        + \clist_count:c { g__tblr_vline_1_clist }
        + \clist_count:c { g__tblr_outer_1_clist }
      }
    \cs_set_protected:Npn \pplremembertablekeys
      { \int_set:Nn \l__ppl_test_table_keys_int { \__ppl_test_table_keys: } }
    \cs_set_protected:Npn \pplchecktablekeys
      {
        \int_compare:nNnF { \__ppl_test_table_keys: }
          = { \l__ppl_test_table_keys_int }
          {
            \PackageError{table-storage}{Per-table~bookkeeping~accumulated}
              {Identical~tables~must~not~retain~keys~from~earlier~tables.}
          }
      }
  }
\ExplSyntaxOff
\begin{document}
\begin{tblr}{|l|l|}
\SetCell[c=2]{l} Span &\\
LeftBefore & RightBefore\\
\end{tblr}\par
\begin{tblr}{|l|l|}
LeftAfter & RightAfter\\
LowerLeft & LowerRight\\
\end{tblr}\par
\begin{tblr}{lll}
Direction & Parameter & Description\\
in & alpha & ThreeColumns\\
\end{tblr}\par
\begin{tblr}{|l|l|}
OuterLeft & {\begin{tblr}{ll} InnerLeft & InnerRight\\ \end{tblr}}\\
OuterLower & OuterRight\\
\end{tblr}\par
\begin{tblr}{ll}StorageProbe & Stable\\ \end{tblr}\par
\pplremembertablekeys
EOF
    "$PERL" -e 'print "\\begin{tblr}{ll}parameter & description \\\\ \\end{tblr}\\par\n" x 100' \
      >>"$work/index/table-storage.tex"
    printf '%s\n' '\pplchecktablekeys' '\end{document}' >>"$work/index/table-storage.tex"
    (
      cd "$work/index"
      font_max=100 TEXINPUTS=".:$source_dir:" \
        pdflatex -halt-on-error -interaction=nonstopmode table-storage >table-storage-build.log || {
          cat table-storage-build.log
          exit 1
        }
      test -s table-storage.pdf
      if command -v pdftotext >/dev/null 2>&1; then
        pdftotext table-storage.pdf table-storage.txt
        for marker in RightAfter ThreeColumns InnerRight OuterRight; do
          $FGREP "$marker" table-storage.txt >/dev/null
        done
        test "$($FGREP -c description table-storage.txt)" = 100
      fi
    )
  fi
fi

# Exercise the configured PDF recipe: the limits apply only to its process
# and command-line overrides reach the TeX executable.
mkdir "$work/bin" "$work/build"
cat >"$work/bin/pdflatex" <<'EOF'
#!/bin/sh
printf '%s %s\n' "$pool_size" "$max_strings" > limits
touch manual.pdf
EOF
chmod +x "$work/bin/pdflatex"
printf 'PDF recipe fixture\n' >"$work/build/manual.tex"
(
  cd "$work/build"
  PATH="$work/bin:$PATH" "$MAKE" -f "$abs_builddir/Makefile" \
    PPL_TEX_POOL_SIZE=12345678 PPL_TEX_MAX_STRINGS=123456 manual.pdf
  test "`cat limits`" = '12345678 123456'
)
printf 'LaTeX canonical targets, wrapping, idempotence, invalid inputs and process-local limits passed\n'

#!/bin/sh
# Check interface generation with empty and nonempty domain selections.
# Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
#
# The PPL is free software; you can redistribute it and/or modify it
# under the terms of the GNU Affero General Public License as published by
# the Free Software Foundation; version 3 of the License only.
#
# The PPL is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
# License for more details.
#
# You should have received a copy of the GNU Affero General Public License
# along with this program; if not, see <https://www.gnu.org/licenses/>.
#
# For the most up-to-date information see the Parma Polyhedra Library
# site: https://bugseng.com/ppl .

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu
case "$#:${4-}" in
  3:) check_documentation=no ;;
  4:--check-documentation) check_documentation=yes ;;
  *) echo 'Expected source build m4 [--check-documentation]' >&2; exit 2 ;;
esac

source_dir=$(cd "$1" && pwd)
build_dir=$(cd "$2" && pwd)
m4=$3
work_dir=$build_dir/interfaces/check-instantiations.$$
umask 077
mkdir "$work_dir"
trap 'rm -rf "$work_dir"' 0
trap 'exit 1' 1 2 3 15

fail() {
  echo "Interface instantiations ($selection): $*" >&2
  exit 1
}

# Bound the increasing indices used by the generators, so a regression in
# an empty-range loop fails promptly without needing a timeout utility.
cat >"$work_dir/bounded.m4" <<'EOF'
m4_define(`m4_test_incr', m4_defn(`m4_incr'))m4_dnl
m4_define(`m4_incr', `m4_ifelse(m4_eval(($1) > 1000), 1,
  `m4_errprint(`generator index exceeded test limit
')m4_m4exit(1)', `m4_test_incr($1)')')m4_dnl
EOF

generate() {
  if ! (cd "$case_dir" && "$m4" --prefix-builtin \
      -I"$source_dir/interfaces" -I"$source_dir/interfaces/C" \
      -I"$source_dir/interfaces/OCaml" -I"$source_dir/interfaces/Java" \
      -I"$source_dir/interfaces/Java/jni" \
      -I"$source_dir/interfaces/Java/parma_polyhedra_library" \
      -I"$source_dir/interfaces/Prolog" \
      "$work_dir/bounded.m4" "$1") >"$case_dir/output" \
      2>"$case_dir/diagnostics"; then
    cat "$case_dir/diagnostics" >&2
    fail "generation failed: $1"
  fi
  if test -s "$case_dir/diagnostics"; then
    cat "$case_dir/diagnostics" >&2
    fail "generation produced diagnostics: $1"
  fi
}

cat >"$work_dir/helpers.m4" <<'EOF'
m4_define(`dnl', `m4_dnl')m4_dnl
m4_divert(-1)m4_dnl
m4_include(`ppl_interface_generator_c_procedure_generators.m4')
m4_initialize_all
m4_divert(0)m4_dnl
count=m4_num_classes
grid=m4_get_class_counter(`Grid')
grid_interface=m4_get_interface_name_counter(`Grid')
friends=m4_ifelse(m4_num_classes, 0, `m4_all_friends(interface)')
m4_define(`i', `saved')m4_dnl
empty=m4_forloop(`i', 1, 0, `unexpected')
range=m4_forloop(`i', 2, 4, `[i]')
nested=m4_forloop(`i', 1, 2, `m4_forloop(`i', 2, 3, `[i]')[i]')
restored=i
EOF

if test "$check_documentation" = yes; then
cat >"$work_dir/documentation-names.m4" <<'EOF'
m4_define(`dnl', `m4_dnl')m4_dnl
m4_divert(-1)m4_dnl
m4_include(`ppl_interface_generator_prolog_dox.m4')
m4_divert(0)m4_dnl
DOCUMENTATION_NAMES_BEGIN
c=m4_PPL_domain2text(`C_Polyhedron')
nnc=m4_PPL_domain2text(`NNC_Polyhedron')
grid=m4_plural(m4_PPL_domain2text(`Grid'))
box=m4_plural(m4_PPL_domain2text(`Rational_Box'))
octagons=m4_plural(m4_PPL_domain2text(`Octagonal_Shape'))
c_powerset=m4_PPL_domain2text(`Pointset_Powerset_C_Polyhedron')
nnc_powerset=m4_PPL_domain2text(`Pointset_Powerset_NNC_Polyhedron')
c_powersets=m4_plural(m4_PPL_domain2text(`Pointset_Powerset_C_Polyhedron'))
DOCUMENTATION_NAMES_END
EOF

fi

for selection in none Grid Polyhedron@Grid; do
  case_dir=$work_dir/$selection
  mkdir "$case_dir"
  case $selection in
    none) classes=; count=0; grid= ;;
    Grid) classes=$selection; count=1; grid=1 ;;
    *) classes=$selection; count=2; grid=2 ;;
  esac
  printf '%s\n' \
    "m4_define(\`m4_interface_classes_names', \`$classes')" \
    "m4_define(\`m4_cplusplus_classes_names', \`$classes')" \
    >"$case_dir/ppl_interface_instantiations.m4"
  generate "$work_dir/helpers.m4"
  cat >"$case_dir/expected" <<EOF
count=$count
grid=$grid
grid_interface=$grid
friends=
empty=
range=[2][3][4]
nested=[2][3][1][2][3][2]
restored=saved
EOF
  if ! cmp "$case_dir/expected" "$case_dir/output"; then
    cat "$case_dir/output" >&2
    fail "class initialization or loop helpers returned unexpected output"
  fi

  if test "$check_documentation" = yes; then
    generate "$work_dir/documentation-names.m4"
    sed -n '/^DOCUMENTATION_NAMES_BEGIN$/,/^DOCUMENTATION_NAMES_END$/p' \
      "$case_dir/output" \
      | sed '1d; $d; s/=[ 	]*/=/' >"$case_dir/names"
    cat >"$case_dir/expected" <<'EOF'
c=c polyhedron
nnc=nnc polyhedron
grid=grids
box=rational boxes
octagons=octagonal shapes
c_powerset=pointset powerset of C polyhedra
nnc_powerset=pointset powerset of NNC polyhedra
c_powersets=pointset powersets of C polyhedra
EOF
    if ! cmp "$case_dir/expected" "$case_dir/names"; then
      cat "$case_dir/output" >&2
      fail "documentation domain names returned unexpected output"
    fi
  fi

  while read -r generator grid_pattern; do
    case $generator in
      Prolog/ppl_interface_generator_prolog_dox.m4)
        test "$check_documentation" = yes || continue ;;
    esac
    generate "$source_dir/interfaces/$generator"
    if test "$count" = 0; then
      if $GREP "$grid_pattern" "$case_dir/output" >/dev/null; then
        fail "unselected Grid domain generated by $generator"
      fi
    elif ! $GREP "$grid_pattern" "$case_dir/output" >/dev/null; then
      fail "selected Grid domain missing from $generator"
    fi
  done <<'EOF'
C/ppl_interface_generator_c_h.m4 ^PPL_TYPE_DECLARATION(Grid)
C/ppl_interface_generator_c_hh_files.m4 ^___BEGIN_OF_FILE___ ppl_c_Grid.hh
C/ppl_interface_generator_c_cc_files.m4 ^___BEGIN_OF_FILE___ ppl_c_Grid.cc
OCaml/ppl_interface_generator_ocaml_ml.m4 ^type grid$
OCaml/ppl_interface_generator_ocaml_mli.m4 ^type grid$
OCaml/ppl_interface_generator_ocaml_hh_files.m4 ^___BEGIN_OF_FILE___ ppl_ocaml_Grid.hh
OCaml/ppl_interface_generator_ocaml_cc_files.m4 ^___BEGIN_OF_FILE___ ppl_ocaml_Grid.cc
Java/parma_polyhedra_library/ppl_interface_generator_java_classes_java.m4 ^___BEGIN_OF_FILE___ Grid.java
Java/jni/ppl_interface_generator_java_classes_cc_files.m4 ^___BEGIN_OF_FILE___ ppl_java_Grid.cc
Prolog/ppl_interface_generator_prolog_hh_files.m4 ^___BEGIN_OF_FILE___ ppl_prolog_Grid.hh
Prolog/ppl_interface_generator_prolog_cc_files.m4 ^___BEGIN_OF_FILE___ ppl_prolog_Grid.cc
Prolog/ppl_interface_generator_prolog_dox.m4 Grid_predicates
Prolog/SWI/ppl_interface_generator_swiprolog_cc.m4 PL_EXTENSION_ENTRY(ppl_new_Grid_from_space_dimension,
EOF
  echo "Interface instantiations: $selection passed"
done

#!/bin/sh
# Check interface capability filtering and powerset widening.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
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

set -eu
case "$#:${4-}" in
  3:) prolog_documentation_generator= ;;
  4:--check-documentation)
    prolog_documentation_generator=Prolog/ppl_interface_generator_prolog_dox.m4 ;;
  *) echo 'Expected source build m4 [--check-documentation]' >&2; exit 2 ;;
esac
: "${GREP:=grep}"
: "${EGREP:=$GREP -E}"

# Configure variables may contain a command and arguments.  A failed tool
# must not satisfy a negative assertion merely because it found no match.
checked_grep() {
  grep_command=$1
  shift
  grep_status=0
  (set -f; $grep_command "$@") || grep_status=$?
  case $grep_status in
    0|1) return "$grep_status" ;;
    *) echo "Generator capabilities: $grep_command failed ($grep_status)" >&2
       exit "$grep_status" ;;
  esac
}
match() { checked_grep "$GREP" "$@"; }
match_ere() { checked_grep "$EGREP" "$@"; }
source_dir=$(cd "$1" && pwd)
build_dir=$(cd "$2" && pwd)
m4=$3
work_dir=$build_dir/interfaces/check-capabilities.$$
umask 077
mkdir "$work_dir"
trap 'rm -rf "$work_dir"' 0
trap 'exit 1' 1 2 3 15

generate() {
  (cd "$case_dir" && "$m4" --prefix-builtin \
    -I"$source_dir/interfaces" -I"$source_dir/interfaces/C" \
    -I"$source_dir/interfaces/Java" \
    -I"$source_dir/interfaces/Java/parma_polyhedra_library" \
    -I"$source_dir/interfaces/Java/jni" \
    -I"$source_dir/interfaces/Java/tests" \
    -I"$source_dir/interfaces/OCaml" \
    -I"$source_dir/interfaces/Prolog" \
    -I"$source_dir/interfaces/Prolog/tests" \
    -I"$source_dir/interfaces/Prolog/Ciao" \
    -I"$source_dir/interfaces/Prolog/GNU" \
    -I"$source_dir/interfaces/Prolog/SICStus" \
    -I"$source_dir/interfaces/Prolog/SWI" \
    -I"$source_dir/interfaces/Prolog/XSB" \
    -I"$source_dir/interfaces/Prolog/YAP" "$1") \
    >"$case_dir/output" 2>"$case_dir/diagnostics"
}

generate_checked() {
  if ! generate "$1" || test -s "$case_dir/diagnostics"; then
    cat "$case_dir/diagnostics" >&2
    exit 1
  fi
}

check_prolog_ranking_dependencies() {
  case $selection in
    rational-powerset|powersets)
      match 'Pointset_Powerset_Rational_Box_BHZ03_CC76_CC76' "$case_dir/output" >/dev/null ;;
  esac
  if match_ere 'Pointset_Powerset_(Z_Box|Uint8_Box)_BHZ03' "$case_dir/output" >/dev/null; then
    echo 'Uncertified box widening was generated' >&2
    exit 1
  fi
  if test "$selection" = powersets; then
    for name in \
      ppl_all_affine_ranking_functions_MS_Grid \
      ppl_all_affine_ranking_functions_PR_Grid \
      ppl_all_affine_quasi_ranking_functions_MS_Grid; do
      for suffix in '' _2; do
        if ! match_ere "$name$suffix([^_[:alnum:]]|$)" "$case_dir/output" >/dev/null; then
          echo "Prolog omitted $name$suffix ($selection, $generator)" >&2
          exit 1
        fi
      done
    done
  elif match_ere 'ppl_all_affine_(quasi_)?ranking_functions_' \
       "$case_dir/output" >/dev/null; then
    echo 'Prolog generated ranking-function polyhedra without their interface' >&2
    exit 1
  fi
  if test "$selection" != none && test "$selection" != isolated-powersets && test "$selection" != rational-powerset; then
    for name in \
      ppl_termination_test_MS_Grid ppl_termination_test_PR_Grid \
      ppl_one_affine_ranking_function_MS_Grid \
      ppl_one_affine_ranking_function_PR_Grid; do
      for suffix in '' _2; do
        if ! match_ere "$name$suffix([^_[:alnum:]]|$)" "$case_dir/output" >/dev/null; then
          echo "Prolog omitted $name$suffix ($selection, $generator)" >&2
          exit 1
        fi
      done
    done
  fi
}

check_powerset_constructors() {
  if match 'm4_interface_class' "$case_dir/output" >/dev/null; then
    echo 'Unresolved interface name in generated Prolog code' >&2
    exit 1
  fi
  case $selection in
    partition) domains=NNC_Polyhedron ;;
    rational-powerset) domains=Rational_Box ;;
    isolated-powersets|powersets) domains='C_Polyhedron NNC_Polyhedron Grid' ;;
    *) return ;;
  esac
  for domain in $domains; do
    class=Pointset_Powerset_$domain
    for suffix in '' _with_complexity; do
      match_ere "ppl_new_${class}_from_${class}${suffix}([^_[:alnum:]]|$)" \
        "$case_dir/output" >/dev/null
      source_constructor="ppl_new_${class}_from_${domain}${suffix}([^_[:alnum:]]|$)"
      if test "$selection" = powersets; then
        match_ere "$source_constructor" "$case_dir/output" >/dev/null
      elif match_ere "$source_constructor" "$case_dir/output" >/dev/null; then
        echo 'Powerset constructor uses an unselected source interface' >&2
        exit 1
      fi
    done
  done
}

cat >"$work_dir/java-schemas.m4" <<'EOF'
m4_define(`dnl', `m4_dnl')m4_dnl
m4_divert(-1)m4_dnl
m4_include(`ppl_interface_generator_java_procedure_generators.m4')
m4_initialize_all
m4_divert(0)m4_dnl
COMMON_BEGIN
m4_common_procedure_list
COMMON_END
JAVA_BEGIN
m4_procedure_list
JAVA_END
EOF

for selection in none Grid partition isolated-powersets rational-powerset powersets; do
  case_dir=$work_dir/$selection
  mkdir "$case_dir"
  case $selection in
    none) classes=; cpp_classes= ;;
    Grid) classes=Grid; cpp_classes=Grid ;;
    partition)
      classes='Grid@BD_Shape_int8_t@Pointset_Powerset_NNC_Polyhedron'
      cpp_classes='Grid@BD_Shape<int8_t>@Pointset_Powerset<NNC_Polyhedron>' ;;
    isolated-powersets)
      classes='Pointset_Powerset_C_Polyhedron@Pointset_Powerset_NNC_Polyhedron@Pointset_Powerset_Grid'
      cpp_classes='Pointset_Powerset<C_Polyhedron>@Pointset_Powerset<NNC_Polyhedron>@Pointset_Powerset<Grid>' ;;
    rational-powerset)
      classes='Pointset_Powerset_Rational_Box'
      cpp_classes='Pointset_Powerset<Rational_Box>' ;;
    powersets)
      classes='Polyhedron@Grid@Rational_Box@Pointset_Powerset_C_Polyhedron@Pointset_Powerset_NNC_Polyhedron@Pointset_Powerset_Grid@Pointset_Powerset_Rational_Box@Pointset_Powerset_Z_Box@Pointset_Powerset_Uint8_Box'
      cpp_classes='Polyhedron@Grid@Rational_Box@Pointset_Powerset<C_Polyhedron>@Pointset_Powerset<NNC_Polyhedron>@Pointset_Powerset<Grid>@Pointset_Powerset<Rational_Box>@Pointset_Powerset<Z_Box>@Pointset_Powerset<Uint8_Box>' ;;
  esac
  printf '%s\n' \
    "m4_define(\`m4_interface_classes_names', \`$classes')" \
    "m4_define(\`m4_cplusplus_classes_names', \`$cpp_classes')" \
    >"$case_dir/ppl_interface_instantiations.m4"
  generate_checked "$work_dir/java-schemas.m4"
  sed -n '/^COMMON_BEGIN$/,/^COMMON_END$/p' "$case_dir/output" \
    >"$case_dir/common"
  sed -n '/^JAVA_BEGIN$/,/^JAVA_END$/p' "$case_dir/output" \
    >"$case_dir/java"
  match '_with_tokens/' "$case_dir/common" >/dev/null
  if match '_with_tokens/' "$case_dir/java" >/dev/null; then
    echo 'Java retained separate token schemas' >&2
    exit 1
  fi
  for schema in \
    'ppl_@CLASS@_@WIDEN@_widening_assign/2' \
    'ppl_@CLASS@_widening_assign/2' \
    'ppl_@CLASS@_@LIMITEDBOUNDED@_@WIDENEXPN@_extrapolation_assign/3' \
    'ppl_@CLASS@_@EXTRAPOLATION@_extrapolation_assign/2'; do
    match "$schema" "$case_dir/java" >/dev/null
  done
  for generator in \
    Prolog/ppl_interface_generator_prolog_hh_files.m4 \
    Prolog/ppl_interface_generator_prolog_cc_files.m4 \
    $prolog_documentation_generator; do
    generate_checked "$source_dir/interfaces/$generator"
    check_powerset_constructors
    check_prolog_ranking_dependencies
    if match 'BHZ03_.*_widening_assign_with_tokens' "$case_dir/output" >/dev/null; then
      echo 'Prolog generated unsupported BHZ03 token predicates' >&2
      exit 1
    fi
    if test "$selection" = powersets; then
      match 'Pointset_Powerset_C_Polyhedron' "$case_dir/output" >/dev/null
      match 'Pointset_Powerset_NNC_Polyhedron' "$case_dir/output" >/dev/null
      match 'Pointset_Powerset_Grid' "$case_dir/output" >/dev/null
      match 'Pointset_Powerset_Rational_Box' "$case_dir/output" >/dev/null
      # Every powerset widening names its algorithm and disjunct widening;
      # an unqualified default cannot supply a matching certificate.
      match 'ppl_Pointset_Powerset_[A-Za-z0-9_]*_widening_assign' \
        "$case_dir/output" >"$case_dir/powerset-widenings" || :
      if match -v '_BHZ03_' "$case_dir/powerset-widenings" >/dev/null; then
        echo 'An implicit powerset widening default was generated' >&2
        exit 1
      fi
      match 'Pointset_Powerset_C_Polyhedron_BHZ03_H79_H79' \
        "$case_dir/output" >/dev/null
      match 'Pointset_Powerset_NNC_Polyhedron_BGP99_H79' \
        "$case_dir/output" >/dev/null
    fi
  done
  # Execute the actual system wrapper generators for all six engines.
  # Their shared delimiter must fully expand names and schema placeholders.
  for generator in \
    Ciao/ppl_interface_generator_ciao_pl.m4 \
    GNU/ppl_interface_generator_gprolog_pl.m4 \
    SICStus/ppl_interface_generator_sicstus_sd_cc.m4 \
    SWI/ppl_interface_generator_swiprolog_cc.m4 \
    XSB/ppl_interface_generator_xsb_hh.m4 \
    YAP/ppl_interface_generator_yap_cc.m4; do
    generate_checked "$source_dir/interfaces/Prolog/$generator"
    check_powerset_constructors
    check_prolog_ranking_dependencies
    for placeholder in CLASS WIDEN DISJUNCT A_DISJUNCT EXTRAPOLATION; do
      if match "@$placeholder" "$case_dir/output" >/dev/null; then
        echo 'Unexpanded Prolog system schema delimiter' >&2
        exit 1
      fi
    done
    if test "$selection" = powersets; then
      match 'ppl_Pointset_Powerset_C_Polyhedron_BHZ03_H79_H79_widening_assign' \
        "$case_dir/output" >/dev/null
      match 'ppl_Pointset_Powerset_NNC_Polyhedron_BGP99_H79_extrapolation_assign' \
        "$case_dir/output" >/dev/null
      match 'ppl_Pointset_Powerset_Rational_Box_BHZ03_CC76_CC76_widening_assign' \
        "$case_dir/output" >/dev/null
    fi
  done
  # Typed bindings must not expose an unselected disjunct/result type.
  for generator in \
    C/ppl_interface_generator_c_h.m4 \
    C/ppl_interface_generator_c_cc_files.m4 \
    Java/parma_polyhedra_library/ppl_interface_generator_java_classes_java.m4 \
    Java/jni/ppl_interface_generator_java_classes_cc_files.m4 \
    Java/tests/ppl_interface_generator_java_test_java.m4 \
    OCaml/ppl_interface_generator_ocaml_ml.m4 \
    OCaml/ppl_interface_generator_ocaml_mli.m4 \
    OCaml/ppl_interface_generator_ocaml_cc_files.m4; do
    generate_checked "$source_dir/interfaces/$generator"
    case $selection in
      rational-powerset|powersets)
        match_ere 'BHZ03(_|_1)CC76(_|_1)CC76' "$case_dir/output" >/dev/null ;;
    esac
    if match_ere 'Pointset_Powerset_(Z_Box|Uint8_Box)_BHZ03' "$case_dir/output" >/dev/null; then
      echo 'Uncertified box widening was generated' >&2
      exit 1
    fi
    if match -i 'm4_interface_class' "$case_dir/output" >/dev/null; then
      echo "Unresolved typed interface name in $generator" >&2
      exit 1
    fi
    case $selection in
      partition|isolated-powersets|rational-powerset)
        if match_ere '(_get_disjunct|_add_disjunct|_iterator_dereference|_const_iterator_dereference| get_disjunct\(| add_disjunct\(|_get_1disjunct|_add_1disjunct)' \
            "$case_dir/output" >/dev/null; then
          echo "Typed disjunct API without its source interface in $generator" >&2
          exit 1
        fi ;;
    esac
    case $generator in
      OCaml/*)
        if test "$selection" != powersets && \
            match_ere 'ppl_all_affine_(quasi_)?ranking_functions_' \
              "$case_dir/output" >/dev/null; then
          echo "OCaml ranking result without Polyhedron in $generator" >&2
          exit 1
        fi
        if test "$selection" = powersets; then
          match 'ppl_all_affine_ranking_functions_MS_Grid' \
            "$case_dir/output" >/dev/null
        fi ;;
    esac
  done
  generator=Prolog/tests/ppl_interface_generator_prolog_generated_test_pl.m4
  generate_checked "$source_dir/interfaces/$generator"
  check_powerset_constructors
  awk -f "$source_dir/interfaces/Prolog/tests/check_test_bodies.awk" \
    "$case_dir/output" >&2
  if test "$selection" = partition; then
    match '^ppl_BD_Shape_int8_t_linear_partition_4_test :-' \
      "$case_dir/output" >/dev/null
    if match 'ppl_Polyhedron_' "$case_dir/output" >/dev/null; then
      echo 'Partition test requires an unselected Polyhedron interface' >&2
      exit 1
    fi
  fi
  check_prolog_ranking_dependencies
  echo "Generator capabilities: $selection passed"
done

# Force an unsigned-box certificate substitution excluded from the schemas.
# Its boundaries cannot represent the signed stopping points in order.
cat >"$work_dir/unsupported-box.m4" <<'EOF'
m4_define(`dnl', `m4_dnl')m4_dnl
m4_divert(-1)m4_dnl
m4_include(`ppl_interface_generator_java_procedure_generators.m4')
m4_initialize_all
m4_divert(0)m4_dnl
m4_replace_one_pattern_in_string(
  m4_get_interface_name_counter(`Pointset_Powerset_Uint8_Box'),
  `@A_DISJUNCT_WIDEN@_Certificate', `disjunct_widen')
EOF
if generate "$work_dir/unsupported-box.m4"; then
  echo 'Unexported Box binding certificate substitution unexpectedly succeeded' >&2
  exit 1
fi
match 'Certified powerset-box widening is only exposed for Rational_Box\.' \
  "$case_dir/diagnostics" >/dev/null
echo 'Generator capabilities: unexported Box binding certificate rejected'

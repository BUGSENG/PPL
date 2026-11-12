#!/bin/sh
# Check new-operation exports across selected interfaces and generator forms.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
set -eu
case "$#:${4-}" in
  3:) check_documentation=no ;;
  4:--check-documentation) check_documentation=yes ;;
  *) echo 'Expected source build m4 [--check-documentation]' >&2; exit 2 ;;
esac
prolog_documentation_generator=
if test "$check_documentation" = yes; then
  prolog_documentation_generator=Prolog/ppl_interface_generator_prolog_dox.m4
fi
: "${GREP:=grep}"
: "${EGREP:=$GREP -E}"
source_dir=$(cd "$1" && pwd)
build_dir=$(cd "$2" && pwd)
m4=$3
work_dir=$build_dir/interfaces/check-new-operations.$$
umask 077
mkdir "$work_dir"
trap 'rm -rf "$work_dir"' 0
trap 'exit 1' 1 2 3 15
for selection in none grid powerset polyhedron mixed; do
  case $selection in
    none) classes=; cpp=; expected=no ;;
    grid) classes=Grid; cpp=Grid; expected=no ;;
    powerset) classes=Pointset_Powerset_NNC_Polyhedron; cpp='Pointset_Powerset<NNC_Polyhedron>'; expected=no ;;
    polyhedron) classes=Polyhedron; cpp=Polyhedron; expected=yes ;;
    mixed) classes='Grid@Polyhedron'; cpp=$classes; expected=yes ;;
  esac
  case_dir=$work_dir/$selection
  mkdir "$case_dir"
  printf '%s\n' \
    "m4_define(\`m4_interface_classes_names', \`$classes')" \
    "m4_define(\`m4_cplusplus_classes_names', \`$cpp')" \
    >"$case_dir/ppl_interface_instantiations.m4"
  for generator in \
    C/ppl_interface_generator_c_h.m4 \
    C/ppl_interface_generator_c_cc_files.m4 \
    Java/parma_polyhedra_library/ppl_interface_generator_java_classes_java.m4 \
    Java/jni/ppl_interface_generator_java_classes_cc_files.m4 \
    Java/tests/ppl_interface_generator_java_test_java.m4 \
    OCaml/ppl_interface_generator_ocaml_ml.m4 \
    OCaml/ppl_interface_generator_ocaml_mli.m4 \
    OCaml/ppl_interface_generator_ocaml_cc_files.m4 \
    OCaml/tests/ppl_interface_generator_ocaml_test_ml.m4 \
    Prolog/ppl_interface_generator_prolog_hh_files.m4 \
    Prolog/ppl_interface_generator_prolog_cc_files.m4 \
    $prolog_documentation_generator \
    Prolog/Ciao/ppl_interface_generator_ciao_pl.m4 \
    Prolog/GNU/ppl_interface_generator_gprolog_pl.m4 \
    Prolog/YAP/ppl_interface_generator_yap_cc.m4 \
    Prolog/SWI/ppl_interface_generator_swiprolog_cc.m4 \
    Prolog/SICStus/ppl_interface_generator_sicstus_sd_cc.m4 \
    Prolog/XSB/ppl_interface_generator_xsb_cc.m4 \
    Prolog/tests/ppl_interface_generator_prolog_generated_test_pl.m4; do
    (cd "$case_dir" && "$m4" --prefix-builtin \
      -I"$source_dir/interfaces" -I"$source_dir/interfaces/C" \
      -I"$source_dir/interfaces/Java" -I"$source_dir/interfaces/Java/parma_polyhedra_library" \
      -I"$source_dir/interfaces/Java/jni" -I"$source_dir/interfaces/Java/tests" \
      -I"$source_dir/interfaces/OCaml" -I"$source_dir/interfaces/OCaml/tests" \
      -I"$source_dir/interfaces/Prolog" -I"$source_dir/interfaces/Prolog/tests" \
      -I"$source_dir/interfaces/Prolog/SWI" -I"$source_dir/interfaces/Prolog/SICStus" \
      -I"$source_dir/interfaces/Prolog/XSB" -I"$source_dir/interfaces/Prolog/Ciao" \
      -I"$source_dir/interfaces/Prolog/GNU" -I"$source_dir/interfaces/Prolog/YAP" \
      "$source_dir/interfaces/$generator") >"$case_dir/output" 2>"$case_dir/diagnostics"
    if test -s "$case_dir/diagnostics"; then cat "$case_dir/diagnostics" >&2; exit 1; fi
    # Compare endpoint names, not a generic test switch's operation strings.
    sed 's/_1/_/g' "$case_dir/output" >"$case_dir/normalized"
    for operation in minkowski_sum_assign time_elapse_assign_with_generators contains_integer_point_in_dimensions HH95_extrapolation_assign HPW01_extrapolation_assign refine_with_chvatal_cuts; do
      case $generator in
        Java/parma_polyhedra_library/*) pattern="native .* $operation[ (]" ;;
        Java/jni/*) pattern="Java_parma_polyhedra_library_(C_)?Polyhedron_${operation}[ (]?$" ;;
        *) pattern="ppl_(C_)?Polyhedron_${operation}([^[:alnum:]_]|$)" ;;
      esac
      # Generated tests append arity/test suffixes to their predicate names.
      case $generator in *tests*) pattern="ppl_(C_)?Polyhedron_${operation}" ;; esac
      status=0
      # Configure may select a command plus arguments (for example ggrep -E).
      (set -f; $EGREP "$pattern" "$case_dir/normalized") >/dev/null || status=$?
      case $status in 0|1) ;; *) exit "$status" ;; esac
      if { test "$expected" = yes && test "$status" != 0; } ||
         { test "$expected" = no && test "$status" = 0; }; then
        echo "New operations: $selection: $generator: $operation: expected $expected" >&2
        exit 1
      fi
    done
    case $generator in
      Prolog/Ciao/*|Prolog/GNU/*|Prolog/YAP/*|Prolog/SWI/*|Prolog/SICStus/*|Prolog/XSB/*)
        (set -f; $GREP 'ppl_is_mixed_integer_satisfiable' "$case_dir/output") >/dev/null || {
          echo "Standalone feasibility missing: $selection: $generator" >&2; exit 1;
        } ;;
    esac
    case $generator in
      Java/parma_polyhedra_library/*)
        awk '
          /___BEGIN_OF_FILE___/ { file=$2 }
          /native void (HH95_extrapolation_assign|HPW01_extrapolation_assign|refine_with_chvatal_cuts)/ {
            if (file != "C_Polyhedron.java") exit 1
          }
        ' "$case_dir/output" || { echo "Closed operation exported outside C_Polyhedron" >&2; exit 1; } ;;
    esac
  done
  echo "New operations: $selection passed"
done

#!/bin/sh
# Check the supported conversions between selected composite interfaces.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
set -eu
: "${GREP:=grep}"
: "${EGREP:=$GREP -E}"
source_dir=$(cd "$1" && pwd)
build_dir=$(cd "$2" && pwd)
m4=$3
work_dir=$build_dir/interfaces/check-composites.$$
umask 077
mkdir "$work_dir"
trap 'rm -rf "$work_dir"' 0
trap 'exit 1' 1 2 3 15

check_name() {
  target=$1
  origin=$2
  expected=$3
  for complexity in plain complex; do
    case $generator in
      Java/parma_polyhedra_library/*)
        pattern="public $target($origin y"
        if test "$complexity" = plain; then pattern="$pattern)"
        else pattern="$pattern, Complexity_Class"; fi
        mode=F ;;
      Java/jni/*)
        jtarget=$(printf '%s\n' "$target" | sed 's/_/_1/g')
        jorigin=$(printf '%s\n' "$origin" | sed 's/_/_1/g')
        pattern="Java_parma_1polyhedra_1library_${jtarget}_build_1cpp_1object__Lparma_1polyhedra_1library_${jorigin}_2"
        if test "$complexity" = complex; then
          pattern="${pattern}Lparma_1polyhedra_1library_Complexity_1Class_2"
        fi
        pattern="$pattern$"
        mode=E ;;
      *)
        pattern="ppl_new_${target}_from_${origin}"
        if test "$complexity" = complex; then pattern="${pattern}_with_complexity"; fi
        pattern="$pattern([^[:alnum:]_]|$)"
        mode=E ;;
    esac
    status=0
    case $mode in
      E) (set -f; $EGREP "$pattern" "$case_dir/output") >/dev/null || status=$? ;;
      F) (set -f; $GREP -F "$pattern" "$case_dir/output") >/dev/null || status=$? ;;
      *) echo "Invalid composite-constructor match mode: $mode" >&2; exit 2 ;;
    esac
    case $status in 0|1) ;; *) exit "$status" ;; esac
    if { test "$expected" = yes && test "$status" != 0; } ||
       { test "$expected" = no && test "$status" = 0; }; then
      echo "Composite constructors: $selection: $generator: $target from $origin ($complexity): expected $expected" >&2
      exit 1
    fi
  done
}

for selection in product-only products powersets mixed reverse; do
  p1=Constraints_Product_C_Polyhedron_Grid
  p2=Constraints_Product_NNC_Polyhedron_Grid
  p3=Constraints_Product_Grid_C_Polyhedron
  p4=Constraints_Product_Grid_NNC_Polyhedron
  s1=Pointset_Powerset_C_Polyhedron
  s2=Pointset_Powerset_NNC_Polyhedron
  s3=Pointset_Powerset_Grid
  case $selection in
    product-only) products=$p1; powersets=; cpp='Constraints_Product<C_Polyhedron,Grid>' ;;
    products) products="$p1 $p2 $p3 $p4"; powersets=; cpp='Constraints_Product<C_Polyhedron,Grid>@Constraints_Product<NNC_Polyhedron,Grid>@Constraints_Product<Grid,C_Polyhedron>@Constraints_Product<Grid,NNC_Polyhedron>' ;;
    powersets) products=; powersets="$s1 $s2 $s3"; cpp='Pointset_Powerset<C_Polyhedron>@Pointset_Powerset<NNC_Polyhedron>@Pointset_Powerset<Grid>' ;;
    mixed) products="$p1 $p2 $p3 $p4"; powersets="$s1 $s2 $s3"; cpp='Constraints_Product<C_Polyhedron,Grid>@Constraints_Product<NNC_Polyhedron,Grid>@Constraints_Product<Grid,C_Polyhedron>@Constraints_Product<Grid,NNC_Polyhedron>@Pointset_Powerset<C_Polyhedron>@Pointset_Powerset<NNC_Polyhedron>@Pointset_Powerset<Grid>' ;;
    reverse) products="$p4 $p3 $p2 $p1"; powersets="$s3 $s2 $s1"; cpp='Pointset_Powerset<Grid>@Pointset_Powerset<NNC_Polyhedron>@Pointset_Powerset<C_Polyhedron>@Constraints_Product<Grid,NNC_Polyhedron>@Constraints_Product<Grid,C_Polyhedron>@Constraints_Product<NNC_Polyhedron,Grid>@Constraints_Product<C_Polyhedron,Grid>' ;;
  esac
  if test "$selection" = reverse; then classes="$powersets $products"
  else classes="$products $powersets"; fi
  classes=$(printf '%s\n' "$classes" | sed 's/^ *//;s/ *$//;s/  */@/g')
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
    Prolog/ppl_interface_generator_prolog_hh_files.m4 \
    Prolog/ppl_interface_generator_prolog_cc_files.m4 \
    Prolog/SWI/ppl_interface_generator_swiprolog_cc.m4 \
    Prolog/tests/ppl_interface_generator_prolog_generated_test_pl.m4; do
    (cd "$case_dir" && "$m4" --prefix-builtin \
      -I"$source_dir/interfaces" -I"$source_dir/interfaces/C" \
      -I"$source_dir/interfaces/Java" -I"$source_dir/interfaces/Java/parma_polyhedra_library" \
      -I"$source_dir/interfaces/Java/jni" -I"$source_dir/interfaces/Java/tests" \
      -I"$source_dir/interfaces/OCaml" -I"$source_dir/interfaces/Prolog" \
      -I"$source_dir/interfaces/Prolog/SWI" -I"$source_dir/interfaces/Prolog/tests" \
      "$source_dir/interfaces/$generator") >"$case_dir/output" 2>"$case_dir/diagnostics"
    if test -s "$case_dir/diagnostics"; then cat "$case_dir/diagnostics" >&2; exit 1; fi
    for target in $products; do
      for origin in $products; do check_name "$target" "$origin" yes; done
      # There is no C++ product constructor taking a powerset.
      for origin in $powersets; do check_name "$target" "$origin" no; done
    done
    for target in $powersets; do
      for origin in $products $powersets; do check_name "$target" "$origin" yes; done
    done
  done
  echo "Composite constructors: $selection passed"
done

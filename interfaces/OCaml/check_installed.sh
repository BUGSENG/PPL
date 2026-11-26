#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
set -eu
package=$PPL_INSTALLED_OCAML_LIBDIR/ppl
zarith=$PPL_INSTALLED_ZARITH_DIR
export CAML_LD_LIBRARY_PATH="$PPL_INSTALLED_OCAML_LIBDIR/stublibs:$zarith/../stublibs:$zarith${CAML_LD_LIBRARY_PATH:+:$CAML_LD_LIBRARY_PATH}"
export OCAMLPATH="$PPL_INSTALLED_OCAML_LIBDIR:$zarith/..${OCAMLPATH:+:$OCAMLPATH}"
export LD_LIBRARY_PATH="$PPL_INSTALLED_LIBDIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
export DYLD_LIBRARY_PATH="$PPL_INSTALLED_LIBDIR${DYLD_LIBRARY_PATH:+:$DYLD_LIBRARY_PATH}"
export PPL_EXPECTED_VERSION=$PPL_INSTALLED_VERSION
cat >consumer.ml <<'EOF'
open Ppl_ocaml
let () =
  (try
     ignore (ppl_new_MIP_Problem_from_space_dimension (-1));
     failwith "installed binding accepted a negative dimension"
   with Invalid_argument _ -> ());
  if ppl_version () <> Sys.getenv "PPL_EXPECTED_VERSION" then
    failwith "installed OCaml/native version mismatch";
  let n = if ppl_Coefficient_is_bounded () then Z.of_int 7
          else Z.add (Z.shift_left Z.one 257) (Z.of_int 17) in
  let problem = ppl_new_MIP_Problem 1 [] (Coefficient n) Maximization in
  Gc.compact ();
  if ppl_MIP_Problem_solve problem <> Optimized_Mip_Problem then
    failwith "installed constant objective not optimized";
  let num, den = ppl_MIP_Problem_optimal_value problem in
  if not (Z.equal num (Z.mul n den)) then
    failwith "installed Zarith conversion changed a coefficient"
EOF
# The archives carry their C dependencies. Only the staged search paths are
# supplied here; these clients use no build-tree libraries or .la files.
# The C++ driver preserves exception unwind support with older OCaml runtimes.
"$OCAMLC" -cc "$CXX" -I "$zarith" -I "$package" \
  -I "$PPL_INSTALLED_LIBDIR" zarith.cma ppl_ocaml.cma consumer.ml -o consumer-byte
./consumer-byte
"$OCAMLC" -custom -cc "$CXX" -I "$zarith" -I "$package" \
  -I "$PPL_INSTALLED_LIBDIR" zarith.cma ppl_ocaml.cma consumer.ml -o consumer-custom
./consumer-custom
if test "$OCAMLOPT" != no && test -f "$package/ppl_ocaml.cmxa"; then
  "$OCAMLOPT" -cc "$CXX" -I "$zarith" -I "$package" \
    -I "$PPL_INSTALLED_LIBDIR" zarith.cmxa ppl_ocaml.cmxa consumer.ml -o consumer-native
  ./consumer-native
fi
if test -f "$package/ppl_ocaml.cmxs"; then
  "$OCAMLOPT" -shared -I "$zarith" -I "$package" consumer.cmx -o consumer.cmxs
  cat >loader.ml <<'EOF'
let () = for i = 1 to Array.length Sys.argv - 1 do Dynlink.loadfile Sys.argv.(i) done
EOF
  "$OCAMLOPT" -linkall -I +dynlink dynlink.cmxa loader.ml -o loader
  ./loader "$zarith/zarith.cmxs" "$package/ppl_ocaml.cmxs" ./consumer.cmxs
fi
if test "$PPL_INSTALLED_OCAML_SHARED" = yes && test "$OCAML" != no; then
  "$OCAML" -noinit -I "$zarith" -I "$package" zarith.cma ppl_ocaml.cma consumer.ml
fi
if test "$OCAMLFIND" != no; then
  test "`"$OCAMLFIND" query ppl`" = "$package"
  "$OCAMLFIND" query -recursive ppl >ocaml-packages.out
  "$OCAMLFIND" ocamlc -package ppl -linkpkg -cc "$CXX" \
    -I "$PPL_INSTALLED_LIBDIR" -o consumer-findlib-byte consumer.ml
  ./consumer-findlib-byte
  if test "$OCAMLOPT" != no && test -f "$package/ppl_ocaml.cmxa"; then
    "$OCAMLFIND" ocamlopt -package ppl -linkpkg -cc "$CXX" \
      -I "$PPL_INSTALLED_LIBDIR" -o consumer-findlib-native consumer.ml
    ./consumer-findlib-native
  fi
  if test "$PPL_INSTALLED_OCAML_SHARED" = yes && test "$OCAML" != no; then
    findlib_dir=`"$OCAMLFIND" query findlib`
    printf '%s\n' '#use "topfind";;' '#require "ppl";;' >consumer-findlib.ml
    cat consumer.ml >>consumer-findlib.ml
    "$OCAML" -noinit -I "$findlib_dir/.." -I "$findlib_dir" consumer-findlib.ml
  fi
fi

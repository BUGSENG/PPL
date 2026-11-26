#!/bin/sh
# Check that generated C interfaces honor the selected result domains.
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

source_dir=$(cd "$1" && pwd)
build_dir=$(cd "$2" && pwd)
m4=$3
shift 3
# The remaining arguments are the configured compiler and compilation flags.

work_dir=$build_dir/interfaces/C/tests/domain-dependencies.$$
umask 077
mkdir "$work_dir"
trap 'rm -rf "$work_dir"' 0
trap 'exit 1' 1 2 3 15

fail() {
  echo "C domain dependencies ($selection): $*" >&2
  exit 1
}

generate() {
  if ! (cd "$case_dir" && "$m4" --prefix-builtin \
          -I"$source_dir/interfaces/C" -I"$source_dir/interfaces" \
          "$source_dir/interfaces/C/ppl_interface_generator_c_$1.m4") \
       >"$case_dir/$2" 2>"$case_dir/m4.err"; then
    cat "$case_dir/m4.err" >&2
    fail "generation of $2 failed"
  fi
  if test -s "$case_dir/m4.err"; then
    cat "$case_dir/m4.err" >&2
    fail "generation of $2 produced diagnostics"
  fi
}

require_function() {
  for generated in ppl_c_domains.h implementation.cc; do
    if ! $GREP "^$1\$" "$case_dir/$generated" >/dev/null; then
      fail "$1 missing from $generated"
    fi
  done
  printf '  (void) &%s;\n' "$1" >>"$case_dir/header.c"
}

for selection in Grid Rational_Box Grid@Rational_Box \
                 Grid@Polyhedron Polyhedron@Grid; do
  case_dir=$work_dir/$selection
  mkdir "$case_dir"
  printf '%s\n' \
    "m4_define(\`m4_interface_classes_names', \`$selection')" \
    "m4_define(\`m4_cplusplus_classes_names', \`$selection')" \
    >"$case_dir/ppl_interface_instantiations.m4"
  generate h ppl_c_domains.h
  generate cc_files implementation.cc

  # Use the actual public header and basic type declarations.  Local quoted
  # includes select this case's domains and the configured version header.
  cp "$source_dir/interfaces/C/ppl_c_header.h" "$case_dir/ppl_c.h"
  cp "$build_dir/interfaces/C/ppl_c_version.h" "$case_dir/ppl_c_version.h"
  cat >"$case_dir/header.c" <<'EOF'
#include "ppl_c.h"

int
main(void) {
EOF

  case @$selection@ in
    *@Polyhedron@*) have_polyhedron=yes ;;
    *) have_polyhedron=no ;;
  esac
  for domain in Grid Rational_Box; do
    case @$selection@ in
      *@$domain@*) ;;
      *) continue ;;
    esac
    for algorithm in MS PR; do
      for suffix in '' _2; do
        require_function "ppl_termination_test_${algorithm}_${domain}${suffix}"
        require_function \
          "ppl_one_affine_ranking_function_${algorithm}_${domain}${suffix}"
        if test "$have_polyhedron" = yes; then
          require_function \
            "ppl_all_affine_ranking_functions_${algorithm}_${domain}${suffix}"
        fi
      done
    done
  done
  printf '  return 0;\n}\n' >>"$case_dir/header.c"

  # Keep this command in the original build directory so that relative
  # include paths supplied by make retain their meaning.
  "$@" -c "$case_dir/header.c" -o "$case_dir/header.o"

  if test "$have_polyhedron" = no; then
    for generated in ppl_c_domains.h implementation.cc; do
      if $GREP '^ppl_all_affine_ranking_functions_' \
              "$case_dir/$generated" >/dev/null; then
        fail "Polyhedron result functions present in $generated"
      fi
    done
  fi
  echo "C domain dependencies: $selection passed"
done

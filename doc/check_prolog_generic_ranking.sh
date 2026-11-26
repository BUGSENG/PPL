#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.
# This manual comparison is selected only by BUILD_DOCUMENTATION.
set -eu
LC_ALL=C
export LC_ALL
: "${M4:?Configured m4 is required}"
: "${GREP:=grep}"
: "${SHELL:=/bin/sh}"
source_dir=$(cd "${srcdir:?}/.." && pwd)
work_dir="${abs_builddir:?}/check_prolog_generic_ranking.sh.$$"
(umask 077 && mkdir "$work_dir") || exit 1
trap 'rm -rf "$work_dir"' 0
trap 'exit 1' 1 2 3 15
# Preserve the configured-manual capability checks for all six selections.
# The normal three-argument interface invocation never generates manuals.
mkdir "$work_dir/interfaces"
for checker in check_instantiations.sh check_generator_capabilities.sh check_new_operations.sh; do
  "$SHELL" "$source_dir/interfaces/$checker" \
    "$source_dir" "$work_dir" "$M4" --check-documentation
done
cat >"$work_dir/ppl_interface_instantiations.m4" <<'EOF'
m4_define(`m4_interface_classes_names', `Polyhedron@Pointset_Powerset_C_Polyhedron')
m4_define(`m4_cplusplus_classes_names', `Polyhedron@Pointset_Powerset<C_Polyhedron>')
EOF
(cd "$work_dir" && "$M4" --prefix-builtin \
  -Dm4_prolog_ci_documentation=1 \
  -I"$source_dir/interfaces" -I"$source_dir/interfaces/Prolog" \
  "$source_dir/interfaces/Prolog/ppl_interface_generator_prolog_dox.m4") \
  >"$work_dir/output" 2>"$work_dir/diagnostics"
if test -s "$work_dir/diagnostics"; then
  cat "$work_dir/diagnostics" >&2
  exit 1
fi
for input in "$work_dir/output" \
    "$source_dir/interfaces/Prolog/Prolog_interface_sysindep_domains.dox"; do
  # The generated and generic manuals use different anchor identifiers.
  # Compare their section title and full contents, preserving all prose.
  awk '
    /^\\subsection[ \t]+[^ \t]+[ \t]+Termination and affine ranking functions$/ {
      copy = 1
      found = 1
      print "Termination and affine ranking functions"
      next
    }
    copy && (/^\\(section|subsection)[ \t]/ || /^\\anchor other_domains/) { exit }
    copy && NF { print }
    END { if (!found) exit 1 }
  ' "$input" >"$work_dir/$(basename "$input").ranking"
  (set -f; $GREP 'ppl_one_affine_ranking_function_MS_C_Polyhedron' \
    "$work_dir/$(basename "$input").ranking" >/dev/null)
done
diff -u "$work_dir/output.ranking" \
  "$work_dir/Prolog_interface_sysindep_domains.dox.ranking"
echo 'Prolog generic ranking documentation passed'

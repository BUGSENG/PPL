#!/bin/sh
# Check that coverage collection preserves dormant and archived functions.
# Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
# The PPL is free software; you can redistribute it and/or modify it
# under the terms of the GNU Affero General Public License as published by
# the Free Software Foundation; version 3 of the License only.
# The PPL is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
# License for more details.
# You should have received a copy of the GNU Affero General Public License
# along with this program; if not, see <https://www.gnu.org/licenses/>.

# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu
LC_ALL=C
export LC_ALL

source_dir=$(cd "$1" && pwd -P)
build_dir=$(cd "$2" && pwd -P)
language=$3
shift 3
# The remaining arguments are the configured compiler and its flags.

# This directory is outside the trees scanned by the enclosing collector.
work_dir=$build_dir/coverage-regression-$language.$$
umask 077
mkdir "$work_dir"
finish() {
  regression_status=$?
  trap - 0 HUP INT TERM
  if test "$regression_status" -eq 0; then
    rm -rf "$work_dir"
  else
    echo "coverage regression ($language): evidence saved in $work_dir" >&2
  fi
  exit "$regression_status"
}
trap finish 0
trap 'exit 1' HUP INT TERM

fail() {
  echo "coverage regression ($language): $*" >&2
  exit 1
}

PPL_COVERAGE_DIR=$work_dir/coverage
export PPL_COVERAGE_DIR
mkdir -p "$work_dir/src" "$PPL_COVERAGE_DIR/raw" \
  "$PPL_COVERAGE_DIR/objects"
printf '%s\n' "$work_dir" >"$PPL_COVERAGE_DIR/ppl-coverage"
printf '0\n' >"$PPL_COVERAGE_DIR/status"

# All executables have the same driver.  The baseline runs do not call the
# target, so they emit legitimate all-zero profile records for distinct CFGs.
cat >"$work_dir/driver.cc" <<'EOF'
#ifdef __cplusplus
extern "C"
#endif
int coverage_collision(int, int, int, int);

int
main(int argc, char** argv) {
  (void) argv;
  if (argc > 1)
    return coverage_collision(1, 1, 1, 1);
  return 0;
}
EOF

for variant in active dormant_3 dormant_4; do
  case $variant in
    active) condition='a && b' ;;
    dormant_3) condition='a && b && c' ;;
    dormant_4) condition='a || b || c || d' ;;
  esac
  cat >"$work_dir/src/$variant.cc" <<EOF
#ifdef __cplusplus
extern "C"
#endif
int coverage_collision(int, int, int, int);

int
coverage_collision(int a, int b, int c, int d) {
  (void) c;
  (void) d;
  if ($condition)
    return 0;
  return 1;
}
EOF
  object=$PPL_COVERAGE_DIR/objects/$variant/object
  program=$work_dir/$variant
  mkdir "$PPL_COVERAGE_DIR/objects/$variant"
  # Keep the original working directory so relative compiler flags work.
  # The collector selects .cc files; choose the test language explicitly.
  "$@" -x "$language" "$work_dir/src/$variant.cc" \
    "$work_dir/driver.cc" -o "$program"
  # Match the collector's archive operation: copy only the native binary,
  # excluding any compiler-created debug companions such as macOS .dSYM.
  cp "$program" "$object"
  LLVM_PROFILE_FILE=$PPL_COVERAGE_DIR/raw/$variant.profraw
  export LLVM_PROFILE_FILE
  "$program"
done

# An archive can contain translation units without any coverage mapping.
# Keep such a member before mapped code that is never pulled into a program:
# passing the archive directly to LLVM can silently omit the dormant code.
cat >"$work_dir/src/archive_dormant.cc" <<'EOF'
int coverage_archive_dormant(int, int, int);

int
coverage_archive_dormant(int a, int b, int c) {
  if (a && b && c)
    return 1;
  return 0;
}
EOF
printf 'typedef int coverage_archive_empty;\n' >"$work_dir/archive_empty.cc"
"$@" -x "$language" -c "$work_dir/src/archive_dormant.cc" \
  -o "$work_dir/archive_dormant.o"
"$@" -x "$language" -c "$work_dir/archive_empty.cc" \
  -o "$work_dir/archive_empty.o"
# Also exercise an unmapped member as the first positional report input.
mkdir "$PPL_COVERAGE_DIR/objects/000_mixed_archive"
"${AR:-ar}" crs "$work_dir/mixed.a" \
  "$work_dir/archive_empty.o" "$work_dir/archive_dormant.o"
cp "$work_dir/mixed.a" "$PPL_COVERAGE_DIR/objects/000_mixed_archive/object"
rm "$work_dir/mixed.a" "$work_dir/archive_empty.o"

# Exercise the production merge and report path with all three profiles,
# archived executables, and the mixed static archive, including response-file
# handling of paths.  Only the frozen archive copy is available to collection.
if ! /bin/sh "$source_dir/devtools/coverage.sh" report "$work_dir" "$work_dir" \
    >"$work_dir/report.log" 2>&1; then
  cat "$work_dir/report.log" >&2
  fail 'report generation failed'
fi

# Compare every exported mapping and counter with the mapped member alone.
# Require a real, uncovered function so missing code cannot make this pass.
"$LLVM_COV" export "$work_dir/archive_dormant.o" \
  "-instr-profile=$PPL_COVERAGE_DIR/coverage.profdata" --skip-functions \
  "$work_dir/src/archive_dormant.cc" >"$work_dir/archive.expected.json"
$GREP '"functions":{"count":1,"covered":0,' \
  "$work_dir/archive.expected.json" >/dev/null \
  || fail 'static archive fixture has no uncovered function'
$GREP 'archive_dormant.cc' "$PPL_COVERAGE_DIR/coverage.json" >/dev/null \
  || fail 'production report omitted dormant static archive code'
"$LLVM_COV" export "@$PPL_COVERAGE_DIR/objects.rsp" --skip-functions \
  "$work_dir/src/archive_dormant.cc" >"$work_dir/archive.actual.json"
cmp "$work_dir/archive.expected.json" "$work_dir/archive.actual.json" \
  || fail 'dormant static archive coverage changed after collection'

# A coverage baseline must also remain usable when combined with a later
# run.  Dropping all-zero records here would make a later same-name positive
# record hide the dormant variants whose CFG hashes no longer match.
LLVM_PROFILE_FILE=$work_dir/later.profraw
export LLVM_PROFILE_FILE
"$work_dir/active" exercise
"$LLVM_PROFDATA" merge --failure-mode=any \
  "$PPL_COVERAGE_DIR/coverage.profdata" "$LLVM_PROFILE_FILE" \
  -o "$work_dir/combined.profdata"

for variant in active dormant_3 dormant_4; do
  object=$PPL_COVERAGE_DIR/objects/$variant/object
  raw_profile=$PPL_COVERAGE_DIR/raw/$variant.profraw
  test "$variant" != active || raw_profile=$work_dir/later.profraw
  # Establish the expected mappings from each executable's own real profile,
  # without dropping zero-count records.  No counter values are synthesized.
  "$LLVM_PROFDATA" merge --failure-mode=any "$raw_profile" \
    -o "$work_dir/$variant.profdata"
  "$LLVM_COV" export "$object" \
    "-instr-profile=$work_dir/$variant.profdata" --skip-functions \
    "$work_dir/src/$variant.cc" >"$work_dir/$variant.expected.json"
  # Ensure a missing mapping cannot cause a vacuous export comparison.
  $GREP '"filename":' "$work_dir/$variant.expected.json" >/dev/null \
    || fail "$variant has no source mapping"
  "$LLVM_COV" report "$object" \
    "-instr-profile=$work_dir/$variant.profdata" \
    --show-branch-summary --show-mcdc-summary --show-instantiation-summary \
    "$work_dir/src/$variant.cc" >"$work_dir/$variant.expected.txt"
  # Per-file exports contain all line, branch, region and MC/DC records and
  # totals.  Omit global function details, which also include the driver.
  "$LLVM_COV" export "$object" \
    "-instr-profile=$work_dir/combined.profdata" --skip-functions \
    "$work_dir/src/$variant.cc" >"$work_dir/$variant.actual.json"
  cmp "$work_dir/$variant.expected.json" "$work_dir/$variant.actual.json" \
    || fail "$variant coverage changed after collection"
  "$LLVM_COV" report "$object" \
    "-instr-profile=$work_dir/combined.profdata" \
    --show-branch-summary --show-mcdc-summary --show-instantiation-summary \
    "$work_dir/src/$variant.cc" >"$work_dir/$variant.actual.txt"
  cmp "$work_dir/$variant.expected.txt" "$work_dir/$variant.actual.txt" \
    || fail "$variant coverage totals changed after collection"
done
echo "coverage regression: $language passed"

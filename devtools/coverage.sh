#!/bin/sh
# Collect and report LLVM source-based coverage for the PPL test suite.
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

set -eu
LC_ALL=C
export LC_ALL

die() {
  printf 'coverage: %s\n' "$*" >&2
  exit 1
}

# Recognize executable/object formats without relying on file(1)'s prose.
# Libtool's execute mode resolves wrapper paths for the internal save mode.
native_object() {
  test -f "$1" || return 1
  if ! magic=$(od -An -tx1 -N4 "$1"); then
    capture_failure "$1"
  fi
  magic=$(printf '%s' "$magic" | tr -d ' \n')
  case $magic in
    7f454c46|feedface|cefaedfe|feedfacf|cffaedfe|cafebabe|bebafeca|cafebabf|bfbafeca|213c6172)
      return 0 ;;
    *) return 1 ;;
  esac
}

archive_object() {
  original=$1
  # Automake's parallel harness puts CHECKER before its shell test driver;
  # that shell is not a PPL coverage input.  Those test binaries survive
  # until collect_remaining, whereas the serial numeric tests are saved here.
  case $original in
    /*) object_path=$original ;;
    *) object_path=$PWD/$original ;;
  esac
  case $object_path in
    "${PPL_COVERAGE_DIR%/coverage}"/*) ;;
    *) return 0 ;;
  esac
  object_dir=$(mktemp -d "$PPL_COVERAGE_DIR/objects/object.XXXXXXXXXX") \
    || return 1
  cp "$original" "$object_dir/object" || return 1
  printf '%s\n' "$original" "${TEST_CPPFLAGS-}" >"$object_dir/origin" \
    || return 1
}

capture_failure() {
  # This marker is separate from the test exit status: XFAIL must not hide
  # a failed coverage copy.  The parent run checks it before reporting.
  : >"$PPL_COVERAGE_DIR/capture-failed"
  die "could not preserve coverage mappings for $1"
}

mode=${1-}
test $# -gt 0 && shift
if test "$mode" = capture || test "$mode" = save; then
  test $# -gt 0 || die 'capture requires a program'
  : "${PPL_COVERAGE_DIR:?coverage run directory is not set}"
  test -f "$PPL_COVERAGE_DIR/running" || die 'no active coverage run'
  if native_object "$1"; then
    archive_object "$1" || capture_failure "$1"
  elif test "$mode" = capture; then
    # Ask Libtool to resolve its wrapper without executing the resolved
    # program.  On macOS, /bin/sh strips DYLD_LIBRARY_PATH: executing through
    # another shell after Libtool set it would break uninstalled libraries.
    /bin/sh "$PPL_COVERAGE_DIR/../libtool" --mode=execute \
      /bin/sh "$0" save "$1" || capture_failure "$1"
  fi
  test "$mode" != save || exit 0
  # Execute the original wrapper, which establishes its own library path.
  # In particular, the four numeric suites also run a harmless shell stamp.
  # Execute it normally, but do not treat its text as a coverage object.
  exec "$@"
fi

case $mode in
  run|report|clean) ;;
  *) die 'usage: coverage {run|report|clean} BUILD_DIR SOURCE_DIR [MAKE [ARGS...]]' ;;
esac
test $# -ge 2 || die 'build and source directories are required'
build_dir=$(cd "$1" && pwd -P)
source_dir=$(cd "$2" && pwd -P)
shift 2
coverage_dir=$build_dir/coverage
case $build_dir$source_dir in
  *'
'*) die 'coverage does not support directory names containing newlines' ;;
esac
test "${PPL_COVERAGE_DIR-$coverage_dir}" = "$coverage_dir" \
  || die 'PPL_COVERAGE_DIR must be BUILD_DIR/coverage'
PPL_COVERAGE_DIR=$coverage_dir
export PPL_COVERAGE_DIR

remove_run() {
  if test -e "$coverage_dir"; then
    test ! -L "$coverage_dir" && test -f "$coverage_dir/ppl-coverage" \
      || die "refusing to remove an unrecognized directory: $coverage_dir"
    test "$(cat "$coverage_dir/ppl-coverage")" = "$build_dir" \
      || die 'coverage directory belongs to a different build'
    rm -rf "$coverage_dir"
  fi
}

if test "$mode" = clean; then
  test ! -f "$coverage_dir/running" \
    || die 'a coverage run is active; stop it before cleaning'
  remove_run
  exit 0
fi

: "${LLVM_COV:?LLVM_COV is not set}"
: "${LLVM_PROFDATA:?LLVM_PROFDATA is not set}"

# LLVM response files use quoted arguments with backslash escaping.
response_arg() {
  printf '"'
  printf '%s' "$1" | sed 's/\\/\\\\/g; s/"/\\"/g'
  printf '"\n'
}

collect_remaining() {
  # The numeric suites clean their programs between variants; capture has
  # saved those already.  Other tests, demos and shared libraries survive.
  # Static archives retain mappings for library code not pulled into any
  # executable.  LLVM deduplicates mappings also present in linked binaries.
  # Do not scan coverage itself or individual object files.
  : >"$coverage_dir/remaining.list"
  for subdir in src tests interfaces demos; do
    if test -d "$build_dir/$subdir"; then
      find "$build_dir/$subdir" -type f \
        \( -perm -100 -o -name '*.a' -o -name '*.dylib' \
           -o -name '*.so' -o -name '*.so.*' \) \
        -print >>"$coverage_dir/remaining.list"
    fi
  done
  while IFS= read -r candidate; do
    if native_object "$candidate"; then
      archive_object "$candidate" || capture_failure "$candidate"
    fi
  done <"$coverage_dir/remaining.list"
}

if test "$mode" = run; then
  test $# -gt 0 || die 'run requires the make command'
  # Recursive make recipes execute even under -n/-q/-t.  Reject these before
  # replacing an existing baseline.  GNU Make puts short flags first; when
  # there are none, the first word can instead be a long option or assignment.
  make_flags_word=
  for make_flags_word in ${MAKEFLAGS-}; do break; done
  case $make_flags_word in
    -*|*=*) ;;
    *n*|*q*|*t*) die 'coverage requires a real test run, without make -n/-q/-t' ;;
  esac
  test "${TESTS+x}${SUBDIRS+x}${INSTANCES+x}${check_PROGRAMS+x}" = '' \
    || die 'coverage requires the full suite; remove test-selection overrides'
  for make_arg; do
    case $make_arg in
      TESTS=*|SUBDIRS=*|INSTANCES=*|check_PROGRAMS=*)
        die 'coverage requires the full suite; remove test-selection overrides' ;;
    esac
  done
  test ! -f "$coverage_dir/running" \
    || die 'a coverage run is already active in this build directory'
  remove_run
  mkdir -p "$coverage_dir/raw" "$coverage_dir/objects"
  printf '%s\n' "$build_dir" >"$coverage_dir/ppl-coverage"
  : >"$coverage_dir/running"
  # Keep an interrupted or failed run for diagnosis, but never report it as
  # a successful baseline.  The exit trap also permits a fresh subsequent run.
  finish_run() {
    run_status=$?
    trap - 0 HUP INT TERM
    printf '%s\n' "$run_status" >"$coverage_dir/status"
    rm -f "$coverage_dir/running"
    exit "$run_status"
  }
  trap finish_run 0
  trap 'exit 129' HUP
  trap 'exit 130' INT
  trap 'exit 143' TERM
  test ! -f "$build_dir/config.log" \
    || cp "$build_dir/config.log" "$coverage_dir/config.log"
  {
    printf 'Build directory: %s\nSource directory: %s\n' "$build_dir" "$source_dir"
    "$LLVM_COV" --version
    "$LLVM_PROFDATA" --version
    if test -f "$build_dir/config.status"; then
      /bin/sh "$build_dir/config.status" --config
    fi
  } >"$coverage_dir/configuration.txt"
  LLVM_PROFILE_FILE=$coverage_dir/raw/%p-%m.profraw
  export LLVM_PROFILE_FILE
  # Quote paths for the shell that Automake uses to execute TESTS_ENVIRONMENT.
  shell_quote() {
    printf "'"
    printf '%s' "$1" | sed "s/'/'\\\\''/g"
    printf "'"
  }
  checker="/bin/sh $(shell_quote "$source_dir/devtools/coverage.sh") capture"
  check_status=0
  (cd "$build_dir" && "$@" check "CHECKER=$checker") || check_status=$?
  collect_remaining
  test ! -f "$coverage_dir/capture-failed" || die 'coverage collection failed'
  test "$check_status" -eq 0 || exit "$check_status"
  printf '0\n' >"$coverage_dir/status"
  rm -f "$coverage_dir/running"
  trap - 0 HUP INT TERM
fi

test -f "$coverage_dir/status" && test "$(cat "$coverage_dir/status")" = 0 \
  || die 'no complete, successful coverage run is available'
test ! -f "$coverage_dir/running" && test ! -f "$coverage_dir/capture-failed" \
  || die 'coverage collection is incomplete'
find "$coverage_dir/raw" -type f -name '*.profraw' -print \
  >"$coverage_dir/profiles.list"
sort -o "$coverage_dir/profiles.list" "$coverage_dir/profiles.list"
test -s "$coverage_dir/profiles.list" || die 'the test run produced no profiles'
# Keep zero-count records for subsequent merges: different interfaces can
# use the same linkage name with different function hashes.  Dropping a
# record can make LLVM omit its mapping when another implementation executes.
"$LLVM_PROFDATA" merge --failure-mode=any \
  --input-files="$coverage_dir/profiles.list" \
  -o "$coverage_dir/coverage.profdata"
find "$coverage_dir/objects" -type f -name object -print \
  >"$coverage_dir/objects.list"
sort -o "$coverage_dir/objects.list" "$coverage_dir/objects.list"
test -s "$coverage_dir/objects.list" || die 'no coverage mappings were collected'
# LLVM can discard an entire static archive when one member has no coverage
# mappings.  Expand the preserved archive, including code never linked into a
# test, so such a member cannot hide its instrumented neighbours.  Use numeric
# output names rather than trusting archive member names as filesystem paths.
: "${AR:=ar}"
rm -rf "$coverage_dir/archive-members"
mkdir "$coverage_dir/archive-members"
: >"$coverage_dir/report-objects.list"
archive_number=0
while IFS= read -r object; do
  magic=$(od -An -tx1 -N8 "$object" | tr -d ' \n')
  if test "$magic" != 213c617263683e0a; then
    printf '%s\n' "$object" >>"$coverage_dir/report-objects.list"
    continue
  fi
  archive_number=$((archive_number + 1))
  member_dir=$coverage_dir/archive-members/$archive_number
  mkdir "$member_dir"
  printf '%s\n' "$object" >"$member_dir/origin"
  "$AR" t "$object" >"$member_dir/members.list" \
    || die "could not list coverage archive: $object"
  # ar p does not distinguish members with the same name on every platform.
  # Fail explicitly rather than silently dropping or concatenating mappings.
  sort "$member_dir/members.list" | uniq -d >"$member_dir/duplicates.list"
  test ! -s "$member_dir/duplicates.list" \
    || die "duplicate member names in coverage archive: $object"
  member_number=0
  while IFS= read -r member; do
    case $member in
      ''|-*) die "unsupported member name in coverage archive: $object" ;;
    esac
    member_number=$((member_number + 1))
    member_object=$member_dir/member.$member_number
    "$AR" p "$object" "$member" >"$member_object" \
      || die "could not read coverage archive member: $member"
    touch -r "$object" "$member_object"
    if native_object "$member_object"; then
      printf '%s\n' "$member_object" >>"$coverage_dir/report-objects.list"
    fi
  done <"$member_dir/members.list"
done <"$coverage_dir/objects.list"
test -s "$coverage_dir/report-objects.list" \
  || die 'no coverage mapping objects were found'
{
  first=yes
  while IFS= read -r object; do
    if test "$first" = yes; then
      response_arg "$object"
      first=no
    else
      response_arg "-object=$object"
    fi
  done <"$coverage_dir/report-objects.list"
  response_arg "-instr-profile=$coverage_dir/coverage.profdata"
} >"$coverage_dir/objects.rsp"

# Explicit original source filenames keep external headers, test drivers and
# generated ppl.hh out of the primary library denominator.  No source mapping
# or header-generation changes are needed for the core C++ tests.
find "$source_dir/src" -type f \( -name '*.cc' -o -name '*.hh' \) \
  ! -name ppl.hh ! -name ppl-config.cc -print >"$coverage_dir/sources.list"
sort -o "$coverage_dir/sources.list" "$coverage_dir/sources.list"
cp "$coverage_dir/objects.rsp" "$coverage_dir/sources.rsp"
while IFS= read -r source; do
  response_arg "$source" >>"$coverage_dir/sources.rsp"
done <"$coverage_dir/sources.list"

report() {
  response_file=$1
  prefix=$2
  "$LLVM_COV" report "@$response_file" \
    --show-branch-summary --show-mcdc-summary --show-instantiation-summary \
    >"$coverage_dir/${prefix}summary.txt"
  "$LLVM_COV" show "@$response_file" --format=html \
    --output-dir="$coverage_dir/${prefix}html" \
    --show-branches=count --show-mcdc --show-instantiations --show-expansions \
    --show-branch-summary --show-mcdc-summary --show-instantiation-summary
  "$LLVM_COV" export "@$response_file" >"$coverage_dir/${prefix}coverage.json"
}
report "$coverage_dir/sources.rsp" ''
if test -f "$build_dir/src/ppl.hh"; then
  cp "$coverage_dir/objects.rsp" "$coverage_dir/generated-header.rsp"
  response_arg "$build_dir/src/ppl.hh" \
    >>"$coverage_dir/generated-header.rsp"
  report "$coverage_dir/generated-header.rsp" generated-header-
fi
cat "$coverage_dir/summary.txt"
printf '\nCoverage report: %s/html/index.html\n' "$coverage_dir"

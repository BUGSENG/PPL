#!/bin/sh
# Insert the capability gate inside Automake's result-recording driver.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
# Do not replace LOG_COMPILER: OCaml, Perl and compile-only tests have their
# own interpreters. Keep their complete command, environment and checker.
if test "$#" -lt 10; then
  echo "ppl_capability_driver.sh: missing driver parameters" >&2
  exit 99
fi
source_tests=$1
scope=$2
unwind=$3
allocation=$4
exeext=$5
driver_shell=$6
driver=$7
automake_shell=$8
automake_driver=$9
shift 9
options=0
name=
parse_options () {
  while test "$#" -gt 0; do
    case $1 in
      --) return ;;
      --test-name)
        test "$#" -ge 2 || return 1
        name=$2; options=$((options + 2)); shift 2 ;;
      --log-file|--trs-file|--expect-failure|--color-tests|\
      --collect-skipped-logs|--enable-hard-errors)
        test "$#" -ge 2 || return 1
        options=$((options + 2)); shift 2 ;;
      *) return 1 ;;
    esac
  done
  return 1
}
parse_options "$@" && test -n "$name" || {
  echo "ppl_capability_driver.sh: invalid Automake driver options" >&2
  exit 99
}
# Automake's test name can contain its source-directory prefix. The scope
# remains explicit, so identically named programs in different directories
# cannot inherit one another's requirements.
name=${name##*/}
if test -n "$exeext"; then name=${name%"$exeext"}; fi
identity=$scope/$name
# Rotate positional arguments to insert the gate after the driver's '--'.
# This preserves spaces, empty arguments and metacharacters without eval.
n=$options
while test "$n" -gt 0; do
  first=$1; shift; set -- "$@" "$first"; n=$((n - 1))
done
shift
commands=$(($# - options))
test "$commands" -gt 0 || exit 99
set -- "$@" -- "$driver_shell" "$source_tests/ppl_test_capabilities.sh" \
  "$unwind" "$allocation" "$source_tests/test-capabilities.tsv" "$identity" --
n=$commands
while test "$n" -gt 0; do
  first=$1; shift; set -- "$@" "$first"; n=$((n - 1))
done
exec "$driver_shell" "$driver" "$automake_shell" "$automake_driver" "$@"

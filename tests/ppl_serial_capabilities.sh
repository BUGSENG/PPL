#!/bin/sh
# Capability adapter for Automake's legacy serial test runner.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
test "$#" -ge 8 && test "$7" = -- || exit 99
driver_shell=$1
shift
unwind=$1; allocation=$2; manifest=$3; scope=$4; exeext=$5
shift 6
# Automake serial-tests appends the test pathname after TESTS_ENVIRONMENT,
# with no test arguments. CHECKER's words precede it and must stay intact.
for program do :; done
name=${program##*/}
if test -n "$exeext"; then name=${name%"$exeext"}; fi
source_tests=${manifest%/*}
exec "$driver_shell" "$source_tests/ppl_test_capabilities.sh" \
  "$unwind" "$allocation" "$manifest" "$scope/$name" -- "$@"

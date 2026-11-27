#!/bin/sh

# Run the Octagonal_Shape tests.
# Copyright (C) 2001-2010 Roberto Bagnara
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

mpz_class_XFAIL_TESTS=
mpq_class_XFAIL_TESTS=
int8_t_XFAIL_TESTS=
int16_t_XFAIL_TESTS=
int32_t_XFAIL_TESTS=
int64_t_XFAIL_TESTS=
float_XFAIL_TESTS=
double_XFAIL_TESTS=
long_double_XFAIL_TESTS=

if [ -z "$MAKE" ]
then
    MAKE=make
fi

# Keep the Makefile's capability gate. An explicitly supplied checker is
# forwarded as CHECKER, never as a replacement for TESTS_ENVIRONMENT.
check_profile() {
  if test "${CHECKER+set}" = set; then
    $MAKE check "CHECKER=$CHECKER" "$@"
  else
    $MAKE check "$@"
  fi
}

instances=$(MAKEFLAGS='' $MAKE -s print_INSTANCES) || exit $?

check_PROGRAMS=$(MAKEFLAGS='' $MAKE -s print_check_PROGRAMS) || exit $?

for instance in $instances
do
  echo "**************************** " $instance " ****************************"
  eval xfail_tests='"$'$instance'_XFAIL_TESTS"'
  if test -f dirty_marker; then
    $MAKE clean || exit $?
  fi
  touch dirty_marker || exit $?
  suite_log=test-suite-$instance.log
  result=0
  check_profile TESTS="$check_PROGRAMS" TEST_CPPFLAGS="-DOCTAGONAL_SHAPE_INSTANCE=$instance" XFAIL_TESTS=$xfail_tests \
    >"$suite_log" 2>&1 || result=$?
  cat "$suite_log" || exit $?
  test "$result" = 0 || exit 1
  $MAKE clean || exit $?
  rm dirty_marker || exit $?
done
exit 0

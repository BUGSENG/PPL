# Automake source file for the Parma Polyhedra Library.
# Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
# site: http://bugseng.com/products/ppl/ . */

if VALGRIND_TESTS_ENABLED

CHECKER = \
libtool --mode=execute \
$(VALGRIND) --tool=memcheck -q --trace-children=yes --leak-check=yes \
--num-callers=40 --leak-resolution=high \
--suppressions=$(top_srcdir)/tests/valgrind_suppressions

else !VALGRIND_TESTS_ENABLED

CHECKER =

endif !VALGRIND_TESTS_ENABLED

TESTS_ENVIRONMENT = $(CHECKER)

include $(top_srcdir)/tests/test_driver.am

AM_CPPFLAGS = \
-I$(top_srcdir)/src \
-I$(top_builddir)/src \
-I$(top_srcdir)/tests \
@extra_includes@ \
@debug_flag@

LDADD = \
$(top_builddir)/tests/libppl_tests.a \
$(top_builddir)/src/libppl.la \
@extra_libraries@

EXTRA_DIST =

TESTS = \
watchdog1 \
watchdog2

XFAIL_TESTS =

#
# Sources for the tests
#

watchdog1_SOURCES = watchdog1.cc
watchdog2_SOURCES = watchdog2.cc watchdogtimerfixture.hh
# The deterministic timer tests compile the implementation into an isolated
# namespace and replace its system calls, without linking another copy.
watchdog2_LDADD =

check_PROGRAMS = $(TESTS)

$(top_builddir)/tests/libppl_tests.a:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/tests libppl_tests.a

$(top_builddir)/src/libppl.la:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/src libppl.la

TESTS += watchdoglifecyclespec1 watchdogunavailablespec1 \
  watchdognosigactionspec1 watchdognosigmaskspec1
watchdoglifecyclespec1_SOURCES = watchdoglifecyclespec1.cc watchdogtimerfixture.hh
watchdoglifecyclespec1_LDADD =
watchdogunavailablespec1_SOURCES = watchdogunavailablespec1.cc
watchdogunavailablespec1_LDADD =
watchdognosigactionspec1_SOURCES = watchdogunavailablespec1.cc
watchdognosigactionspec1_CPPFLAGS = $(AM_CPPFLAGS) -DPPL_WATCHDOG_MISSING_FEATURE=1
watchdognosigactionspec1_LDADD =
watchdognosigmaskspec1_SOURCES = watchdogunavailablespec1.cc
watchdognosigmaskspec1_CPPFLAGS = $(AM_CPPFLAGS) -DPPL_WATCHDOG_MISSING_FEATURE=2
watchdognosigmaskspec1_LDADD =

# Automake source file for the Parma Polyhedra Library.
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
include $(top_srcdir)/tests/test_capabilities.am

AM_CPPFLAGS = \
-I$(top_srcdir)/src \
-I$(top_builddir)/src \
-I$(top_srcdir)/utils \
-I$(top_srcdir)/tests \
@extra_includes@ \
@debug_flag@

LDADD = \
$(top_builddir)/utils/libppl_utils.a \
$(top_builddir)/tests/libppl_tests.a \
$(top_builddir)/src/libppl.la \
@extra_libraries@

TESTS = \
ascii_dump_load1 \
boundedcontexts1 \
contextrefinement1 \
exceptions1 \
initialtableau1 \
pipboundedpivot1 \
pipproblem1 pipproblem2 pipproblem3 \
weightwatch1

XFAIL_TESTS =

BUGS =

#
# Sources for the tests
#

ascii_dump_load1_SOURCES = ascii_dump_load1.cc

boundedcontexts1_SOURCES = boundedcontexts1.cc

contextrefinement1_SOURCES = contextrefinement1.cc

exceptions1_SOURCES = exceptions1.cc

initialtableau1_SOURCES = initialtableau1.cc

pipboundedpivot1_SOURCES = pipboundedpivot1.cc

pipproblem1_SOURCES = pipproblem1.cc
pipproblem2_SOURCES = pipproblem2.cc
pipproblem3_SOURCES = pipproblem3.cc

weightwatch1_SOURCES = weightwatch1.cc

check_PROGRAMS = \
$(TESTS) \
$(BUGS)

#EXTRA_DIST =

MOSTLYCLEANFILES = \
ascii_dump_load1.dat

$(top_builddir)/utils/libppl_utils.a:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/utils libppl_utils.a

$(top_builddir)/tests/libppl_tests.a:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/tests libppl_tests.a

$(top_builddir)/src/libppl.la:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/src libppl.la

TESTS += pipmalformedvalues1
pipmalformedvalues1_SOURCES = pipmalformedvalues1.cc

TESTS += persistenceadmission1
persistenceadmission1_SOURCES = persistenceadmission1.cc

TESTS += zerofaces1
zerofaces1_SOURCES = zerofaces1.cc

# Exact public-tree oracles for PIP arithmetic and pivot fast paths.
TESTS += compatibilitysingleton1
compatibilitysingleton1_SOURCES = compatibilitysingleton1.cc
TESTS += compatibilitycandidates1
compatibilitycandidates1_SOURCES = compatibilitycandidates1.cc
TESTS += pipdivisibility1
pipdivisibility1_SOURCES = pipdivisibility1.cc
TESTS += compatibilityzero1
compatibilityzero1_SOURCES = compatibilityzero1.cc
EXTRA_DIST = pip_test_oracle.hh

TESTS += compatibilityworkspace1
compatibilityworkspace1_SOURCES = compatibilityworkspace1.cc

# Bulk pending-input reservation and single-pass ownership regressions.
TESTS += bulkconstraints1
bulkconstraints1_SOURCES = bulkconstraints1.cc
TESTS += bulkparser1
bulkparser1_SOURCES = bulkparser1.cc

# FIRST pivot sign-query scheduling and deferred-sign regressions.
TESTS += firstnegative1
firstnegative1_SOURCES = firstnegative1.cc

# Actual owned sparse values and conservative iterator fallback coverage.
TESTS += ownedconstraints1
ownedconstraints1_SOURCES = ownedconstraints1.cc

# A real integer PIP problem with an independently proved optimum.
TESTS += brisebarre1
brisebarre1_SOURCES = brisebarre1.cc

# Exact original integer-row rounding and fallback answers.
TESTS += integerrows1
integerrows1_SOURCES = integerrows1.cc
EXTRA_DIST += integerrows_helpers.hh

# Only the allocation fixture needs executable/shared allocation interception.
# Keep the exact numerical and interruption regressions active on every host.
if USE_GMP_INTEGERS
TESTS += integerrowsallocations1
integerrowsallocations1_SOURCES = integerrowsallocations1.cc
endif USE_GMP_INTEGERS

TESTS += exactcontexts1
exactcontexts1_SOURCES = exactcontexts1.cc

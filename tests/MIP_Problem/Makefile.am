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
enumeratedmodels1 \
exceptions1 \
mipproblem1 \
mipproblem2 \
mipproblem3 \
mipproblem4

XFAIL_TESTS =

BUGS =

#
# Sources for the tests
#

ascii_dump_load1_SOURCES = ascii_dump_load1.cc

enumeratedmodels1_SOURCES = enumeratedmodels1.cc

exceptions1_SOURCES = exceptions1.cc

mipproblem1_SOURCES = mipproblem1.cc

mipproblem2_SOURCES = mipproblem2.cc

mipproblem3_SOURCES = mipproblem3.cc

mipproblem4_SOURCES = mipproblem4.cc

TESTS += mipfeasibilityhistories1

mipfeasibilityhistories1_SOURCES = mipfeasibilityhistories1.cc

TESTS += mipinterruption1

mipinterruption1_SOURCES = mipinterruption1.cc

check_PROGRAMS = \
$(TESTS) \
$(BUGS)

TESTS += constructorownership1
constructorownership1_SOURCES = constructorownership1.cc

MOSTLYCLEANFILES = \
ascii_dump_load1.dat

$(top_builddir)/utils/libppl_utils.a:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/utils libppl_utils.a

$(top_builddir)/tests/libppl_tests.a:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/tests libppl_tests.a

$(top_builddir)/src/libppl.la:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/src libppl.la

TESTS += persistenceadmission1
persistenceadmission1_SOURCES = persistenceadmission1.cc

TESTS += integrality1 integralityfallback1 branching1 sparsebranching1
integrality1_SOURCES = integrality1.cc integrality1_impl.cc mip_test_declarations.hh
integralityfallback1_SOURCES = integrality1.cc integralityfallback1_impl.cc
branching1_SOURCES = branching1.cc
sparsebranching1_SOURCES = sparsebranching1.cc

TESTS += sparsecandidates1
sparsecandidates1_SOURCES = sparsecandidates1.cc
EXTRA_DIST = branching_test.hh

TESTS += pricing1
pricing1_SOURCES = pricing1.cc pricing1_impl.cc mip_test_declarations.hh

TESTS += iteratoradmission1
iteratoradmission1_SOURCES = iteratoradmission1.cc

EXTRA_DIST += coefficient_test.hh

TESTS += coveragegaps1
coveragegaps1_SOURCES = coveragegaps1.cc

TESTS += integralstrict1
integralstrict1_SOURCES = integralstrict1.cc

TESTS += strictfeasibility1
strictfeasibility1_SOURCES = strictfeasibility1.cc

TESTS += constraintrecovery1
constraintrecovery1_SOURCES = constraintrecovery1.cc recovery_impl.cc
EXTRA_DIST += recovery_test.hh

TESTS += integerrecovery1
integerrecovery1_SOURCES = integerrecovery1.cc recovery_impl.cc

TESTS += borrowediterator1
borrowediterator1_SOURCES = borrowediterator1.cc

TESTS += exactpricingkeys1
exactpricingkeys1_SOURCES = exactpricingkeys1.cc

TESTS += pricingoverflow1
pricingoverflow1_SOURCES = pricingoverflow1.cc pricingoverflow1_impl.cc mip_test_declarations.hh

TESTS += pricingoverflowpublic1 pricingoverflowfallback1
pricingoverflowpublic1_SOURCES = pricingoverflowpublic1.cc
pricingoverflowfallback1_SOURCES = pricingoverflowpublic1.cc pricingoverflow1_impl.cc

EXTRA_DIST += strict_mip_test.hh
TESTS += strictwitness1
strictwitness1_SOURCES = strictwitness1.cc
if ENABLE_STATIC
TESTS += strictwitnessfailure1
strictwitnessfailure1_SOURCES = strictwitnessfailure1.cc
strictwitnessfailure1_LDFLAGS = -static
endif

TESTS += strictoptimization1 strictoptimizationpolicy1
strictoptimization1_SOURCES = strictoptimization1.cc
strictoptimizationpolicy1_SOURCES = strictoptimizationpolicy1.cc
if ENABLE_STATIC
TESTS += strictoptimizationfailure1
strictoptimizationfailure1_SOURCES = strictoptimizationfailure1.cc
strictoptimizationfailure1_LDFLAGS = -static
endif

TESTS += primitivepivots1
primitivepivots1_SOURCES = primitivepivots1.cc

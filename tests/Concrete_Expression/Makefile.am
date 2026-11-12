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

include $(top_srcdir)/tests/configured_tools.am

AUTOMAKE_OPTIONS = serial-tests

if VALGRIND_TESTS_ENABLED

CHECKER = \
libtool --mode=execute \
$(VALGRIND) --tool=memcheck -q --trace-children=yes --leak-check=yes \
--num-callers=40 --leak-resolution=high \
--suppressions=$(top_srcdir)/tests/valgrind_suppressions

else !VALGRIND_TESTS_ENABLED

CHECKER =

endif !VALGRIND_TESTS_ENABLED

TESTS_ENVIRONMENT = $(ppl_configured_grep_environment) $(CHECKER)

AM_CPPFLAGS = \
$(TEST_CPPFLAGS) \
-I$(top_builddir)/src \
-I$(top_srcdir)/src \
-I$(top_srcdir)/tests \
-I$(top_srcdir)/utils \
@extra_includes@ \
@debug_flag@

LDADD = \
$(top_builddir)/utils/libppl_utils.a \
$(top_builddir)/tests/libppl_tests.a \
$(top_builddir)/src/libppl.la \
@extra_libraries@

ALL_TESTS = \
C_Expr \
affineformcontracts1 \
castcontracts1 \
floatingcontracts1 \
legacyarithmetic1 \
ibmroundoff1 \
linearize \
digitalfilters1 \
bdshape1 \
bdshape2 \
octagonalreflection1 \
octagonalshape1 \
octagonalshape2 \
polyhedron1 \
polyhedron2

BUGS =


# There are platforms where no floating-point type is supported.
if SUPPORTED_SOME_FLOATING_POINT_TYPE

check_PROGRAMS = $(ALL_TESTS) $(BUGS)

TESTS = run_tests.stamp

endif SUPPORTED_SOME_FLOATING_POINT_TYPE


# This will be overridden by the `run_tests' script.
if SUPPORTED_FLOAT
FLOAT_FLAGS = \
-DANALYZER_FP_FORMAT=float -DANALYZED_FP_FORMAT=IEEE754_SINGLE
else
if SUPPORTED_DOUBLE
DOUBLE_FLAGS = \
-DANALYZER_FP_FORMAT=double -DANALYZED_FP_FORMAT=IEEE754_DOUBLE
else
if SUPPORTED_LONG_DOUBLE
LONG_DOUBLE_FLAGS = \
-DANALYZER_FP_FORMAT=long_double -DANALYZED_FP_FORMAT=IEEE754_QUAD
endif
endif
endif

TEST_CPPFLAGS = $(FLOAT_FLAGS) $(DOUBLE_FLAGS) $(LONG_DOUBLE_FLAGS)

dist_check_SCRIPTS = run_tests

.PHONY: run_tests.stamp
run_tests.stamp: run_tests
	+$(AM_V_at)MAKE="$(MAKE)" $(srcdir)/run_tests
	$(AM_V_at)echo "true" >run_tests.stamp
	$(AM_V_at)chmod +x run_tests.stamp

XFAIL_TESTS =

# Do not change the ordering in what follows.
# Analyzer format should be less precise or equal than analyzed format.
if SUPPORTED_FLOAT
FLOAT_INSTANCES= \
float/IEEE754_SINGLE \
float/IEEE754_DOUBLE \
float/IEEE754_QUAD
endif
if SUPPORTED_DOUBLE
DOUBLE_INSTANCES= \
double/IEEE754_DOUBLE \
double/IEEE754_QUAD
endif
if SUPPORTED_LONG_DOUBLE
LONG_DOUBLE_INSTANCES= \
long_double/IEEE754_QUAD
endif

# Do not change the ordering in what follows.
INSTANCES = \
$(FLOAT_INSTANCES) \
$(DOUBLE_INSTANCES) \
$(LONG_DOUBLE_INSTANCES)

# These lists are read by run_tests; stdout must contain only their values.
print_check_PROGRAMS:
	$(AM_V_at)echo $(check_PROGRAMS)

print_INSTANCES:
if THOROUGH_MAKE_CHECK
	$(AM_V_at)echo $(INSTANCES)
else
	$(AM_V_at)set -- $(INSTANCES); echo "$$1"
endif


#
# Sources for the tests
#

C_Expr_SOURCES = C_Expr_defs.hh C_Expr_inlines.hh C_Expr.cc

affineformcontracts1_SOURCES = affineformcontracts1.cc

castcontracts1_SOURCES = castcontracts1.cc

floatingcontracts1_SOURCES = floatingcontracts1.cc

legacyarithmetic1_SOURCES = legacyarithmetic1.cc

ibmroundoff1_SOURCES = ibmroundoff1.cc

bdshape1_SOURCES = bdshape1.cc

bdshape2_SOURCES = bdshape2.cc

digitalfilters1_SOURCES = digitalfilters1.cc

linearize_SOURCES = linearize.cc

octagonalreflection1_SOURCES = octagonalreflection1.cc

octagonalshape1_SOURCES = octagonalshape1.cc

octagonalshape2_SOURCES = octagonalshape2.cc

polyhedron1_SOURCES = polyhedron1.cc

polyhedron2_SOURCES = polyhedron2.cc


CLEANFILES = \
run_tests.stamp


DISTCLEANFILES = \
dirty_marker


$(top_builddir)/utils/libppl_utils.a:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/utils libppl_utils.a

$(top_builddir)/tests/libppl_tests.a:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/tests libppl_tests.a

$(top_builddir)/src/libppl.la:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/src libppl.la

ALL_TESTS += bdreducedimages1
bdreducedimages1_SOURCES = bdreducedimages1.cc

ALL_TESTS += mutableconcreteviews1
mutableconcreteviews1_SOURCES = mutableconcreteviews1.cc

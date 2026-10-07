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
# site: http://bugseng.com/products/ppl/ .

if VALGRIND_TESTS_ENABLED

CHECKER = \
$(VALGRIND) --tool=memcheck -q --trace-children=yes --leak-check=yes \
--num-callers=40 --leak-resolution=high \
--suppressions=$(top_srcdir)/tests/valgrind_suppressions

else !VALGRIND_TESTS_ENABLED

CHECKER =

endif !VALGRIND_TESTS_ENABLED

TESTS_ENVIRONMENT = $(CHECKER)

include $(top_srcdir)/tests/test_driver.am

AM_CPPFLAGS = \
-I$(top_builddir)/interfaces/C \
@extra_includes@ \
@debug_flag@ \
$(domain_cppflags)

# Test only the domain wrappers selected by --enable-instantiations.
domain_cppflags = `echo '@required_instantiations_c_cxx_objects@' | \
$(SED) -e 's/ppl_c_/-DPPL_TEST_/g' -e 's/\.lo//g'`

if GCC

if HOST_OS_MINGW

# MinGW's <stdlib.h> cannot be compiled in c89 mode.
AM_CFLAGS = -pedantic -std=gnu89

else !HOST_OS_MINGW

AM_CFLAGS = -pedantic -std=c89
endif !HOST_OS_MINGW

endif GCC

check_LIBRARIES = libppl_c_tests.a

libppl_c_tests_a_SOURCES = \
ppl_c_test.cc

# Dummy C++ source to cause C++ linking.
nodist_EXTRA_libppl_c_tests_a_SOURCES = \
dummy.cc

libppl_c_tests_a_CPPFLAGS = \
-I$(top_builddir)/interfaces/C \
@extra_includes@

LDADD = \
libppl_c_tests.a \
$(top_builddir)/interfaces/C/libppl_c.la \
@extra_libraries@

TESTS = \
formatted_output \
grid_generator_expression \
polyhedra \
domains \
ownership \
ownership_allocations \
partitions \
powersets \
pip_test \
watchdog1 \
weightwatch1


#
# Sources for the tests
#

formatted_output_SOURCES = \
formatted_output.c \
print_to_buffer.h \
print_to_buffer.c

# Dummy C++ source to cause C++ linking.
# FIXME: why isn't enough to do this for libppl_c_tests.a?
nodist_EXTRA_formatted_output_SOURCES = \
dummy.cc

grid_generator_expression_SOURCES = grid_generator_expression.c
nodist_EXTRA_grid_generator_expression_SOURCES = dummy.cc

polyhedra_SOURCES = polyhedra.c
nodist_EXTRA_polyhedra_SOURCES = dummy.cc

domains_SOURCES = domains.c
nodist_EXTRA_domains_SOURCES = dummy.cc

ownership_SOURCES = ownership.c
nodist_EXTRA_ownership_SOURCES = dummy.cc

ownership_allocations_SOURCES = ownership_allocations.cc
ownership_allocations_CPPFLAGS = $(AM_CPPFLAGS) \
-I$(top_builddir)/src -I$(top_srcdir)/interfaces
ownership_allocations_LDADD = \
libppl_c_tests.a \
$(top_builddir)/interfaces/C/libppl_c.la \
$(top_builddir)/src/libppl.la \
@extra_libraries@

partitions_SOURCES = partitions.c
nodist_EXTRA_partitions_SOURCES = dummy.cc

powersets_SOURCES = powersets.c
nodist_EXTRA_powersets_SOURCES = dummy.cc

pip_test_SOURCES = \
pip_test.c

# Dummy C++ source to cause C++ linking.
# FIXME: why isn't enough to do this for libppl_c_tests.a?
nodist_EXTRA_pip_test_SOURCES = \
dummy.cc

watchdog1_SOURCES = \
watchdog1.c

# Dummy C++ source to cause C++ linking.
# FIXME: why isn't enough to do this for libppl_c_tests.a?
nodist_EXTRA_watchdog1_SOURCES = \
dummy.cc

weightwatch1_SOURCES = \
weightwatch1.c

# Dummy C++ source to cause C++ linking.
# FIXME: why isn't enough to do this for libppl_c_tests.a?
nodist_EXTRA_weightwatch1_SOURCES = \
dummy.cc


noinst_HEADERS = \
ppl_c_test.h

XFAIL_TESTS =

check_PROGRAMS = $(TESTS) $(BUGS)

BUGS =

EXTRA_DIST = check_domain_dependencies

# Pass the compiler and its flags as separate arguments, as for a normal
# compilation, so the script also works with compiler wrappers.
# Each case supplies its own PPL headers instead of the configured domains.
check-local:
	$(SHELL) "$(srcdir)/check_domain_dependencies" \
	  "$(top_srcdir)" "$(top_builddir)" "$(M4)" \
	  $(CC) $(DEFS) $(DEFAULT_INCLUDES) @extra_includes@ $(CPPFLAGS) \
	  $(AM_CFLAGS) $(CFLAGS)

$(top_builddir)/interfaces/C/libppl_c.la:
	$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces/C libppl_c.la

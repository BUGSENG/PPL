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
include $(top_srcdir)/tests/test_capabilities.am

AM_CPPFLAGS = \
-I$(top_builddir)/interfaces/C \
@extra_includes@ \
@debug_flag@ \
$(domain_cppflags)

# Test only the domain wrappers selected by --enable-instantiations.
domain_cppflags = `echo '@required_instantiations_c_cxx_objects@' | \
$(SED) -e 's/ppl_c_/-DPPL_TEST_/g' -e 's/\.lo//g'`

if GCC

AM_CFLAGS = -pedantic

# Exercise older client-header modes separately from the configured C18 build.
if HOST_OS_MINGW

# MinGW's <stdlib.h> cannot be compiled in c89 mode.
legacy_c_client_flags = -std=gnu89

else !HOST_OS_MINGW

legacy_c_client_flags = -std=c89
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
box_widening \
ccontractsspec1 \
cerrorsspec1 \
deterministictimeouts1 \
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

ccontractsspec1_SOURCES = ccontractsspec1.cc
ccontractsspec1_CPPFLAGS = $(AM_CPPFLAGS) \
-I$(top_builddir)/src -I$(top_srcdir)/interfaces/C \
-I$(top_srcdir)/interfaces
ccontractsspec1_LDADD = \
libppl_c_tests.a \
$(top_builddir)/interfaces/C/libppl_c.la \
$(top_builddir)/src/libppl.la \
@extra_libraries@

cerrorsspec1_SOURCES = cerrorsspec1.cc
cerrorsspec1_CPPFLAGS = $(ccontractsspec1_CPPFLAGS)
cerrorsspec1_LDADD = $(ccontractsspec1_LDADD)

deterministictimeouts1_SOURCES = deterministictimeouts1.cc
deterministictimeouts1_CPPFLAGS = $(ccontractsspec1_CPPFLAGS)
deterministictimeouts1_LDADD = $(ccontractsspec1_LDADD)

formatted_output_SOURCES = \
formatted_output.c \
print_to_buffer.h \
print_to_buffer.c

# A consumer selects its linker from its own sources, independently of
# libppl_c_tests.a. Keep a dummy C++ source for this executable's link rule.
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

box_widening_SOURCES = box_widening.c
nodist_EXTRA_box_widening_SOURCES = dummy.cc

powersets_SOURCES = powersets.c
nodist_EXTRA_powersets_SOURCES = dummy.cc

pip_test_SOURCES = \
pip_test.c

# Select this executable's C++ linker independently of the helper archive.
nodist_EXTRA_pip_test_SOURCES = \
dummy.cc

watchdog1_SOURCES = \
watchdog1.c

# Select this executable's C++ linker independently of the helper archive.
nodist_EXTRA_watchdog1_SOURCES = \
dummy.cc

weightwatch1_SOURCES = \
weightwatch1.c

# Select this executable's C++ linker independently of the helper archive.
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
	$(AM_V_at)$(SHELL) "$(srcdir)/check_domain_dependencies" \
	  "$(top_srcdir)" "$(top_builddir)" "$(M4)" \
	  $(CC) $(DEFS) $(DEFAULT_INCLUDES) @extra_includes@ $(CPPFLAGS) \
	  $(AM_CFLAGS) $(CFLAGS)
if GCC
	$(AM_V_at)$(SHELL) "$(srcdir)/check_domain_dependencies" \
	  "$(top_srcdir)" "$(top_builddir)" "$(M4)" \
	  $(CC) $(DEFS) $(DEFAULT_INCLUDES) @extra_includes@ $(CPPFLAGS) \
	  $(AM_CFLAGS) $(CFLAGS) $(legacy_c_client_flags)
endif GCC

$(top_builddir)/interfaces/C/libppl_c.la:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces/C libppl_c.la

TESTS += compositeconversions
compositeconversions_SOURCES = compositeconversions.c

TESTS += newoperations
newoperations_SOURCES = newoperations.c
nodist_EXTRA_newoperations_SOURCES = dummy.cc

#/** @file
# @satisfies PPL-SPEC-001703 Installs the selected interface artifacts in configured directories.
# */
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

AUTOMAKE_OPTIONS = -Wno-unsupported

SICSTUS_CFLI_FILES = sicstus_cfli.h sicstus_cfli.ic

EXTRA_DIST = \
README.sicstus.md \
ppl_interface_generator_sicstus_sd_cc.m4 \
$(SICSTUS_CFLI_FILES) \
ppl_sicstus.pl \
sp_clpq.pl \
sp_pl_check.pl \
sp_prolog_generated_test.pl

AM_CPPFLAGS = \
-I$(top_srcdir)/interfaces \
-I$(top_srcdir)/interfaces/Prolog \
-I$(top_builddir)/interfaces/Prolog \
-I$(top_builddir)/src \
$(SICSTUS_PROLOG_INCLUDE_OPTIONS) \
@extra_includes@

interface_generator_dependencies = \
$(top_builddir)/interfaces/ppl_interface_instantiations.m4 \
../../ppl_interface_generator_common.m4 \
../../ppl_interface_generator_common_dat.m4 \
../../ppl_interface_generator_copyright \
../../ppl_interface_generator_common_procedure_generators.m4 \
../ppl_interface_generator_prolog_procedure_generators.m4 \
../ppl_interface_generator_prolog_systems.m4 \
ppl_interface_generator_sicstus_sd_cc.m4

ppl_sicstus_sd.cc: $(interface_generator_dependencies)
	$(AM_V_GEN)$(M4) --prefix-builtin -I../.. -I$(srcdir)/.. -I$(srcdir)/../.. \
           $(srcdir)/ppl_interface_generator_sicstus_sd_cc.m4 > $@

bin_PROGRAMS = ppl_sicstus
ppl_sicstus_SOURCES = sicstus_boot.c
ppl_sicstus_CPPFLAGS = \
$(AM_CPPFLAGS) \
-DPPL_SICSTUS_RUNTIME_DIR='"$(SICSTUS_RUNTIME_DIR)"'

noinst_LTLIBRARIES = libppl_sicstus.la
sicstusdatadir = $(pkglibdir)

if ENABLE_SHARED

sicstusdata_DATA = ppl_sicstus.pl ppl_sicstus.s.o

noinst_LTLIBRARIES += libppl_sicstus_dynamic.la
pkglib_LTLIBRARIES = ppl_sicstus.la
ppl_sicstus_la_SOURCES =
nodist_ppl_sicstus_la_SOURCES = ppl_sicstus_shared_glue.c
ppl_sicstus_la_CPPFLAGS = $(libppl_sicstus_dynamic_la_CPPFLAGS)
ppl_sicstus_la_LIBADD = libppl_sicstus_dynamic.la
ppl_sicstus_la_LINK = $(CXXLINK) $(ppl_sicstus_la_LDFLAGS)
ppl_sicstus_la_LDFLAGS = \
-module \
-avoid-version \
-shrext $(SICSTUS_FOREIGN_RESOURCE_SUFFIX) \
-rpath $(pkglibdir)

if BUILD_SICSTUS_PROLOG_INTERFACE

all-local: ppl_sicstus$(SICSTUS_FOREIGN_RESOURCE_SUFFIX)

ppl_sicstus$(SICSTUS_FOREIGN_RESOURCE_SUFFIX): ppl_sicstus.la
	$(AM_V_GEN)rm -f $@
	$(AM_V_at)$(LN_S) .libs/$@ $@

endif BUILD_SICSTUS_PROLOG_INTERFACE

ppl_sicstus_shared_glue.c: ppl_sicstus.pl Makefile
	$(AM_V_GEN)"$(SICSTUS_SPLFR)" --nocompile --namebase=ppl_sicstus_shared \
		$(srcdir)/ppl_sicstus.pl

else !ENABLE_SHARED

sicstusdata_DATA = ppl_sicstus.pl

endif !ENABLE_SHARED

libppl_sicstus_la_SOURCES = \
ppl_prolog_sysdep.hh \
sicstus_efli.hh \
sicstus_efli.cc

nodist_libppl_sicstus_la_SOURCES = \
ppl_sicstus_sd.cc \
../ppl_prolog_common.cc

nodist_EXTRA_libppl_sicstus_la_SOURCES = \
../ppl_prolog_Int8_Box.cc \
../ppl_prolog_Int16_Box.cc \
../ppl_prolog_Int32_Box.cc \
../ppl_prolog_Int64_Box.cc \
../ppl_prolog_Uint8_Box.cc \
../ppl_prolog_Uint16_Box.cc \
../ppl_prolog_Uint32_Box.cc \
../ppl_prolog_Uint64_Box.cc \
../ppl_prolog_Float_Box.cc \
../ppl_prolog_Double_Box.cc \
../ppl_prolog_Long_Double_Box.cc \
../ppl_prolog_Rational_Box.cc \
../ppl_prolog_Z_Box.cc \
../ppl_prolog_BD_Shape_int8_t.cc \
../ppl_prolog_BD_Shape_int16_t.cc \
../ppl_prolog_BD_Shape_int32_t.cc \
../ppl_prolog_BD_Shape_int64_t.cc \
../ppl_prolog_BD_Shape_float.cc \
../ppl_prolog_BD_Shape_double.cc \
../ppl_prolog_BD_Shape_long_double.cc \
../ppl_prolog_BD_Shape_mpq_class.cc \
../ppl_prolog_BD_Shape_mpz_class.cc \
../ppl_prolog_Octagonal_Shape_int8_t.cc \
../ppl_prolog_Octagonal_Shape_int16_t.cc \
../ppl_prolog_Octagonal_Shape_int32_t.cc \
../ppl_prolog_Octagonal_Shape_int64_t.cc \
../ppl_prolog_Octagonal_Shape_float.cc \
../ppl_prolog_Octagonal_Shape_double.cc \
../ppl_prolog_Octagonal_Shape_long_double.cc \
../ppl_prolog_Octagonal_Shape_mpq_class.cc \
../ppl_prolog_Octagonal_Shape_mpz_class.cc \
../ppl_prolog_Polyhedron.cc \
../ppl_prolog_Grid.cc \
../ppl_prolog_Pointset_Powerset_Int8_Box.cc \
../ppl_prolog_Pointset_Powerset_Int16_Box.cc \
../ppl_prolog_Pointset_Powerset_Int32_Box.cc \
../ppl_prolog_Pointset_Powerset_Int64_Box.cc \
../ppl_prolog_Pointset_Powerset_Uint8_Box.cc \
../ppl_prolog_Pointset_Powerset_Uint16_Box.cc \
../ppl_prolog_Pointset_Powerset_Uint32_Box.cc \
../ppl_prolog_Pointset_Powerset_Uint64_Box.cc \
../ppl_prolog_Pointset_Powerset_Float_Box.cc \
../ppl_prolog_Pointset_Powerset_Double_Box.cc \
../ppl_prolog_Pointset_Powerset_Long_Double_Box.cc \
../ppl_prolog_Pointset_Powerset_Rational_Box.cc \
../ppl_prolog_Pointset_Powerset_Z_Box.cc \
../ppl_prolog_Pointset_Powerset_BD_Shape_int8_t.cc \
../ppl_prolog_Pointset_Powerset_BD_Shape_int16_t.cc \
../ppl_prolog_Pointset_Powerset_BD_Shape_int32_t.cc \
../ppl_prolog_Pointset_Powerset_BD_Shape_int64_t.cc \
../ppl_prolog_Pointset_Powerset_BD_Shape_float.cc \
../ppl_prolog_Pointset_Powerset_BD_Shape_double.cc \
../ppl_prolog_Pointset_Powerset_BD_Shape_long_double.cc \
../ppl_prolog_Pointset_Powerset_BD_Shape_mpq_class.cc \
../ppl_prolog_Pointset_Powerset_BD_Shape_mpz_class.cc \
../ppl_prolog_Pointset_Powerset_Octagonal_Shape_int8_t.cc \
../ppl_prolog_Pointset_Powerset_Octagonal_Shape_int16_t.cc \
../ppl_prolog_Pointset_Powerset_Octagonal_Shape_int32_t.cc \
../ppl_prolog_Pointset_Powerset_Octagonal_Shape_int64_t.cc \
../ppl_prolog_Pointset_Powerset_Octagonal_Shape_float.cc \
../ppl_prolog_Pointset_Powerset_Octagonal_Shape_double.cc \
../ppl_prolog_Pointset_Powerset_Octagonal_Shape_long_double.cc \
../ppl_prolog_Pointset_Powerset_Octagonal_Shape_mpq_class.cc \
../ppl_prolog_Pointset_Powerset_Octagonal_Shape_mpz_class.cc \
../ppl_prolog_Pointset_Powerset_C_Polyhedron.cc \
../ppl_prolog_Pointset_Powerset_NNC_Polyhedron.cc \
../ppl_prolog_Pointset_Powerset_Grid.cc \
../ppl_prolog_Constraints_Product_C_Polyhedron_Grid.cc \
../ppl_prolog_Constraints_Product_NNC_Polyhedron_Grid.cc \
../ppl_prolog_Constraints_Product_Grid_C_Polyhedron.cc \
../ppl_prolog_Constraints_Product_Grid_NNC_Polyhedron.cc \
../ppl_prolog_Shape_Preserving_Product_C_Polyhedron_Grid.cc \
../ppl_prolog_Shape_Preserving_Product_NNC_Polyhedron_Grid.cc \
../ppl_prolog_Shape_Preserving_Product_Grid_C_Polyhedron.cc \
../ppl_prolog_Shape_Preserving_Product_Grid_NNC_Polyhedron.cc

if NO_UNDEFINED

NO_UNDEFINED_FLAG = -no-undefined

endif NO_UNDEFINED

libppl_sicstus_la_LIBADD = \
@required_instantiations_prolog_cxx_objects@ \
$(top_builddir)/src/libppl.la \
@extra_libraries@

libppl_sicstus_la_DEPENDENCIES = \
@required_instantiations_prolog_cxx_objects@ \
$(top_builddir)/src/libppl.la

libppl_sicstus_la_LDFLAGS = \
$(NO_UNDEFINED_FLAG) \
-module \
-avoid-version

if ENABLE_SHARED

# SICStus uses different API dispatch tables for prelinked and dynamically
# loaded resources, so every interface object needs a separate dynamic build.
libppl_sicstus_dynamic_la_CPPFLAGS = \
$(AM_CPPFLAGS) \
-DSPDLL=1 \
-DSP_RESNAME=ppl_0x5Fsicstus

libppl_sicstus_dynamic_la_SOURCES = $(libppl_sicstus_la_SOURCES)
nodist_libppl_sicstus_dynamic_la_SOURCES = $(nodist_libppl_sicstus_la_SOURCES)
nodist_EXTRA_libppl_sicstus_dynamic_la_SOURCES = $(nodist_EXTRA_libppl_sicstus_la_SOURCES)

libppl_sicstus_dynamic_la_LIBADD = \
$(SICSTUS_DYNAMIC_DOMAIN_OBJECTS) \
$(top_builddir)/src/libppl.la \
@extra_libraries@

libppl_sicstus_dynamic_la_DEPENDENCIES = \
$(SICSTUS_DYNAMIC_DOMAIN_OBJECTS) \
$(top_builddir)/src/libppl.la
libppl_sicstus_dynamic_la_LDFLAGS = $(libppl_sicstus_la_LDFLAGS)

endif ENABLE_SHARED

# Configure selects the SICStus runtime linkage separately from PPL's
# shared/static selection and arranges lookup of the installed boot files.
ppl_sicstus$(EXEEXT): $(ppl_sicstus_OBJECTS) ppl_sicstus.s.o $(top_builddir)/src/libppl.la Makefile
	$(AM_V_GEN)$(LIBTOOL) $(AM_V_lt) --mode=link --tag=CXX \
		"$(SICSTUS_SPLD)" $(SICSTUS_TOOL_CXX_OPTIONS) \
			$(SICSTUS_SPLD_RUNTIME_OPTIONS) --development --main=prolog --userhook \
			--cflag="$(AM_CPPFLAGS) $(CPPFLAGS) $(CFLAGS)" \
			--resources=ppl_sicstus.s.o -o $@ \
			$(ppl_sicstus_OBJECTS) \
			$(top_builddir)/src/libppl.la \
			$(AM_LDFLAGS) $(LDFLAGS) @extra_libraries@ $(LIBS)

if ENABLE_STATIC

ppl_sicstus.s.o: ppl_sicstus.pl libppl_sicstus.la Makefile
	$(AM_V_GEN)"$(SICSTUS_SPLFR)" $(SICSTUS_TOOL_CXX_OPTIONS) --static \
		--namebase=ppl_sicstus_static \
		--cflag="$(AM_CPPFLAGS) $(CPPFLAGS) $(CFLAGS)" -o $@ \
		$(srcdir)/ppl_sicstus.pl \
		ppl_sicstus_sd.o \
		sicstus_efli.o \
		ppl_prolog_common.o \
		`echo @required_instantiations_prolog_cxx_objects@ | $(SED) -e "s/\.lo/.o/g"`

else !ENABLE_STATIC

ppl_sicstus.s.o: ppl_sicstus.pl libppl_sicstus.la Makefile
	$(AM_V_GEN)"$(SICSTUS_SPLFR)" $(SICSTUS_TOOL_CXX_OPTIONS) --static \
		--namebase=ppl_sicstus_static \
		--cflag="$(AM_CPPFLAGS) $(CPPFLAGS) $(CFLAGS)" -o $@ \
		$(srcdir)/ppl_sicstus.pl \
		.libs/ppl_sicstus_sd.o \
		.libs/sicstus_efli.o \
		.libs/ppl_prolog_common.o \
		`echo @required_instantiations_prolog_cxx_objects@ | $(SED) -e "s/\([^. ]*\)\.lo/.libs\/\1.o/g"`

endif !ENABLE_STATIC

CLPQ_TESTS_NONSTRICT = \
ack.clpq \
ackn.clpq \
fib.clpq \
mc91.clpq \
smm.clpq \
sumto.clpq \
tak.clpq

CLPQ_TESTS_STRICT = \
schedule.clpq

CLPQ_TESTS = $(CLPQ_TESTS_NONSTRICT) $(CLPQ_TESTS_STRICT)

COEFFICIENT_MNEMONIC = @coefficient_mnemonic@

if ASSERTIONS_ENABLED

EXPECTED_CLPQ = $(srcdir)/../tests/expected_clpq_$(COEFFICIENT_MNEMONIC)_a
EXPECTED_CLPQ2 = $(srcdir)/../tests/expected_clpq2_$(COEFFICIENT_MNEMONIC)_a
EXPECTED_PCHK = $(srcdir)/../tests/expected_pchk_$(COEFFICIENT_MNEMONIC)_a

else !ASSERTIONS_ENABLED

EXPECTED_CLPQ = $(srcdir)/../tests/expected_clpq_$(COEFFICIENT_MNEMONIC)
EXPECTED_CLPQ2 = $(srcdir)/../tests/expected_clpq2_$(COEFFICIENT_MNEMONIC)
EXPECTED_PCHK = $(srcdir)/../tests/expected_pchk_$(COEFFICIENT_MNEMONIC)

endif !ASSERTIONS_ENABLED

LEGACY_TEST_DRIVER_SOURCE = sp_pl_check.pl
LEGACY_TEST_DRIVER = sp_pl_check_selected.pl
include $(top_srcdir)/interfaces/Prolog/tests/legacy_test_driver.am
include $(top_srcdir)/interfaces/Prolog/tests/generated_test_driver.am

# The selected legacy driver resides in the build directory. SICStus resolves
# its relative ensure_loaded directive there, independently of VPATH.
test-loader.stamp: $(srcdir)/ppl_sicstus.pl Makefile
	$(AM_V_GEN)if test "$(abs_srcdir)" != "$(abs_builddir)"; then \
	  cp -f "$(srcdir)/ppl_sicstus.pl" ppl_sicstus.pl; \
	fi
	$(AM_V_at)touch $@

clean-local:
	$(AM_V_at)if test "$(abs_srcdir)" != "$(abs_builddir)"; then \
	  rm -f ppl_sicstus.pl; \
	fi

check-local: pl_check_test $(LEGACY_POLYHEDRON_TESTS) ppl_prolog_generated_test

pl_check_test: test-loader.stamp ppl_sicstus ppl_sicstus.pl $(LEGACY_TEST_DRIVER) ../tests/pl_check_selected.pl $(LEGACY_EXPECTED_PCHK)
	$(AM_V_at)cp -f ../tests/pl_check_selected.pl pl_check.pl
	$(AM_V_at)$(LIBTOOL) $(AM_V_lt) --mode=execute \
		-dlopen ../../../src/libppl.la \
		./ppl_sicstus -l $(LEGACY_TEST_DRIVER) \
        --goal "main."  \
			>obtained_pchk
	$(AM_V_at)rm -f pl_check.pl
	$(AM_V_at)diff -u --ignore-all-space $(LEGACY_EXPECTED_PCHK) obtained_pchk

$(CLPQ_TESTS):
	$(AM_V_GEN)cp -f $(srcdir)/../tests/$@ .

clpq_test: ppl_sicstus ppl_sicstus.pl sp_clpq.pl ../tests/clpq.pl ../tests/script_clpq $(EXPECTED_CLPQ) $(CLPQ_TESTS)
	$(AM_V_at)$(LIBTOOL) $(AM_V_lt) --mode=execute \
	  -dlopen ../../../src/libppl.la \
	  ./ppl_sicstus -l $(srcdir)/sp_clpq.pl \
	    --goal "main('$(top_srcdir)/interfaces/Prolog/tests/clpq')." \
	      <$(srcdir)/../tests/script_clpq >obtained_clpq
	$(AM_V_at)diff -u --ignore-all-space $(EXPECTED_CLPQ) obtained_clpq

clpq2_test: ppl_sicstus ppl_sicstus.pl sp_clpq.pl ../tests/clpq2.pl ../tests/script_clpq2 $(EXPECTED_CLPQ2) $(CLPQ_TESTS)
	$(AM_V_at)$(LIBTOOL) $(AM_V_lt) --mode=execute \
          -dlopen ../../../src/libppl.la \
	  ./ppl_sicstus -l $(srcdir)/sp_clpq.pl \
	    --goal "main('$(top_srcdir)/interfaces/Prolog/tests/clpq2')." \
	      <$(srcdir)/../tests/script_clpq2 >obtained_clpq2
	$(AM_V_at)diff -u --ignore-all-space $(EXPECTED_CLPQ2) obtained_clpq2

ppl_prolog_generated_test: ppl_sicstus ppl_sicstus.pl sp_prolog_generated_test.pl ../tests/ppl_prolog_generated_test_main.pl ../tests/expected_pgt
	$(AM_V_at)cp -f $(srcdir)/../tests/ppl_prolog_generated_test_common.pl .
	$(AM_V_at)cp -f ../tests/ppl_prolog_generated_test_main.pl .
	$(AM_V_at)$(LIBTOOL) $(AM_V_lt) --mode=execute \
		-dlopen ../../../src/libppl.la \
		./ppl_sicstus -l $(srcdir)/sp_prolog_generated_test.pl \
        --goal "main."  \
			>obtained_pgt
	$(AM_V_at)rm -f ppl_prolog_generated_test_common.pl
	$(AM_V_at)rm -f ppl_prolog_generated_test_main.pl
	$(AM_V_at)diff -u --ignore-all-space $(srcdir)/../tests/expected_pgt obtained_pgt

CLEANFILES = \
test-loader.stamp \
$(LEGACY_TEST_DRIVER_CLEAN) \
ppl_sicstus_sd.cc \
ppl_sicstus_static_glue.c ppl_sicstus_static_glue.h \
ppl_sicstus_shared_glue.c ppl_sicstus_shared_glue.h

MOSTLYCLEANFILES = \
@required_instantiations_prolog_cxx_objects@ \
$(SICSTUS_DYNAMIC_DOMAIN_OBJECTS) \
ppl_sicstus.s.o ppl_sicstus$(SICSTUS_FOREIGN_RESOURCE_SUFFIX) \
$(CLPQ_TESTS) \
obtained_clpq obtained_clpq2 obtained_pchk obtained_pgt

$(top_builddir)/interfaces/ppl_interface_instantiations.m4:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces ppl_interface_instantiations.m4

# A selection of these files, which depends on the configure options,
# is built by the `ppl_prolog_domains.cc.stamp' in parent's directory
# makefile.
$(nodist_EXTRA_libppl_sicstus_la_SOURCES):

# The foreign resources and executable link the core library. Build it
# recursively when this backend is invoked directly before the src directory.
$(top_builddir)/src/libppl.la:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/src libppl.la

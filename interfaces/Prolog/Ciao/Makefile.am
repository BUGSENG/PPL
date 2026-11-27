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

CIAO_CFLI_FILES = ciao_cfli.hh

EXTRA_DIST = \
ppl_interface_generator_ciao_pl.m4 \
$(CIAO_CFLI_FILES) \
ciao_clpq.pl \
ciao_clpq2.pl \
ciao_pl_check.pl \
ppl_interface_generator_ciao_prolog_generated_test_pl.m4 \
README.ciao.md

if ENABLE_SHARED

AM_CPPFLAGS = \
-I$(top_srcdir)/interfaces \
-I$(top_srcdir)/interfaces/Prolog \
-I$(top_builddir)/interfaces/Prolog \
-I$(top_builddir)/src \
$(CIAO_PROLOG_INCLUDE_OPTIONS) \
@extra_includes@

interface_generator_dependencies = \
$(top_builddir)/interfaces/ppl_interface_instantiations.m4 \
../../ppl_interface_generator_common.m4 \
../../ppl_interface_generator_common_dat.m4 \
../../ppl_interface_generator_copyright \
../../ppl_interface_generator_common_procedure_generators.m4 \
../ppl_interface_generator_prolog_procedure_generators.m4 \
../ppl_interface_generator_prolog_systems.m4 \
ppl_interface_generator_ciao_pl.m4 \
ppl_interface_generator_ciao_prolog_generated_test_pl.m4

pkglib_LTLIBRARIES = libppl_ciao.la

libppl_ciao_la_SOURCES = \
ppl_prolog_sysdep.hh \
ciao_efli.hh \
ciao_efli.cc

nodist_libppl_ciao_la_SOURCES = \
../ppl_prolog_common.cc

nodist_EXTRA_libppl_ciao_la_SOURCES = \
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

libppl_ciao_la_LIBADD = \
@required_instantiations_prolog_cxx_objects@ \
$(top_builddir)/src/libppl.la \
@extra_libraries@

libppl_ciao_la_DEPENDENCIES = \
@required_instantiations_prolog_cxx_objects@

libppl_ciao_la_LDFLAGS = \
$(NO_UNDEFINED_FLAG) \
-shared \
-avoid-version

# Keep the complete foreign module together.  Ciao checks its generated
# sources and objects even when a compiled foreign library is available.
ciaodatadir = $(pkglibdir)

# Keep the build directory out of the Mach-O module ID.
ciao_module_install_name = \
$(if $(filter .dylib,$(CIAO_SO_EXT)),@rpath/ppl_ciao_$(CIAO_PLATFORM)$(CIAO_SO_EXT))

ciao_generated_module_files = \
ppl_ciao.itf \
ppl_ciao_$(CIAO_PLATFORM)_glue.c \
ppl_ciao_$(CIAO_PLATFORM)_glue.o \
ppl_ciao_$(CIAO_PLATFORM).a \
ppl_ciao_$(CIAO_PLATFORM)$(CIAO_SO_EXT)

nodist_ciaodata_DATA = \
ppl_ciao.pl \
ppl_ciao.po \
$(ciao_generated_module_files)

# Preserve their build order so importing the installed module does not
# attempt to regenerate files in a possibly read-only installation.
install-data-hook:
	$(AM_V_at)for file in $(nodist_ciaodata_DATA); do \
	  touch -r "$$file" "$(DESTDIR)$(ciaodatadir)/$$file" || exit 1; \
	done

$(ciao_generated_module_files): ppl_ciao.po
	$(AM_V_at)test -f $@

ppl_ciao.pl: $(interface_generator_dependencies) Makefile
	$(AM_V_GEN)$(M4) --prefix-builtin -I../.. -I$(srcdir)/.. -I$(srcdir)/../.. \
           -Dm4_ciao_library_dir='$(pkglibdir)' \
           -Dm4_ciao_needs_rpath='@CIAO_NEEDS_RPATH@' \
           -Dm4_ciao_module_install_name='$(ciao_module_install_name)' \
           $(srcdir)/ppl_interface_generator_ciao_pl.m4 > $@

ciao_prolog_generated_test.pl: $(interface_generator_dependencies)
	$(AM_V_GEN)$(M4) --prefix-builtin -I../.. -I$(srcdir)/.. -I$(srcdir)/../.. \
           $(srcdir)/ppl_interface_generator_ciao_prolog_generated_test_pl.m4 > $@

ppl_ciao.po: libppl_ciao.la ppl_ciao.pl Makefile
	$(AM_V_GEN)rm -f ppl_ciao.po ppl_ciao.itf ppl_ciao_$(CIAO_PLATFORM)$(CIAO_SO_EXT)
	$(AM_V_at)"$(CIAOC)" -c ppl_ciao.pl
	$(AM_V_at)test -f ppl_ciao.po
	$(AM_V_at)test -f ppl_ciao_$(CIAO_PLATFORM)$(CIAO_SO_EXT)

# Build native test executables (-S) so that their startup does not invoke
# /bin/sh, which removes DYLD_LIBRARY_PATH on macOS.
# All the invocations of `ciaoc' to build `ciao_pl_check', `ciao_clpq',
# `ciao_clpq2' and 'ciao_prolog_generated_test' will try to build
# identical platform-specific glue files.
# On parallel builds, this may cause errors.
# This is why we make `ciao_clpq' and `ciao_clpq2' depend on `ciao_pl_check':
# building the latter will build the glue files once and for all;  after
# that, `ciao_clpq' and `ciao_clpq2' can be built in parallel.
LEGACY_TEST_DRIVER_SOURCE = ciao_pl_check.pl
LEGACY_TEST_DRIVER = ciao_pl_check_selected.pl
include $(top_srcdir)/interfaces/Prolog/tests/legacy_test_driver.am
include $(top_srcdir)/interfaces/Prolog/tests/generated_test_driver.am

ciao_pl_check: libppl_ciao.la ppl_ciao.po $(LEGACY_TEST_DRIVER) ../tests/pl_check_selected.pl
	$(AM_V_at)cp -f ../tests/pl_check_selected.pl pl_check.pl
	$(AM_V_at)rm -f $@
	$(AM_V_at)"$(CIAOC)" -S -o $@ $(LEGACY_TEST_DRIVER)
	$(AM_V_at)test -f $@
	$(AM_V_at)rm -f pl_check.pl

ciao_clpq: libppl_ciao.la ppl_ciao.po ciao_clpq.pl ../tests/clpq.pl | ciao_pl_check
	$(AM_V_GEN)if [ $(abs_srcdir) != `pwd` ]; then \
	  cp -f $(srcdir)/ciao_clpq.pl .; \
	fi
	$(AM_V_at)cp -f $(srcdir)/../tests/clpq.pl .
	$(AM_V_at)rm -f $@
	$(AM_V_at)"$(CIAOC)" -S -o $@ ciao_clpq.pl
	$(AM_V_at)test -f $@
	$(AM_V_at)if [ $(abs_srcdir) != `pwd` ]; then \
	  rm -f ciao_clpq.pl; \
	fi
	$(AM_V_at)rm -f clpq.pl

ciao_clpq2: libppl_ciao.la ppl_ciao.po ciao_clpq2.pl ../tests/clpq2.pl | ciao_pl_check
	$(AM_V_GEN)if [ $(abs_srcdir) != `pwd` ]; then \
	  cp -f $(srcdir)/ciao_clpq2.pl .; \
	fi
	$(AM_V_at)cp -f $(srcdir)/../tests/clpq2.pl .
	$(AM_V_at)rm -f $@
	$(AM_V_at)"$(CIAOC)" -S -o $@ ciao_clpq2.pl
	$(AM_V_at)test -f $@
	$(AM_V_at)if [ $(abs_srcdir) != `pwd` ]; then \
	  rm -f ciao_clpq2.pl; \
	fi
	$(AM_V_at)rm -f clpq2.pl


ciao_prolog_generated_test: libppl_ciao.la ppl_ciao.po ciao_prolog_generated_test.pl ../tests/ppl_prolog_generated_test_main.pl | ciao_pl_check
	$(AM_V_GEN)cp -f $(srcdir)/../tests/ppl_prolog_generated_test_common.pl .
	$(AM_V_at)cp -f ../tests/ppl_prolog_generated_test_main.pl .
	$(AM_V_at)rm -f $@
	$(AM_V_at)"$(CIAOC)" -S -o $@ ciao_prolog_generated_test.pl
	$(AM_V_at)test -f $@
	$(AM_V_at)rm -f ppl_prolog_generated_test_common.pl
	$(AM_V_at)rm -f ppl_prolog_generated_test_main.pl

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

check-local: pl_check_test $(LEGACY_POLYHEDRON_TESTS) ppl_prolog_generated_test

pl_check_test: ciao_pl_check$(EXEEXT) libppl_ciao.la $(LEGACY_EXPECTED_PCHK)
	$(AM_V_at)$(LIBTOOL) $(AM_V_lt) --mode=execute \
		-dlopen ../../../src/libppl.la \
		-dlopen libppl_ciao.la \
		./ciao_pl_check \
			 >obtained_pchk
	$(AM_V_at)diff -u --ignore-all-space $(LEGACY_EXPECTED_PCHK) obtained_pchk

$(CLPQ_TESTS):
	$(AM_V_GEN)cp -f $(srcdir)/../tests/$@ .

clpq_test: ciao_clpq$(EXEEXT) libppl_ciao.la ../tests/script_clpq $(EXPECTED_CLPQ) $(CLPQ_TESTS)
	$(AM_V_at)GLOBALSTKSIZE=1000000 \
	$(LIBTOOL) $(AM_V_lt) --mode=execute \
		-dlopen ../../../src/libppl.la \
		-dlopen libppl_ciao.la \
		./ciao_clpq \
			<$(srcdir)/../tests/script_clpq >obtained_clpq
	$(AM_V_at)diff -u --ignore-all-space $(EXPECTED_CLPQ) obtained_clpq

clpq2_test: ciao_clpq2$(EXEEXT) libppl_ciao.la ../tests/script_clpq2 $(EXPECTED_CLPQ2) $(CLPQ_TESTS)
	$(AM_V_at)GLOBALSTKSIZE=100000 \
	$(LIBTOOL) $(AM_V_lt) --mode=execute \
		-dlopen ../../../src/libppl.la \
		-dlopen libppl_ciao.la \
		./ciao_clpq2 \
			<$(srcdir)/../tests/script_clpq2 >obtained_clpq2
	$(AM_V_at)diff -u --ignore-all-space $(EXPECTED_CLPQ2) obtained_clpq2

ppl_prolog_generated_test: ciao_prolog_generated_test$(EXEEXT) libppl_ciao.la ../tests/expected_pgt
	$(AM_V_at)$(LIBTOOL) $(AM_V_lt) --mode=execute \
		-dlopen ../../../src/libppl.la \
		-dlopen libppl_ciao.la \
		./ciao_prolog_generated_test \
			 >obtained_pgt
	$(AM_V_at)diff -u --ignore-all-space $(srcdir)/../tests/expected_pgt obtained_pgt

endif ENABLE_SHARED

CLEANFILES = \
$(LEGACY_TEST_DRIVER_CLEAN) \
ppl_ciao.pl

MOSTLYCLEANFILES = \
@required_instantiations_prolog_cxx_objects@ \
*.itf *.po *.c *.so *.dylib *.a \
ciao_clpq ciao_clpq2 ciao_pl_check ciao_prolog_generated_test \
obtained_clpq obtained_clpq2 obtained_pchk obtained_pgt \
$(CLPQ_TESTS)

$(top_builddir)/interfaces/ppl_interface_instantiations.m4:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces ppl_interface_instantiations.m4

# A selection of these files, which depends on the configure options,
# is built by the `ppl_prolog_domains.cc.stamp' in parent's directory
# makefile.
$(nodist_EXTRA_libppl_ciao_la_SOURCES):

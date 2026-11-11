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

XSB_CFLI_FILES = xsb_cfli.hh

EXTRA_DIST = \
ppl_interface_generator_xsb_cc.m4 \
ppl_interface_generator_xsb_hh.m4 \
ppl_interface_generator_xsb_H.m4 \
$(XSB_CFLI_FILES) \
xsb_integer_bounds.cc \
xsb_cached_atoms_gc.P \
xsb_clpq.P \
xsb_clpq2.P \
xsb_pl_check.P \
ppl_interface_generator_xsb_prolog_generated_test_P.m4 \
README.xsb.md

interface_generator_dependencies = \
$(top_builddir)/interfaces/ppl_interface_instantiations.m4 \
../../ppl_interface_generator_common.m4 \
../../ppl_interface_generator_common_dat.m4 \
../../ppl_interface_generator_copyright \
../../ppl_interface_generator_common_procedure_generators.m4 \
../ppl_interface_generator_prolog_procedure_generators.m4 \
../ppl_interface_generator_prolog_systems.m4 \
ppl_interface_generator_xsb_prolog_generated_test_P.m4

ppl_xsb.H: $(interface_generator_dependencies) ppl_interface_generator_xsb_H.m4
	$(AM_V_GEN)$(M4) --prefix-builtin -I../.. -I$(srcdir)/.. -I$(srcdir)/../.. \
           $(srcdir)/ppl_interface_generator_xsb_H.m4 > $@

ppl_xsb.hh: $(interface_generator_dependencies) ppl_interface_generator_xsb_hh.m4
	$(AM_V_GEN)$(M4) --prefix-builtin -I../.. -I$(srcdir)/.. -I$(srcdir)/../.. \
           $(srcdir)/ppl_interface_generator_xsb_hh.m4 > $@

ppl_xsb.cc: $(interface_generator_dependencies) ppl_interface_generator_xsb_cc.m4
	$(AM_V_GEN)$(M4) --prefix-builtin -I../.. -I$(srcdir)/.. -I$(srcdir)/../.. \
           $(srcdir)/ppl_interface_generator_xsb_cc.m4 > $@

xsb_prolog_generated_test.P: $(interface_generator_dependencies) ppl_interface_generator_xsb_prolog_generated_test_P.m4
	$(AM_V_GEN)$(M4) --prefix-builtin -I../.. -I$(srcdir)/.. -I$(srcdir)/../.. \
           $(srcdir)/ppl_interface_generator_xsb_prolog_generated_test_P.m4 > $@

AM_CPPFLAGS = \
-I$(top_srcdir)/interfaces \
-I$(top_srcdir)/interfaces/Prolog \
-I$(top_builddir)/interfaces/Prolog \
-I$(top_builddir)/src \
$(XSB_PROLOG_INCLUDE_OPTIONS) \
@extra_includes@

noinst_LTLIBRARIES = libppl_xsb.la

libppl_xsb_la_SOURCES = \
ppl_prolog_sysdep.hh \
xsb_efli.hh \
xsb_efli.cc

nodist_libppl_xsb_la_SOURCES = \
ppl_xsb.hh \
../ppl_prolog_common.cc

BUILT_SOURCES = \
ppl_xsb.hh

nodist_EXTRA_libppl_xsb_la_SOURCES = \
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

libppl_xsb_la_LIBADD = \
@required_instantiations_prolog_cxx_objects@ \
$(top_builddir)/src/libppl.la \
@extra_libraries@

libppl_xsb_la_DEPENDENCIES = \
@required_instantiations_prolog_cxx_objects@

libppl_xsb_la_LDFLAGS = \
$(NO_UNDEFINED_FLAG) \
-module \
-avoid-version

pkgdata_DATA = ppl_xsb.xwam

# XSB loads the platform module beside its bytecode, not from a Libtool archive.
install-data-hook:
	$(AM_V_at)ppl_found=no; for ppl_suffix in so dylib dll; do \
	  if test -f "ppl_xsb.$$ppl_suffix"; then \
	    $(INSTALL_PROGRAM) "ppl_xsb.$$ppl_suffix" "$(DESTDIR)$(pkgdatadir)/ppl_xsb.$$ppl_suffix" || exit 1; \
	    ppl_found=yes; \
	  fi; \
	done; test "$$ppl_found" = yes || { \
	  echo "Missing XSB native module" >&2; exit 1; }

uninstall-hook:
	$(AM_V_at)for ppl_suffix in so dylib dll; do \
	  rm -f "$(DESTDIR)$(pkgdatadir)/ppl_xsb.$$ppl_suffix"; \
	done

# Keep long option strings out of XSB's quoted-input reader.
ppl_xsb.xwam: ppl_xsb.H ppl_xsb.cc libppl_xsb.la Makefile
	$(AM_V_GEN)rm -f $@ ppl_xsb.so ppl_xsb.dylib ppl_xsb.dll
	$(AM_V_at)cp -f ppl_xsb.cc ppl_xsb.c
	$(AM_V_at)printf '%s\n' "$(DEFS) $(DEFAULT_INCLUDES) $(INCLUDES) $(AM_CPPFLAGS) $(CPPFLAGS) $(AM_CXXFLAGS) $(CXXFLAGS) -fPIC" >ppl_xsb_cc.rsp
	$(AM_V_at)printf '%s\n' "$(AM_LDFLAGS) $(LDFLAGS) -L.libs -lppl_xsb -L$(top_builddir)/src/.libs -lppl @extra_libraries@ $(LIBS)" >ppl_xsb_ld.rsp
	$(AM_V_at)echo "catch((consult(ppl_xsb," \
	  "[cc('$(CXX)'), cc_opts('@ppl_xsb_cc.rsp'), " \
	    "ld_opts('@ppl_xsb_ld.rsp')]) " \
	    "-> halt(0); halt(1)), Error, (writeln(Error), halt(1)))." \
		| $(LIBTOOL) $(AM_V_lt) --mode=execute \
			-dlopen ../../../src/libppl.la \
			"$(XSB_PROLOG)" || { rm -f $@; exit 1; }
	$(AM_V_at)rm -f ppl_xsb.c
	$(AM_V_at)test -f $@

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

$(CLPQ_TESTS):
	$(AM_V_GEN)cp -f $(srcdir)/../tests/$@ .

LEGACY_TEST_DRIVER_SOURCE = xsb_pl_check.P
LEGACY_TEST_DRIVER = xsb_pl_check_selected.P
include $(top_srcdir)/interfaces/Prolog/tests/legacy_test_driver.am
include $(top_srcdir)/interfaces/Prolog/tests/generated_test_driver.am

check-local: pl_check_test ppl_prolog_generated_test integer_bounds_test cached_atoms_gc_test $(LEGACY_POLYHEDRON_TESTS)

clpq_test: libppl_xsb.la ppl_xsb.xwam xsb_clpq.P ../tests/clpq.pl ../tests/script_clpq $(EXPECTED_CLPQ) $(CLPQ_TESTS)
	$(AM_V_at)if [ $(abs_srcdir) != `pwd` ]; then \
	  cp -f $(srcdir)/xsb_clpq.P . ; \
	fi
	$(AM_V_at)cp -f $(srcdir)/../tests/clpq.pl .
	$(AM_V_at)rm -f xsb_clpq.xwam
	$(AM_V_at)$(LIBTOOL) $(AM_V_lt) --mode=execute \
		-dlopen ../../../src/libppl.la \
		"$(XSB_PROLOG)" xsb_clpq \
			<$(srcdir)/../tests/script_clpq >obtained_clpq
	$(AM_V_at)rm -f clpq.pl
	$(AM_V_at)if [ $(abs_srcdir) != `pwd` ]; then \
	  rm -f xsb_clpq.P; \
	fi
	$(AM_V_at)diff -u --ignore-all-space $(EXPECTED_CLPQ) obtained_clpq

clpq2_test: libppl_xsb.la ppl_xsb.xwam xsb_clpq2.P ../tests/clpq2.pl ../tests/script_clpq2 $(EXPECTED_CLPQ2) $(CLPQ_TESTS)
	$(AM_V_at)if [ $(abs_srcdir) != `pwd` ]; then \
	  cp -f $(srcdir)/xsb_clpq2.P . ; \
	fi
	$(AM_V_at)cp -f $(srcdir)/../tests/clpq2.pl .
	$(AM_V_at)rm -f xsb_clpq2.xwam
	$(AM_V_at)$(LIBTOOL) $(AM_V_lt) --mode=execute \
		-dlopen ../../../src/libppl.la \
		"$(XSB_PROLOG)" xsb_clpq2 \
			<$(srcdir)/../tests/script_clpq2 >obtained_clpq2
	$(AM_V_at)rm -f clpq2.pl
	$(AM_V_at)if [ $(abs_srcdir) != `pwd` ]; then \
	  rm -f xsb_clpq2.P; \
	fi
	$(AM_V_at)diff -u --ignore-all-space $(EXPECTED_CLPQ2) obtained_clpq2

pl_check_test: libppl_xsb.la ppl_xsb.xwam $(LEGACY_TEST_DRIVER) ../tests/pl_check_selected.pl $(LEGACY_EXPECTED_PCHK)
	$(AM_V_at)cp -f ../tests/pl_check_selected.pl pl_check.pl
	$(AM_V_at)rm -f $(basename $(LEGACY_TEST_DRIVER)).xwam
	$(AM_V_at)$(LIBTOOL) $(AM_V_lt) --mode=execute \
		-dlopen ../../../src/libppl.la \
		"$(XSB_PROLOG)" $(basename $(LEGACY_TEST_DRIVER)) \
			</dev/null >obtained_pchk
	$(AM_V_at)rm -f pl_check.pl
	$(AM_V_at)diff -u --ignore-all-space $(LEGACY_EXPECTED_PCHK) obtained_pchk

ppl_prolog_generated_test: libppl_xsb.la ppl_xsb.xwam xsb_prolog_generated_test.P ../tests/ppl_prolog_generated_test_main.pl ../tests/expected_pgt
	$(AM_V_at)cp -f $(srcdir)/../tests/ppl_prolog_generated_test_common.pl .
	$(AM_V_at)cp -f ../tests/ppl_prolog_generated_test_main.pl .
	$(AM_V_at)rm -f xsb_prolog_generated_test.xwam
	$(AM_V_at)$(LIBTOOL) $(AM_V_lt) --mode=execute \
		-dlopen ../../../src/libppl.la \
		"$(XSB_PROLOG)" xsb_prolog_generated_test \
			>obtained_pgt
	$(AM_V_at)rm -f ppl_prolog_generated_test_common.pl
	$(AM_V_at)rm -f ppl_prolog_generated_test_main.pl
	$(AM_V_at)diff -u --ignore-all-space $(srcdir)/../tests/expected_pgt obtained_pgt

# Run in a fresh engine before the ordinary tests intern the cached names.
cached_atoms_gc_test: libppl_xsb.la ppl_xsb.xwam $(srcdir)/xsb_cached_atoms_gc.P
	$(AM_V_GEN)cp -f $(srcdir)/xsb_cached_atoms_gc.P xsb_cached_atoms_gc_test.P
	$(AM_V_at)rm -f xsb_cached_atoms_gc_test.xwam
	$(AM_V_at)$(LIBTOOL) $(AM_V_lt) --mode=execute \
		-dlopen ../../../src/libppl.la \
		"$(XSB_PROLOG)" --nobanner --quietload --noprompt \
		xsb_cached_atoms_gc_test </dev/null

# Exercise the adapter inside XSB, including boxed integers and declared limits.
integer_bounds_test: $(srcdir)/xsb_integer_bounds.cc $(srcdir)/xsb_cfli.hh Makefile
	$(AM_V_at)rm -f xsb_integer_bounds.xwam xsb_integer_bounds.so xsb_integer_bounds.dylib xsb_integer_bounds.dll
	$(AM_V_at)cp -f $(srcdir)/xsb_integer_bounds.cc xsb_integer_bounds.c
	$(AM_V_at)printf '%s\n' ':- export ppl_xsb_integer_bounds_test/0.' >xsb_integer_bounds.H
	$(AM_V_at)printf '%s\n' "$(DEFS) $(DEFAULT_INCLUDES) $(INCLUDES) $(AM_CPPFLAGS) $(CPPFLAGS) $(AM_CXXFLAGS) $(CXXFLAGS) -fPIC" >xsb_integer_bounds_cc.rsp
	$(AM_V_at)printf '%s\n' "$(AM_LDFLAGS) $(LDFLAGS)" >xsb_integer_bounds_ld.rsp
	$(AM_V_at)echo "catch((consult(xsb_integer_bounds," \
	  "[cc('$(CXX)'), cc_opts('@xsb_integer_bounds_cc.rsp'), " \
	    "ld_opts('@xsb_integer_bounds_ld.rsp')]), " \
	  "xsb_integer_bounds:ppl_xsb_integer_bounds_test " \
	    "-> halt(0); halt(1)), Error, (writeln(Error), halt(1)))." \
	  | "$(XSB_PROLOG)" --nobanner --quietload --noprompt
	$(AM_V_at)rm -f xsb_integer_bounds.c


CLEANFILES = \
$(LEGACY_TEST_DRIVER_CLEAN) \
ppl_xsb.H \
ppl_xsb.hh \
ppl_xsb.cc \
ppl_xsb.c \
ppl_xsb_cc.rsp \
ppl_xsb_ld.rsp \
xsb_cached_atoms_gc_test.P \
xsb_integer_bounds.c xsb_integer_bounds.H \
xsb_integer_bounds_cc.rsp xsb_integer_bounds_ld.rsp \
xsb_prolog_generated_test.P

MOSTLYCLEANFILES = \
@required_instantiations_prolog_cxx_objects@ \
ppl_xsb.xwam ppl_xsb.so ppl_xsb.dylib ppl_xsb.dll \
xsb_efli.lo xsb_efli.o \
xsb_clpq.xwam xsb_clpq2.xwam xsb_pl_check.xwam xsb_prolog_generated_test.xwam \
xsb_cached_atoms_gc_test.xwam \
xsb_integer_bounds.xwam xsb_integer_bounds.so xsb_integer_bounds.dylib xsb_integer_bounds.dll \
$(CLPQ_TESTS) obtained_clpq obtained_clpq2 obtained_pchk obtained_pgt

$(top_builddir)/interfaces/ppl_interface_instantiations.m4:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces ppl_interface_instantiations.m4

# A selection of these files, which depends on the configure options,
# is built by the `ppl_prolog_domains.cc.stamp' in parent's directory
# makefile.
$(nodist_EXTRA_libppl_xsb_la_SOURCES):

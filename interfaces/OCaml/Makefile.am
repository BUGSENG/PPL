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

SUBDIRS = . tests

interface_generator_files = \
ppl_interface_generator_ocaml_procedure_generators.m4 \
ppl_interface_generator_ocaml_hh_files.m4 \
ppl_interface_generator_ocaml_cc_files.m4 \
ppl_interface_generator_ocaml_hh_code.m4 \
ppl_interface_generator_ocaml_cc_code.m4 \
ppl_interface_generator_ocaml_ml.m4 \
ppl_interface_generator_ocaml_ml_code.m4 \
ppl_interface_generator_ocaml_mli.m4 \
ppl_interface_generator_ocaml_mli_code.m4

ml_source_files = \
ppl_ocaml_globals.mli \
ppl_ocaml_globals.ml

EXTRA_DIST = \
$(interface_generator_files) \
$(ml_source_files) \
OCaml_interface.dox \
README.ocaml.md META.in check_installed.sh

ocamldir = @ocaml_libdir@/ppl
ocamlstubdir = @ocaml_libdir@/stublibs

if HAVE_OCAMLC

PPL_OCAMLC_LIBRARY = ppl_ocaml.cma

endif HAVE_OCAMLC

if HAVE_OCAMLOPT

PPL_OCAMLOPT_LIBRARY = \
ppl_ocaml.cmxa ppl_ocaml.a ppl_ocaml.cmx ppl_ocaml_globals.cmx

endif HAVE_OCAMLOPT

ocaml_DATA = \
ppl_ocaml.cmi \
ppl_ocaml.mli \
ppl_ocaml_globals.cmi \
ppl_ocaml_globals.mli \
$(PPL_OCAMLC_LIBRARY) \
$(PPL_OCAMLOPT_LIBRARY) \
libppl_ocaml.a \
META

BUILT_SOURCES = \
ppl_ocaml_domains.hh \
ppl_ocaml_domains_cc_files.stamp

noinst_LIBRARIES = libppl_ocaml_stubs.a

libppl_ocaml_stubs_a_SOURCES = \
ppl_ocaml_common_defs.hh \
ppl_ocaml_common_inlines.hh \
ppl_ocaml_common.cc

nodist_EXTRA_libppl_ocaml_stubs_a_SOURCES = \
ppl_ocaml_Int8_Box.cc \
ppl_ocaml_Int16_Box.cc \
ppl_ocaml_Int32_Box.cc \
ppl_ocaml_Int64_Box.cc \
ppl_ocaml_Uint8_Box.cc \
ppl_ocaml_Uint16_Box.cc \
ppl_ocaml_Uint32_Box.cc \
ppl_ocaml_Uint64_Box.cc \
ppl_ocaml_Float_Box.cc \
ppl_ocaml_Double_Box.cc \
ppl_ocaml_Long_Double_Box.cc \
ppl_ocaml_Rational_Box.cc \
ppl_ocaml_Z_Box.cc \
ppl_ocaml_BD_Shape_int8_t.cc \
ppl_ocaml_BD_Shape_int16_t.cc \
ppl_ocaml_BD_Shape_int32_t.cc \
ppl_ocaml_BD_Shape_int64_t.cc \
ppl_ocaml_BD_Shape_float.cc \
ppl_ocaml_BD_Shape_double.cc \
ppl_ocaml_BD_Shape_long_double.cc \
ppl_ocaml_BD_Shape_mpq_class.cc \
ppl_ocaml_BD_Shape_mpz_class.cc \
ppl_ocaml_Octagonal_Shape_int8_t.cc \
ppl_ocaml_Octagonal_Shape_int16_t.cc \
ppl_ocaml_Octagonal_Shape_int32_t.cc \
ppl_ocaml_Octagonal_Shape_int64_t.cc \
ppl_ocaml_Octagonal_Shape_float.cc \
ppl_ocaml_Octagonal_Shape_double.cc \
ppl_ocaml_Octagonal_Shape_long_double.cc \
ppl_ocaml_Octagonal_Shape_mpq_class.cc \
ppl_ocaml_Octagonal_Shape_mpz_class.cc \
ppl_ocaml_Polyhedron.cc \
ppl_ocaml_Grid.cc \
ppl_ocaml_Pointset_Powerset_Int8_Box.cc \
ppl_ocaml_Pointset_Powerset_Int16_Box.cc \
ppl_ocaml_Pointset_Powerset_Int32_Box.cc \
ppl_ocaml_Pointset_Powerset_Int64_Box.cc \
ppl_ocaml_Pointset_Powerset_Uint8_Box.cc \
ppl_ocaml_Pointset_Powerset_Uint16_Box.cc \
ppl_ocaml_Pointset_Powerset_Uint32_Box.cc \
ppl_ocaml_Pointset_Powerset_Uint64_Box.cc \
ppl_ocaml_Pointset_Powerset_Float_Box.cc \
ppl_ocaml_Pointset_Powerset_Double_Box.cc \
ppl_ocaml_Pointset_Powerset_Long_Double_Box.cc \
ppl_ocaml_Pointset_Powerset_Rational_Box.cc \
ppl_ocaml_Pointset_Powerset_Z_Box.cc \
ppl_ocaml_Pointset_Powerset_BD_Shape_int8_t.cc \
ppl_ocaml_Pointset_Powerset_BD_Shape_int16_t.cc \
ppl_ocaml_Pointset_Powerset_BD_Shape_int32_t.cc \
ppl_ocaml_Pointset_Powerset_BD_Shape_int64_t.cc \
ppl_ocaml_Pointset_Powerset_BD_Shape_float.cc \
ppl_ocaml_Pointset_Powerset_BD_Shape_double.cc \
ppl_ocaml_Pointset_Powerset_BD_Shape_long_double.cc \
ppl_ocaml_Pointset_Powerset_BD_Shape_mpq_class.cc \
ppl_ocaml_Pointset_Powerset_BD_Shape_mpz_class.cc \
ppl_ocaml_Pointset_Powerset_Octagonal_Shape_int8_t.cc \
ppl_ocaml_Pointset_Powerset_Octagonal_Shape_int16_t.cc \
ppl_ocaml_Pointset_Powerset_Octagonal_Shape_int32_t.cc \
ppl_ocaml_Pointset_Powerset_Octagonal_Shape_int64_t.cc \
ppl_ocaml_Pointset_Powerset_Octagonal_Shape_float.cc \
ppl_ocaml_Pointset_Powerset_Octagonal_Shape_double.cc \
ppl_ocaml_Pointset_Powerset_Octagonal_Shape_long_double.cc \
ppl_ocaml_Pointset_Powerset_Octagonal_Shape_mpq_class.cc \
ppl_ocaml_Pointset_Powerset_Octagonal_Shape_mpz_class.cc \
ppl_ocaml_Pointset_Powerset_C_Polyhedron.cc \
ppl_ocaml_Pointset_Powerset_NNC_Polyhedron.cc \
ppl_ocaml_Pointset_Powerset_Grid.cc \
ppl_ocaml_Constraints_Product_C_Polyhedron_Grid.cc \
ppl_ocaml_Constraints_Product_NNC_Polyhedron_Grid.cc \
ppl_ocaml_Constraints_Product_Grid_C_Polyhedron.cc \
ppl_ocaml_Constraints_Product_Grid_NNC_Polyhedron.cc

libppl_ocaml_stubs_a_LIBADD = \
@required_instantiations_ocaml_cxx_objects@

libppl_ocaml_stubs_a_DEPENDENCIES = \
@required_instantiations_ocaml_cxx_objects@


OCAMLC_ENV = OCAMLRUNPARAM='l=1M'

OCAMLC_COMPILE_FLAGS = \
-I "@zarith_dir@" -I .. -ccopt -g -ccopt -Wno-write-strings

OCAMLC_LINK_FLAGS = -cclib -lppl \
$(foreach library,@OCAML_STUB_LIBS@,-cclib $(library))

OCAMLOPT_ENV = $(OCAMLC_ENV)
OCAMLOPT_COMPILE_FLAGS = $(OCAMLC_COMPILE_FLAGS)
OCAMLOPT_LINK_FLAGS = $(OCAMLC_LINK_FLAGS)

# ocamlmklib accepts library flags directly; compiler-driver options need
# its linker-option wrapper. Archive metadata keeps the original C flags.
OCAMLMKLIB_LINK_FLAGS = $(foreach flag,@OCAML_STUB_LIBS@,\
$(if $(filter -pthread,$(flag)),-ldopt $(flag),$(flag)))

# Use the C++ compiler's Libtool-discovered PIC policy for shared OCaml stubs.
AM_CXXFLAGS = @OCAML_PIC_FLAGS@

if OCAML_SHARED
ocamlstub_DATA = dllppl_ocaml@OCAML_EXT_DLL@
OCAML_STUB_MODE =
OCAML_BYTECODE_MODE = -dllib -lppl_ocaml
else !OCAML_SHARED
OCAML_STUB_MODE = -custom
OCAML_BYTECODE_MODE = -custom
endif !OCAML_SHARED

if OCAML_DARWIN
# Some OCaml toolchains disable compact unwind in ocamlmklib. With current
# C++ compilers that makes caught C++ exceptions terminate the bytecode VM.
# Let Libtool and the configured C++ driver supply the C++ unwind policy.
OCAML_STUB_MODE += -custom
OCAML_NATIVE_PLUGIN_CC = -cc "$(CXX)" -ccopt -bundle \
-ccopt "-Wl,-undefined,dynamic_lookup"
endif OCAML_DARWIN

if OCAML_NATIVE_PLUGIN
ocaml_DATA += ppl_ocaml.cmxs
endif OCAML_NATIVE_PLUGIN

OCAML_STUB_OUTPUTS = libppl_ocaml.a $(ocamlstub_DATA)
.PHONY: ensure-ocaml-stubs
# Finish the stamp and its prerequisites in this make before a recursive
# recovery can rebuild them, so the two makes cannot compile the same objects.
ensure-ocaml-stubs: ppl_ocaml_stubs.stamp
	$(AM_V_at)for output in $(OCAML_STUB_OUTPUTS); do \
	  if test ! -f "$$output"; then rm -f ppl_ocaml_stubs.stamp; break; fi; \
	done
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) ppl_ocaml_stubs.stamp

$(OCAML_STUB_OUTPUTS): ensure-ocaml-stubs
	$(AM_V_at)test -f $@

ppl_ocaml_stubs.stamp: libppl_ocaml_stubs.a $(top_builddir)/src/libppl.la Makefile
	$(AM_V_GEN)"$(OCAMLMKLIB)" -oc ppl_ocaml $(OCAML_STUB_MODE) \
	  ppl_ocaml_common.$(OBJEXT) @required_instantiations_ocaml_cxx_objects@ \
	  -L$(top_builddir)/src/.libs -lppl $(OCAMLMKLIB_LINK_FLAGS) -ldopt "$(LDFLAGS)"
if OCAML_SHARED
if OCAML_DARWIN
	$(AM_V_at)$(LIBTOOL) $(AM_V_lt) --tag=CXX --mode=link $(CXX) $(AM_CXXFLAGS) $(CXXFLAGS) \
	  $(LDFLAGS) -module -avoid-version -shared -shrext @OCAML_EXT_DLL@ \
	  -rpath "$(ocamlstubdir)" -o dllppl_ocaml.la \
	  ppl_ocaml_common.$(OBJEXT) @required_instantiations_ocaml_cxx_objects@ \
	  $(top_builddir)/src/libppl.la @extra_libraries@
	$(AM_V_at)cp -f .libs/dllppl_ocaml@OCAML_EXT_DLL@ .
endif OCAML_DARWIN
endif OCAML_SHARED
	$(AM_V_at)test -f libppl_ocaml.a
	$(AM_V_at)echo timestamp >$@

ppl_ocaml.cmxs: ppl_ocaml.cmxa libppl_ocaml.a Makefile
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -shared -linkall $(OCAML_NATIVE_PLUGIN_CC) \
	  $(OCAMLOPT_COMPILE_FLAGS) -ccopt "-L$(top_builddir)/src/.libs" \
	  -ccopt "-L." -ccopt "$(LDFLAGS)" -o $@ ppl_ocaml.cmxa

AM_CPPFLAGS = \
-I$(OCAMLLIB) \
-I"@zarith_dir@" \
-I$(top_srcdir)/interfaces \
-I$(top_srcdir)/src \
-I$(top_builddir)/src \
@extra_includes@

interface_generator_dependencies = \
$(interface_generator_files) \
$(top_builddir)/interfaces/ppl_interface_instantiations.m4 \
../ppl_interface_generator_common.m4 \
../ppl_interface_generator_common_dat.m4 \
../ppl_interface_generator_copyright

ppl_ocaml.cma: ppl_ocaml_globals.cmo ppl_ocaml.cmo libppl_ocaml.a Makefile
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ -a $(OCAML_BYTECODE_MODE) \
		ppl_ocaml_globals.cmo ppl_ocaml.cmo \
		$(OCAMLC_COMPILE_FLAGS) -cclib -lppl_ocaml \
		$(OCAMLC_LINK_FLAGS)

ppl_ocaml.cmxa: \
	ppl_ocaml_globals.cmx ppl_ocaml_globals.o \
ppl_ocaml.cmx ppl_ocaml.o libppl_ocaml.a Makefile
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -o $@ -a \
		ppl_ocaml_globals.cmx ppl_ocaml.cmx \
		$(OCAMLOPT_COMPILE_FLAGS) -cclib -lppl_ocaml \
		$(OCAMLOPT_LINK_FLAGS)

ppl_ocaml.a: ppl_ocaml.cmxa
	$(AM_V_GEN)if test -f $@; then :; else \
	    rm -f ppl_ocaml.cmxa; \
	    $(MAKE) $(AM_MAKEFLAGS) ppl_ocaml.cmxa; \
	fi

ppl_ocaml.cmo: ppl_ocaml.ml ppl_ocaml.cmi ppl_ocaml_globals.cmi
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ -c $(OCAMLC_COMPILE_FLAGS) ppl_ocaml.ml

ppl_ocaml.cmx: ppl_ocaml.ml ppl_ocaml.cmi ppl_ocaml_globals.cmi
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -o $@ -c $(OCAMLOPT_COMPILE_FLAGS) \
		ppl_ocaml.ml

ppl_ocaml.o: ppl_ocaml.cmx
	$(AM_V_GEN)if test -f $@; then :; else \
	    rm -f ppl_ocaml.cmx; \
	    $(MAKE) $(AM_MAKEFLAGS) ppl_ocaml.cmx; \
	fi

ppl_ocaml.cmi: ppl_ocaml.mli
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ -c $(OCAMLC_COMPILE_FLAGS) ppl_ocaml.mli

ppl_ocaml_globals.cmo: ppl_ocaml_globals.ml ppl_ocaml_globals.cmi
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ -c $(OCAMLC_COMPILE_FLAGS) \
	    $(srcdir)/ppl_ocaml_globals.ml

ppl_ocaml_globals.cmx: \
	ppl_ocaml_globals.ml ppl_ocaml_globals.cmi
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -o $@ -c $(OCAMLOPT_COMPILE_FLAGS) \
	    $(srcdir)/ppl_ocaml_globals.ml

ppl_ocaml_globals.o: ppl_ocaml_globals.cmx
	$(AM_V_GEN)if test -f $@; then :; else \
	    rm -f ppl_ocaml_globals.cmx; \
	    $(MAKE) $(AM_MAKEFLAGS) ppl_ocaml_globals.cmx; \
	fi

ppl_ocaml_globals.cmi: ppl_ocaml_globals.mli
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ -c $(OCAMLC_COMPILE_FLAGS) \
	    $(srcdir)/ppl_ocaml_globals.mli

ppl_ocaml.ml: $(interface_generator_dependencies)
	$(AM_V_GEN)$(M4) --prefix-builtin -I.. -I$(srcdir) -I$(srcdir)/.. \
	    $(srcdir)/ppl_interface_generator_ocaml_ml.m4 > $@

ppl_ocaml.mli: $(interface_generator_dependencies) ppl_ocaml_globals.mli
	$(AM_V_GEN)$(M4) --prefix-builtin -I.. -I$(srcdir) -I$(srcdir)/.. \
	    $(srcdir)/ppl_interface_generator_ocaml_mli.m4 > $@

ppl_ocaml_domains_cc_files.stamp: $(interface_generator_dependencies)
	$(AM_V_GEN)$(M4) --prefix-builtin -I.. -I$(srcdir) -I$(srcdir)/.. \
	    $(srcdir)/ppl_interface_generator_ocaml_cc_files.m4 \
		> ppl_ocaml_cc_blob
	$(AM_V_at)$(top_srcdir)/utils/cm_cleaner.sh ./ppl_ocaml_cc_blob
	$(AM_V_at)$(top_srcdir)/utils/cm_splitter.sh ./ppl_ocaml_cc_blob
	$(AM_V_at)rm -f ppl_ocaml_cc_blob
	$(AM_V_at)echo timestamp >$@

ppl_ocaml_domains.hh: $(interface_generator_dependencies)
	$(AM_V_GEN)$(M4) --prefix-builtin -I.. -I$(srcdir) -I$(srcdir)/.. \
	    $(srcdir)/ppl_interface_generator_ocaml_hh_files.m4 \
		> ppl_ocaml_hh_blob
	$(AM_V_at)$(top_srcdir)/utils/cm_cleaner.sh ./ppl_ocaml_hh_blob
	$(AM_V_at)$(top_srcdir)/utils/cm_splitter.sh ./ppl_ocaml_hh_blob
	$(AM_V_at)rm -f ppl_ocaml_hh_blob

MOSTLYCLEANFILES = \
libppl_ocaml.a dllppl_ocaml@OCAML_EXT_DLL@ dllppl_ocaml.la ppl_ocaml_stubs.stamp \
ppl_ocaml.cmxs \
@required_instantiations_ocaml_cxx_objects@ \
ppl_ocaml.cma \
ppl_ocaml.cmxa \
ppl_ocaml.a \
ppl_ocaml.cmi \
ppl_ocaml.cmo \
ppl_ocaml.cmx \
ppl_ocaml.o \
ppl_ocaml_globals.cmi \
ppl_ocaml_globals.cmo \
ppl_ocaml_globals.cmx \
ppl_ocaml_globals.o

CLEANFILES = \
@required_instantiations_ocaml_cxx_sources@ \
@required_instantiations_ocaml_cxx_headers@ \
ppl_ocaml_domains.hh \
ppl_ocaml.ml \
ppl_ocaml.mli \
ppl_ocaml_domains_cc_files.stamp

$(top_builddir)/interfaces/ppl_interface_instantiations.m4:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces ppl_interface_instantiations.m4

# A selection of these files, which depends on the configure options,
# is built by the `ppl_ocaml_domains_cc_files.stamp' target.
$(nodist_EXTRA_libppl_ocaml_stubs_a_SOURCES):

ppl_ocaml_common.$(OBJEXT) @required_instantiations_ocaml_cxx_objects@: Makefile

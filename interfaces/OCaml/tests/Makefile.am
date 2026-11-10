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
$(VALGRIND) --tool=memcheck -q --trace-children=yes --leak-check=yes \
--num-callers=40 --leak-resolution=high \
--suppressions=$(srcdir)/valgrind_suppressions

else !VALGRIND_TESTS_ENABLED

CHECKER =

endif !VALGRIND_TESTS_ENABLED

test_coefficient_environment = \
PPL_TEST_CHECKED_COEFFICIENTS=$(test_checked_coefficients)

TESTS_ENVIRONMENT = $(test_coefficient_environment) $(CHECKER)

include $(top_srcdir)/tests/test_driver.am

LOG_COMPILER = $(LIBTOOL) $(AM_V_lt) --mode=execute $(PPL_DLOPEN)

interface_generator_files = \
ppl_interface_generator_ocaml_test_ml.m4 \
ppl_interface_generator_ocaml_test_ml_code.m4

interface_generator_dependencies = \
$(top_builddir)/interfaces/ppl_interface_instantiations.m4 \
../../ppl_interface_generator_common.m4 \
../../ppl_interface_generator_common_dat.m4 \
../../ppl_interface_generator_copyright \
../../ppl_interface_generator_common_procedure_generators.m4 \
../ppl_interface_generator_ocaml_procedure_generators.m4 \
$(interface_generator_files) \
ppl_ocaml_tests_common

# Even if the OCaml sources are not really needed, they are built by m4,
# we need to include them to invoke the Automake OCaml build system.
EXTRA_DIST = \
$(interface_generator_files) \
ppl_ocaml_tests_common \
ppl_ocaml_test_common.ml loading_native.ml

OCAMLC_ENV = OCAMLRUNPARAM='l=1M'

OCAMLC_COMPILE_FLAGS = \
-I "@zarith_dir@" -I .. -ccopt -g -ccopt -Wno-write-strings

OCAMLC_LINK_FLAGS = \
-ccopt "$(AM_CXXFLAGS) $(CXXFLAGS) $(LDFLAGS)" \
`echo " $(extra_libraries) " | $(SED) -e "s/ -R[^ ]*//g" -e "s/ -/ -cclib -/g"`

OCAMLOPT_ENV = $(OCAMLC_ENV)
OCAMLOPT_COMPILE_FLAGS = $(OCAMLC_COMPILE_FLAGS)
OCAMLOPT_LINK_FLAGS = $(OCAMLC_LINK_FLAGS)

BUILT_PPL_FLAGS = -ccopt "-L$(top_builddir)/src/.libs"

PPL_DLOPEN = -dlopen ../../../src/libppl.la

.ml.cmo:
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ -c $(OCAMLC_COMPILE_FLAGS) $<

.ml.cmx:
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -o $@ -c $(OCAMLOPT_COMPILE_FLAGS) $<

if HAVE_OCAMLC

OCAMLC_TESTS = \
test1 optimization1 zarith1 pip_lifetime1 pip_values1 \
ppl_ocaml_generated_test

endif HAVE_OCAMLC

if HAVE_OCAMLOPT

OCAMLOPT_TESTS = \
test1_opt optimization1_opt zarith1_opt pip_lifetime1_opt pip_values1_opt \
ppl_ocaml_generated_test_opt

endif HAVE_OCAMLOPT

if HAS_POLYHEDRON_INTERFACE
if HAVE_OCAMLC
OCAMLC_TESTS += polyhedron1 boundary_contracts1
endif HAVE_OCAMLC
if HAVE_OCAMLOPT
OCAMLOPT_TESTS += polyhedron1_opt boundary_contracts1_opt
endif HAVE_OCAMLOPT
endif HAS_POLYHEDRON_INTERFACE

TESTS = $(OCAMLC_TESTS) $(OCAMLOPT_TESTS)

check_PROGRAMS = $(TESTS)

# The selected interface changes the OCaml module signature.  Recompile the
# legacy objects as well as the generated tests when that signature changes.
test1.cmo test1.cmx optimization1.cmo optimization1.cmx zarith1.cmo zarith1.cmx \
polyhedron1.cmo polyhedron1.cmx boundary_contracts1.cmo boundary_contracts1.cmx \
pip_lifetime1.cmo pip_lifetime1.cmx \
pip_values1.cmo pip_values1.cmx \
ppl_ocaml_generated_test.cmo ppl_ocaml_generated_test.cmx \
ppl_ocaml_test_common.cmo ppl_ocaml_test_common.cmx: ../ppl_ocaml.cmi

test1_SOURCES = test1.ml

test1.cmo: ppl_ocaml_test_common.cmo
test1.cmx: ppl_ocaml_test_common.cmx
if HAVE_OCAMLC
ppl_ocaml_test_common.cmx: ppl_ocaml_test_common.cmo
endif HAVE_OCAMLC

test1$(EXEEXT): ppl_ocaml_test_common.cmo test1.cmo ../ppl_ocaml.cma
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ \
		-cc "$(CXX)" $(OCAMLC_COMPILE_FLAGS) \
		$(BUILT_PPL_FLAGS) $(OCAMLC_LINK_FLAGS) $(OCAML_TEST_DLLPATH) \
		zarith.cma ppl_ocaml.cma ppl_ocaml_test_common.cmo test1.cmo

test1_opt_SOURCES = test1.ml

test1_opt$(EXEEXT): ppl_ocaml_test_common.cmx test1.cmx ../ppl_ocaml.cmxa
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -o $@ \
		-cc "$(CXX)" $(OCAMLOPT_COMPILE_FLAGS) \
		$(BUILT_PPL_FLAGS) $(OCAMLOPT_LINK_FLAGS) \
		zarith.cmxa ppl_ocaml.cmxa ppl_ocaml_test_common.cmx test1.cmx


zarith1_SOURCES = zarith1.ml
zarith1_opt_SOURCES = zarith1.ml
zarith1$(EXEEXT): zarith1.cmo ../ppl_ocaml.cma
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ -cc "$(CXX)" \
	  $(OCAMLC_COMPILE_FLAGS) $(BUILT_PPL_FLAGS) $(OCAMLC_LINK_FLAGS) \
	  $(OCAML_TEST_DLLPATH) zarith.cma ppl_ocaml.cma zarith1.cmo
zarith1_opt$(EXEEXT): zarith1.cmx ../ppl_ocaml.cmxa
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -o $@ -cc "$(CXX)" \
	  $(OCAMLOPT_COMPILE_FLAGS) $(BUILT_PPL_FLAGS) $(OCAMLOPT_LINK_FLAGS) \
	  zarith.cmxa ppl_ocaml.cmxa zarith1.cmx

pip_lifetime1_SOURCES = pip_lifetime1.ml
pip_lifetime1_opt_SOURCES = pip_lifetime1.ml
pip_lifetime1$(EXEEXT): pip_lifetime1.cmo ../ppl_ocaml.cma
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ -cc "$(CXX)" \
	  $(OCAMLC_COMPILE_FLAGS) $(BUILT_PPL_FLAGS) $(OCAMLC_LINK_FLAGS) \
	  $(OCAML_TEST_DLLPATH) zarith.cma ppl_ocaml.cma pip_lifetime1.cmo
pip_lifetime1_opt$(EXEEXT): pip_lifetime1.cmx ../ppl_ocaml.cmxa
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -o $@ -cc "$(CXX)" \
	  $(OCAMLOPT_COMPILE_FLAGS) $(BUILT_PPL_FLAGS) $(OCAMLOPT_LINK_FLAGS) \
	  zarith.cmxa ppl_ocaml.cmxa pip_lifetime1.cmx

pip_values1_SOURCES = pip_values1.ml
pip_values1_opt_SOURCES = pip_values1.ml
pip_values1$(EXEEXT): pip_values1.cmo ../ppl_ocaml.cma
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ -cc "$(CXX)" \
	  $(OCAMLC_COMPILE_FLAGS) $(BUILT_PPL_FLAGS) $(OCAMLC_LINK_FLAGS) \
	  $(OCAML_TEST_DLLPATH) zarith.cma ppl_ocaml.cma pip_values1.cmo
pip_values1_opt$(EXEEXT): pip_values1.cmx ../ppl_ocaml.cmxa
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -o $@ -cc "$(CXX)" \
	  $(OCAMLOPT_COMPILE_FLAGS) $(BUILT_PPL_FLAGS) $(OCAMLOPT_LINK_FLAGS) \
	  zarith.cmxa ppl_ocaml.cmxa pip_values1.cmx

# Test paths belong only to these executables, never to installed archives.
OCAML_TEST_DLLPATH = -dllpath "$(abs_builddir)/.." \
-dllpath "@zarith_dir@/../stublibs" -dllpath "@zarith_dir@"

if OCAML_SHARED
if HAVE_OCAML_TOPLEVEL
check-local: check-toplevel
.PHONY: check-toplevel
check-toplevel: ../ppl_ocaml.cma
	$(AM_V_at)$(test_coefficient_environment) \
	  CAML_LD_LIBRARY_PATH="$(abs_builddir)/..:@zarith_dir@/../stublibs:@zarith_dir@$${CAML_LD_LIBRARY_PATH:+:$$CAML_LD_LIBRARY_PATH}" \
	$(LIBTOOL) $(AM_V_lt) --mode=execute $(PPL_DLOPEN) \
	  "$(OCAML)" -noinit -I "@zarith_dir@" -I .. \
	  zarith.cma ppl_ocaml.cma "$(srcdir)/zarith1.ml"
endif HAVE_OCAML_TOPLEVEL
endif OCAML_SHARED

if OCAML_NATIVE_PLUGIN
check-local: check-native-plugins
.PHONY: check-native-plugins
check-native-plugins: loading_native ppl_ocaml_generated_test.cmxs zarith1.cmxs ../ppl_ocaml.cmxs
	$(AM_V_at)$(test_coefficient_environment) \
	$(LIBTOOL) $(AM_V_lt) --mode=execute $(PPL_DLOPEN) \
	  ./loading_native "@zarith_dir@/zarith.cmxs" ../ppl_ocaml.cmxs \
	  ./ppl_ocaml_generated_test.cmxs ./zarith1.cmxs
loading_native: loading_native.cmx Makefile
	$(AM_V_GEN)$(OCAMLOPT) -linkall -I +dynlink -o $@ dynlink.cmxa loading_native.cmx
loading_native.cmx: $(srcdir)/loading_native.ml
	$(AM_V_GEN)$(OCAMLOPT) -o $@ -c $(srcdir)/loading_native.ml
ppl_ocaml_generated_test.cmxs: ppl_ocaml_generated_test.cmx
	$(AM_V_GEN)$(OCAMLOPT) -shared $(OCAMLOPT_COMPILE_FLAGS) -o $@ $<
zarith1.cmxs: zarith1.cmx
	$(AM_V_GEN)$(OCAMLOPT) -shared $(OCAMLOPT_COMPILE_FLAGS) -o $@ $<
../ppl_ocaml.cmxs:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C .. ppl_ocaml.cmxs
endif OCAML_NATIVE_PLUGIN

optimization1_SOURCES = optimization1.ml
optimization1_opt_SOURCES = optimization1.ml

optimization1$(EXEEXT): optimization1.cmo ../ppl_ocaml.cma
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ \
		-cc "$(CXX)" $(OCAMLC_COMPILE_FLAGS) \
		$(BUILT_PPL_FLAGS) $(OCAMLC_LINK_FLAGS) $(OCAML_TEST_DLLPATH) \
		zarith.cma ppl_ocaml.cma optimization1.cmo

optimization1_opt$(EXEEXT): optimization1.cmx ../ppl_ocaml.cmxa
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -o $@ \
		-cc "$(CXX)" $(OCAMLOPT_COMPILE_FLAGS) \
		$(BUILT_PPL_FLAGS) $(OCAMLOPT_LINK_FLAGS) \
		zarith.cmxa ppl_ocaml.cmxa optimization1.cmx

if HAS_POLYHEDRON_INTERFACE
boundary_contracts1_SOURCES = boundary_contracts1.ml
boundary_contracts1_opt_SOURCES = boundary_contracts1.ml
boundary_contracts1$(EXEEXT): boundary_contracts1.cmo ../ppl_ocaml.cma
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ -cc "$(CXX)" \
	  $(OCAMLC_COMPILE_FLAGS) $(BUILT_PPL_FLAGS) $(OCAMLC_LINK_FLAGS) \
	  $(OCAML_TEST_DLLPATH) zarith.cma ppl_ocaml.cma boundary_contracts1.cmo
boundary_contracts1_opt$(EXEEXT): boundary_contracts1.cmx ../ppl_ocaml.cmxa
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -o $@ -cc "$(CXX)" \
	  $(OCAMLOPT_COMPILE_FLAGS) $(BUILT_PPL_FLAGS) $(OCAMLOPT_LINK_FLAGS) \
	  zarith.cmxa ppl_ocaml.cmxa boundary_contracts1.cmx

polyhedron1_SOURCES = polyhedron1.ml
polyhedron1_opt_SOURCES = polyhedron1.ml

polyhedron1.cmo: ppl_ocaml_test_common.cmo
polyhedron1.cmx: ppl_ocaml_test_common.cmx

polyhedron1$(EXEEXT): ppl_ocaml_test_common.cmo polyhedron1.cmo ../ppl_ocaml.cma
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ \
		-cc "$(CXX)" $(OCAMLC_COMPILE_FLAGS) \
		$(BUILT_PPL_FLAGS) $(OCAMLC_LINK_FLAGS) $(OCAML_TEST_DLLPATH) \
		zarith.cma ppl_ocaml.cma ppl_ocaml_test_common.cmo polyhedron1.cmo

polyhedron1_opt$(EXEEXT): ppl_ocaml_test_common.cmx polyhedron1.cmx ../ppl_ocaml.cmxa
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -o $@ \
		-cc "$(CXX)" $(OCAMLOPT_COMPILE_FLAGS) \
		$(BUILT_PPL_FLAGS) $(OCAMLOPT_LINK_FLAGS) \
		zarith.cmxa ppl_ocaml.cmxa ppl_ocaml_test_common.cmx polyhedron1.cmx
endif HAS_POLYHEDRON_INTERFACE

nodist_ppl_ocaml_generated_test_SOURCES = ppl_ocaml_generated_test.ml

nodist_ppl_ocaml_generated_test_opt_SOURCES = ppl_ocaml_generated_test.ml

# Keep overflow expectations tied to the configured policy. Native profiles
# must not execute wrapping fixtures whose intermediates exceed their range.
if USE_CHECKED_INTEGERS
test_checked_coefficients = true
else
test_checked_coefficients = false
endif

ppl_ocaml_generated_test.ml: $(interface_generator_dependencies) Makefile
	$(AM_V_GEN)$(M4) --prefix-builtin \
		-Dm4_test_checked_coefficients=$(test_checked_coefficients) -I../.. \
		-I$(srcdir) -I$(srcdir)/.. -I$(srcdir)/../.. \
		$(srcdir)/ppl_interface_generator_ocaml_test_ml.m4 \
			> $@

ppl_ocaml_generated_test$(EXEEXT): \
ppl_ocaml_generated_test.cmo ../ppl_ocaml.cma
	$(AM_V_GEN)$(OCAMLC_ENV) $(OCAMLC) -o $@ \
		-cc "$(CXX)" $(OCAMLC_COMPILE_FLAGS) \
		$(BUILT_PPL_FLAGS) $(OCAMLC_LINK_FLAGS) $(OCAML_TEST_DLLPATH) \
		zarith.cma ppl_ocaml.cma ppl_ocaml_generated_test.cmo

ppl_ocaml_generated_test_opt$(EXEEXT): \
ppl_ocaml_generated_test.cmx ../ppl_ocaml.cmxa
	$(AM_V_GEN)$(OCAMLOPT_ENV) $(OCAMLOPT) -o $@ \
		-cc "$(CXX)" $(OCAMLOPT_COMPILE_FLAGS) \
		$(BUILT_PPL_FLAGS) $(OCAMLOPT_LINK_FLAGS) \
		zarith.cmxa ppl_ocaml.cmxa ppl_ocaml_generated_test.cmx

MOSTLYCLEANFILES = \
boundary_contracts1 boundary_contracts1_opt boundary_contracts1.cmo \
boundary_contracts1.cmx boundary_contracts1.cmi boundary_contracts1.o \
zarith1 zarith1_opt zarith1.cmo zarith1.cmx zarith1.cmi zarith1.o zarith1.cmxs \
loading_native loading_native.cmi loading_native.cmx loading_native.o \
ppl_ocaml_generated_test.cmxs \
ppl_ocaml_test_common.cmi ppl_ocaml_test_common.cmo \
ppl_ocaml_test_common.cmx ppl_ocaml_test_common.o \
optimization1.cmi optimization1.cmo optimization1.cmx optimization1.o \
optimization1 optimization1_opt \
polyhedron1.cmi polyhedron1.cmo polyhedron1.cmx polyhedron1.o \
polyhedron1 polyhedron1_opt \
pip_lifetime1.cmi pip_lifetime1.cmo pip_lifetime1.cmx pip_lifetime1.o \
pip_lifetime1 pip_lifetime1_opt \
pip_values1.cmi pip_values1.cmo pip_values1.cmx pip_values1.o \
pip_values1 pip_values1_opt \
test1.cmi \
test1.cmo \
test1.cmx \
test1.o \
test1 \
test1_opt \
ppl_ocaml_generated_test.cmi \
ppl_ocaml_generated_test.cmo \
ppl_ocaml_generated_test.cmx \
ppl_ocaml_generated_test.o \
ppl_ocaml_generated_test \
ppl_ocaml_generated_test_opt

CLEANFILES = ppl_ocaml_generated_test.ml

../ppl_ocaml.cmi:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C .. ppl_ocaml.cmi

../ppl_ocaml.cma:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C .. ppl_ocaml.cma

../ppl_ocaml.cmxa:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C .. ppl_ocaml.cmxa

$(top_builddir)/interfaces/ppl_interface_instantiations.m4:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces ppl_interface_instantiations.m4


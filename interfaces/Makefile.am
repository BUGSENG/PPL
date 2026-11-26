#/** @file
# @satisfies PPL-SPEC-001703 Installs configured public artifacts and client metadata.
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

include $(top_srcdir)/tests/configured_tools.am

if BUILD_C_INTERFACE
C_SUBDIR = C
endif BUILD_C_INTERFACE

if BUILD_JAVA_INTERFACE
JAVA_SUBDIR = Java
endif BUILD_JAVA_INTERFACE

if BUILD_OCAML_INTERFACE
OCAML_SUBDIR = OCaml
endif BUILD_OCAML_INTERFACE

if BUILD_SOME_PROLOG_INTERFACES
PROLOG_SUBDIR = Prolog
endif BUILD_SOME_PROLOG_INTERFACES

SUBDIRS = . $(C_SUBDIR) $(JAVA_SUBDIR) $(OCAML_SUBDIR) $(PROLOG_SUBDIR)

REQUIRED_INSTANTIATIONS = \
@required_instantiations@

REQUIRED_INSTANTIATIONS_CANONICAL_NAMES = \
@required_instantiations_canonical_names@

BUILT_SOURCES = ppl_interface_instantiations.m4

ppl_interface_instantiations.m4: Makefile
	$(AM_V_GEN)echo "m4_define(\`m4_interface_classes_names', \`$(REQUIRED_INSTANTIATIONS_CANONICAL_NAMES)')" > $@
	$(AM_V_at)echo "m4_define(\`m4_cplusplus_classes_names', \`$(REQUIRED_INSTANTIATIONS)')" >> $@

noinst_HEADERS = \
interfaced_boxes.hh \
interfaced_polyhedra.hh \
marked_pointers.hh

EXTRA_DIST = \
check_instantiations.sh \
check_generator_capabilities.sh \
check_composite_constructors.sh \
check_new_operations.sh \
ppl_interface_generator_common.m4 \
ppl_interface_generator_common_dat.m4 \
ppl_interface_generator_common_procedure_generators.m4 \
ppl_interface_generator_copyright

check-local:
	$(AM_V_at)if test -n "$(C_SUBDIR)$(JAVA_SUBDIR)$(OCAML_SUBDIR)$(PROLOG_SUBDIR)"; then \
	  $(ppl_shell) "$(srcdir)/check_instantiations.sh" \
	    "$(top_srcdir)" "$(top_builddir)" "$(M4)" && \
	  $(ppl_configured_grep_environment) \
	  $(ppl_shell) "$(srcdir)/check_generator_capabilities.sh" \
	    "$(top_srcdir)" "$(top_builddir)" "$(M4)" && \
	  $(ppl_configured_grep_environment) \
	  $(ppl_shell) "$(srcdir)/check_composite_constructors.sh" \
	    "$(top_srcdir)" "$(top_builddir)" "$(M4)" && \
	  $(ppl_configured_grep_environment) \
	  $(ppl_shell) "$(srcdir)/check_new_operations.sh" \
	    "$(top_srcdir)" "$(top_builddir)" "$(M4)"; \
	fi

CLEANFILES = \
ppl_interface_instantiations.m4

# Installed smoke clients never use the build-tree headers or Libtool archives.
installed_interfaces =
if BUILD_C_INTERFACE
installed_interfaces += c
endif BUILD_C_INTERFACE
if BUILD_JAVA_INTERFACE
installed_interfaces += java
endif BUILD_JAVA_INTERFACE
if BUILD_OCAML_INTERFACE
installed_interfaces += ocaml
endif BUILD_OCAML_INTERFACE
if BUILD_CIAO_PROLOG_INTERFACE
installed_interfaces += ciao_prolog
endif BUILD_CIAO_PROLOG_INTERFACE
if BUILD_GNU_PROLOG_INTERFACE
installed_interfaces += gnu_prolog
endif BUILD_GNU_PROLOG_INTERFACE
if BUILD_SICSTUS_PROLOG_INTERFACE
installed_interfaces += sicstus_prolog
endif BUILD_SICSTUS_PROLOG_INTERFACE
if BUILD_SWI_PROLOG_INTERFACE
installed_interfaces += swi_prolog
endif BUILD_SWI_PROLOG_INTERFACE
if BUILD_XSB_PROLOG_INTERFACE
installed_interfaces += xsb_prolog
endif BUILD_XSB_PROLOG_INTERFACE
if BUILD_YAP_PROLOG_INTERFACE
installed_interfaces += yap_prolog
endif BUILD_YAP_PROLOG_INTERFACE

if BUILD_CXX_INTERFACE
installed_cxx = yes
else !BUILD_CXX_INTERFACE
installed_cxx = no
endif !BUILD_CXX_INTERFACE

if ENABLE_SHARED
installed_shared = yes
else !ENABLE_SHARED
installed_shared = no
endif !ENABLE_SHARED

if OCAML_SHARED
installed_ocaml_shared = yes
else !OCAML_SHARED
installed_ocaml_shared = no
endif !OCAML_SHARED

installcheck-local:
	$(AM_V_at)PPL_INSTALLED_INCLUDEDIR="$(DESTDIR)$(includedir)" \
	PPL_INSTALLED_LIBDIR="$(DESTDIR)$(libdir)" \
	PPL_INSTALLED_PKGLIBDIR="$(DESTDIR)$(pkglibdir)" \
	PPL_INSTALLED_DATADIR="$(DESTDIR)$(pkgdatadir)" \
	PPL_INSTALLED_BINDIR="$(DESTDIR)$(bindir)" \
	PPL_INSTALLED_VERSION="$(VERSION)" \
	PPL_INSTALLED_SHARED="$(installed_shared)" \
	PPL_INSTALLED_CXX="$(installed_cxx)" \
	PPL_INSTALLED_PKG_TEST="$(abs_srcdir)/check_installed_pkgconfig.py" \
	PKG_CONFIG="$(PKG_CONFIG)" PYTHON3="$(PYTHON3)" \
	PPL_INSTALLED_INCLUDES="@extra_includes@" \
	PPL_INSTALLED_LIBS="@extra_libraries@ @PPL_CXX_LIBS@ $(LIBS)" \
	PPL_INSTALLED_ZARITH_DIR="@zarith_dir@" \
	PPL_INSTALLED_OCAML_LIBDIR="$(DESTDIR)@ocaml_libdir@" \
	PPL_INSTALLED_OCAML_SHARED="$(installed_ocaml_shared)" \
	PPL_INSTALLED_OCAML_TEST="$(abs_srcdir)/OCaml/check_installed.sh" \
	SHELL="$(SHELL)" \
	CC="$(CC)" CXX="$(CXX)" CPPFLAGS="$(CPPFLAGS)" \
	CFLAGS="$(CFLAGS)" CXXFLAGS="$(CXXFLAGS)" LDFLAGS="$(LDFLAGS)" \
	JAVA="$(JAVA)" JAVAC="$(JAVAC)" OCAMLC="$(OCAMLC)" \
	OCAMLOPT="$(OCAMLOPT)" OCAML="$(OCAML)" OCAMLFIND="$(OCAMLFIND)" \
	CIAOC="$(CIAOC)" GPLC="$(GPLC)" SWI_PROLOG="$(SWI_PROLOG)" \
	XSB_PROLOG="$(XSB_PROLOG)" YAP_PROLOG="$(YAP_PROLOG)" \
	  $(ppl_shell) "$(srcdir)/check_installed.sh" $(installed_interfaces)

EXTRA_DIST += check_installed.sh check_installed_pkgconfig.py

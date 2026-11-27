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

# Doxygen's generated TeX makefiles need make's own quiet switch.
include $(top_srcdir)/tests/configured_tools.am

ppl_latex_makeflags = $(ppl_latex_makeflags_$(V))
ppl_latex_makeflags_ = $(ppl_latex_makeflags_$(AM_DEFAULT_VERBOSITY))
ppl_latex_makeflags_0 = -s
ppl_latex_makeflags_1 =

# All the documentation in docdir.
docdir = @docdir@
htmldir = $(docdir)
pdfdir = $(docdir)
psdir = $(docdir)
txtdir = $(docdir)

DOXYGEN = doxygen
RUN_DOXYGEN = PERL="$(PERL)" $(SHELL) $(srcdir)/run_doxygen.sh "$(DOXYGEN)"

SUBDIRS =
TESTS =

if BUILD_DOCUMENTATION
SUBDIRS += requirements
TESTS += check_reproducible.sh check_html_navigation.sh check_documentation_source.sh check_doxygen_version.sh check_install_manuals.sh
TESTS += check_manual_failures.sh check_latex_manual.sh check_prolog_generic_ranking.sh
TESTS += check_reproducible_pdf.sh check_reproducible_html.sh check_parallel_html_archive.sh
endif BUILD_DOCUMENTATION
TEST_EXTENSIONS = .sh
SH_LOG_COMPILER = $(SHELL)
TESTS_ENVIRONMENT = DOC_TAR="$(DOC_TAR)" SHELL="$(SHELL)" \
M4="$(M4)" GREP="$(GREP)" EGREP="$(EGREP)" \
srcdir="$(srcdir)" abs_builddir="$(abs_builddir)" MAKE="$(MAKE)" DOXYGEN="$(DOXYGEN)" PERL="$(PERL)" INSTALL_MANUALS="@install_manuals@" \
PPL_DOC_TEST_VERSION="@VERSION@"

PDF_LICENSES = \
agpl.pdf \
gpl.pdf \
fdl.pdf

PS_LICENSES = \
agpl.ps.gz \
gpl.ps.gz \
fdl.ps.gz

TXT_LICENSES = \
agpl.txt \
gpl.txt \
fdl.txt

LICENSES = \
$(PDF_LICENSES) \
$(TXT_LICENSES) \
$(PS_LICENSES)

BIBLIOGRAPHIES = \
ppl.bib \
ppl_citations.bib

##### Library Core Manuals (C++ Interface) #####

USER_CORE_HTML_MANUAL = ppl-user-@VERSION@-html.tar.gz
DEVREF_CORE_HTML_MANUAL = ppl-devref-@VERSION@-html.tar.gz

USER_CORE_PDF_MANUAL = ppl-user-@VERSION@.pdf
DEVREF_CORE_PDF_MANUAL = ppl-devref-@VERSION@.pdf

USER_CORE_PS_MANUAL = ppl-user-@VERSION@.ps.gz
DEVREF_CORE_PS_MANUAL = ppl-devref-@VERSION@.ps.gz

USER_CORE_HTML_DIR = ppl-user-@VERSION@-html
DEVREF_CORE_HTML_DIR = ppl-devref-@VERSION@-html

# NOTE: this variable is used to record Makefile dependencies.
# The file path is that of the source directory.
DOX_LICENSE_FILES = \
agpl.dox \
gpl.dox \
fdl.dox

# Current manuals contain the PPL and documentation licenses. Keep the GPL
# sources above for standalone license files and separately licensed material.
# NOTE: this variable is used to populate Doxygen configuration tag INPUT.
# The file path is that of the build directory, hence we cannot use
# variable DOX_LICENSE_FILES defined above.
DOX_LICENSE_INPUT = \
doxygen-source/doc/agpl.dox \
doxygen-source/doc/fdl.dox

DOX_FILES = \
$(DOX_LICENSE_FILES) \
definitions.dox

USER_CORE_STUFF = \
$(DOX_FILES) \
ppl.bib \
user.tex \
ppl.sty \
ppl-manual.sty \
../src/ppl_header.hh ../src/ppl.hh

DEVREF_CORE_STUFF = \
$(DOX_FILES) \
ppl.bib \
devref.tex \
ppl.sty \
ppl-manual.sty \
$(PPL_SOURCE_FILES)


if BUILD_C_INTERFACE

# C Language Interface Manuals

USER_C_INTERFACE_HTML_MANUAL = \
ppl-user-c-interface-@VERSION@-html.tar.gz
DEVREF_C_INTERFACE_HTML_MANUAL = \
ppl-devref-c-interface-@VERSION@-html.tar.gz

USER_C_INTERFACE_PDF_MANUAL = \
ppl-user-c-interface-@VERSION@.pdf
DEVREF_C_INTERFACE_PDF_MANUAL = \
ppl-devref-c-interface-@VERSION@.pdf

USER_C_INTERFACE_PS_MANUAL = \
ppl-user-c-interface-@VERSION@.ps.gz
DEVREF_C_INTERFACE_PS_MANUAL = \
ppl-devref-c-interface-@VERSION@.ps.gz

USER_C_INTERFACE_HTML_DIR = \
ppl-user-c-interface-@VERSION@-html
DEVREF_C_INTERFACE_HTML_DIR = \
ppl-devref-c-interface-@VERSION@-html

COMMON_C_INTERFACE_STUFF = \
$(DOX_LICENSE_FILES) \
ppl.sty \
../configure.ac \
../interfaces/C/ppl_c_version.h.in \
../interfaces/C/ppl_c_header.h \
../interfaces/C/C_interface.dox

USER_C_INTERFACE_STUFF = \
$(COMMON_C_INTERFACE_STUFF) \
user-language-interface.tex

DEVREF_C_INTERFACE_STUFF = \
c-interface-namespaces.dox \
$(COMMON_C_INTERFACE_STUFF) \
devref-language-interface.tex \
../interfaces/C/ppl_c_implementation_common_defs.hh \
../interfaces/C/ppl_c_implementation_common_inlines.hh \
../interfaces/C/ppl_c_implementation_common.cc


# Configuration Dependent C Language Interface Manuals.

USER_CONFIGURED_C_INTERFACE_HTML_MANUAL = \
ppl-user-configured-c-interface-@VERSION@-html.tar.gz
DEVREF_CONFIGURED_C_INTERFACE_HTML_MANUAL = \
ppl-devref-configured-c-interface-@VERSION@-html.tar.gz

USER_CONFIGURED_C_INTERFACE_PDF_MANUAL = \
ppl-user-configured-c-interface-@VERSION@.pdf
DEVREF_CONFIGURED_C_INTERFACE_PDF_MANUAL = \
ppl-devref-configured-c-interface-@VERSION@.pdf

USER_CONFIGURED_C_INTERFACE_PS_MANUAL = \
ppl-user-configured-c-interface-@VERSION@.ps.gz
DEVREF_CONFIGURED_C_INTERFACE_PS_MANUAL = \
ppl-devref-configured-c-interface-@VERSION@.ps.gz

USER_CONFIGURED_C_INTERFACE_HTML_DIR = \
ppl-user-configured-c-interface-@VERSION@-html
DEVREF_CONFIGURED_C_INTERFACE_HTML_DIR = \
ppl-devref-configured-c-interface-@VERSION@-html

USER_CONFIGURED_C_INTERFACE_STUFF = \
$(COMMON_C_INTERFACE_STUFF) \
user-language-interface.tex \
configured-c-inputs.stamp \
$(top_builddir)/interfaces/C/ppl_c.h

CONFIGURED_C_IMPLEMENTATION_FILES = \
$(addprefix $(top_builddir)/interfaces/C/, \
  @required_instantiations_c_cxx_headers@ \
  @required_instantiations_c_cxx_sources@)

DEVREF_CONFIGURED_C_INTERFACE_STUFF = \
$(COMMON_C_INTERFACE_STUFF) \
devref-language-interface.tex \
configured-c-inputs.stamp \
c-interface-namespaces.dox \
$(top_builddir)/interfaces/C/ppl_c.h \
../interfaces/C/ppl_c_implementation_common_defs.hh \
../interfaces/C/ppl_c_implementation_common_inlines.hh \
../interfaces/C/ppl_c_implementation_common.cc \
$(CONFIGURED_C_IMPLEMENTATION_FILES)

endif BUILD_C_INTERFACE


if BUILD_SOME_PROLOG_INTERFACES

# Prolog Language Interface Manuals

USER_PROLOG_INTERFACE_HTML_MANUAL = \
ppl-user-prolog-interface-@VERSION@-html.tar.gz
DEVREF_PROLOG_INTERFACE_HTML_MANUAL = \
ppl-devref-prolog-interface-@VERSION@-html.tar.gz

USER_PROLOG_INTERFACE_PDF_MANUAL = \
ppl-user-prolog-interface-@VERSION@.pdf
DEVREF_PROLOG_INTERFACE_PDF_MANUAL = \
ppl-devref-prolog-interface-@VERSION@.pdf

USER_PROLOG_INTERFACE_PS_MANUAL = \
ppl-user-prolog-interface-@VERSION@.ps.gz
DEVREF_PROLOG_INTERFACE_PS_MANUAL = \
ppl-devref-prolog-interface-@VERSION@.ps.gz

USER_PROLOG_INTERFACE_HTML_DIR = \
ppl-user-prolog-interface-@VERSION@-html
DEVREF_PROLOG_INTERFACE_HTML_DIR = \
ppl-devref-prolog-interface-@VERSION@-html


PROLOG_INTERFACE_ADDITIONAL_DOX_PAGES = \
../interfaces/Prolog/Prolog_interface_sysindep.dox \
../interfaces/Prolog/Prolog_interface_sysindep_domains.dox \
../interfaces/Prolog/Prolog_interface_compilation.dox \
../interfaces/Prolog/Prolog_interface_sysdep.dox

USER_PROLOG_INTERFACE_STUFF = \
$(DOX_LICENSE_FILES) \
user-language-interface.tex \
ppl.sty \
../interfaces/Prolog/Prolog_interface.dox \
$(PROLOG_INTERFACE_ADDITIONAL_DOX_PAGES)

DEVREF_PROLOG_INTERFACE_STUFF = \
prolog-interface-namespaces.dox \
$(DOX_LICENSE_FILES) \
devref-language-interface.tex \
ppl.sty \
../interfaces/Prolog/Prolog_interface.dox \
$(PROLOG_INTERFACE_ADDITIONAL_DOX_PAGES) \
../interfaces/Prolog/ppl_prolog_domain_handles.hh \
../interfaces/Prolog/ppl_prolog_pip_handles.hh \
../interfaces/Prolog/ppl_prolog_common_defs.hh \
../interfaces/Prolog/ppl_prolog_common.cc


# Configuration Dependent Prolog Language Interface Manuals

USER_CONFIGURED_PROLOG_INTERFACE_HTML_MANUAL = \
ppl-user-configured-prolog-interface-@VERSION@-html.tar.gz
DEVREF_CONFIGURED_PROLOG_INTERFACE_HTML_MANUAL = \
ppl-devref-configured-prolog-interface-@VERSION@-html.tar.gz

USER_CONFIGURED_PROLOG_INTERFACE_PDF_MANUAL = \
ppl-user-configured-prolog-interface-@VERSION@.pdf
DEVREF_CONFIGURED_PROLOG_INTERFACE_PDF_MANUAL = \
ppl-devref-configured-prolog-interface-@VERSION@.pdf

USER_CONFIGURED_PROLOG_INTERFACE_PS_MANUAL = \
ppl-user-configured-prolog-interface-@VERSION@.ps.gz
DEVREF_CONFIGURED_PROLOG_INTERFACE_PS_MANUAL = \
ppl-devref-configured-prolog-interface-@VERSION@.ps.gz

USER_CONFIGURED_PROLOG_INTERFACE_HTML_DIR = \
ppl-user-configured-prolog-interface-@VERSION@-html
DEVREF_CONFIGURED_PROLOG_INTERFACE_HTML_DIR = \
ppl-devref-configured-prolog-interface-@VERSION@-html

USER_CONFIGURED_PROLOG_INTERFACE_STUFF = \
configured-prolog-inputs.stamp \
$(DOX_LICENSE_FILES) \
user-language-interface.tex \
ppl.sty \
../interfaces/Prolog/Prolog_configured_interface.dox \
$(PROLOG_INTERFACE_ADDITIONAL_DOX_PAGES) \
$(top_builddir)/interfaces/Prolog/Prolog_configured_domains.dox

CONFIGURED_PROLOG_IMPLEMENTATION_FILES = \
$(addprefix $(top_builddir)/interfaces/Prolog/, \
  @required_instantiations_prolog_cxx_headers@ \
  @required_instantiations_prolog_cxx_sources@)

DEVREF_CONFIGURED_PROLOG_INTERFACE_STUFF = \
configured-prolog-inputs.stamp \
prolog-interface-namespaces.dox \
$(DOX_LICENSE_FILES) \
devref-language-interface.tex \
ppl.sty \
../interfaces/Prolog/Prolog_configured_interface.dox \
$(PROLOG_INTERFACE_ADDITIONAL_DOX_PAGES) \
../interfaces/Prolog/ppl_prolog_domain_handles.hh \
../interfaces/Prolog/ppl_prolog_pip_handles.hh \
../interfaces/Prolog/ppl_prolog_common_defs.hh \
../interfaces/Prolog/ppl_prolog_common.cc \
$(top_builddir)/interfaces/Prolog/ppl_prolog_domains.hh \
$(top_builddir)/interfaces/Prolog/ppl_prolog_domains.cc.stamp \
$(top_builddir)/interfaces/Prolog/Prolog_configured_domains.dox \
$(CONFIGURED_PROLOG_IMPLEMENTATION_FILES)

endif BUILD_SOME_PROLOG_INTERFACES


if BUILD_OCAML_INTERFACE

# OCaml Language Interface Manuals

USER_OCAML_INTERFACE_HTML_MANUAL = \
ppl-user-ocaml-interface-@VERSION@-html.tar.gz
DEVREF_OCAML_INTERFACE_HTML_MANUAL = \
ppl-devref-ocaml-interface-@VERSION@-html.tar.gz

USER_OCAML_INTERFACE_PDF_MANUAL = \
ppl-user-ocaml-interface-@VERSION@.pdf
DEVREF_OCAML_INTERFACE_PDF_MANUAL = \
ppl-devref-ocaml-interface-@VERSION@.pdf

USER_OCAML_INTERFACE_PS_MANUAL = \
ppl-user-ocaml-interface-@VERSION@.ps.gz
DEVREF_OCAML_INTERFACE_PS_MANUAL = \
ppl-devref-ocaml-interface-@VERSION@.ps.gz

USER_OCAML_INTERFACE_HTML_DIR = \
ppl-user-ocaml-interface-@VERSION@-html
DEVREF_OCAML_INTERFACE_HTML_DIR = \
ppl-devref-ocaml-interface-@VERSION@-html

USER_OCAML_INTERFACE_STUFF = \
$(DOX_LICENSE_FILES) \
user-language-interface.tex \
ppl.sty \
../interfaces/OCaml/OCaml_interface.dox \
../interfaces/OCaml/ppl_ocaml_globals.mli

DEVREF_OCAML_INTERFACE_STUFF = \
ocaml-interface-namespaces.dox \
$(DOX_LICENSE_FILES) \
devref-language-interface.tex \
ppl.sty \
../interfaces/OCaml/OCaml_interface.dox \
../interfaces/OCaml/ppl_ocaml_common_defs.hh \
../interfaces/OCaml/ppl_ocaml_common_inlines.hh \
../interfaces/OCaml/ppl_ocaml_common.cc \
../interfaces/OCaml/ppl_ocaml_globals.mli


# Configuration Dependent OCaml Language Interface Manuals.

USER_CONFIGURED_OCAML_INTERFACE_HTML_MANUAL = \
ppl-user-configured-ocaml-interface-@VERSION@-html.tar.gz
DEVREF_CONFIGURED_OCAML_INTERFACE_HTML_MANUAL = \
ppl-devref-configured-ocaml-interface-@VERSION@-html.tar.gz

USER_CONFIGURED_OCAML_INTERFACE_PDF_MANUAL = \
ppl-user-configured-ocaml-interface-@VERSION@.pdf
DEVREF_CONFIGURED_OCAML_INTERFACE_PDF_MANUAL = \
ppl-devref-configured-ocaml-interface-@VERSION@.pdf

USER_CONFIGURED_OCAML_INTERFACE_PS_MANUAL = \
ppl-user-configured-ocaml-interface-@VERSION@.ps.gz
DEVREF_CONFIGURED_OCAML_INTERFACE_PS_MANUAL = \
ppl-devref-configured-ocaml-interface-@VERSION@.ps.gz

USER_CONFIGURED_OCAML_INTERFACE_HTML_DIR = \
ppl-user-configured-ocaml-interface-@VERSION@-html
DEVREF_CONFIGURED_OCAML_INTERFACE_HTML_DIR = \
ppl-devref-configured-ocaml-interface-@VERSION@-html

USER_CONFIGURED_OCAML_INTERFACE_STUFF = \
$(USER_OCAML_INTERFACE_STUFF) \
configured-ocaml-inputs.stamp \
$(top_builddir)/interfaces/OCaml/ppl_ocaml.mli

CONFIGURED_OCAML_IMPLEMENTATION_FILES = \
$(top_builddir)/interfaces/OCaml/ppl_ocaml_domains.hh \
$(addprefix $(top_builddir)/interfaces/OCaml/, \
  @required_instantiations_ocaml_cxx_headers@ \
  @required_instantiations_ocaml_cxx_sources@)

DEVREF_CONFIGURED_OCAML_INTERFACE_STUFF = \
$(DEVREF_OCAML_INTERFACE_STUFF) \
configured-ocaml-inputs.stamp \
$(top_builddir)/interfaces/OCaml/ppl_ocaml.mli \
$(CONFIGURED_OCAML_IMPLEMENTATION_FILES)

endif BUILD_OCAML_INTERFACE

if BUILD_JAVA_INTERFACE

# Java Language Interface Manuals

USER_JAVA_INTERFACE_HTML_MANUAL = \
ppl-user-java-interface-@VERSION@-html.tar.gz
DEVREF_JAVA_INTERFACE_HTML_MANUAL = \
ppl-devref-java-interface-@VERSION@-html.tar.gz

USER_JAVA_INTERFACE_PDF_MANUAL = \
ppl-user-java-interface-@VERSION@.pdf
DEVREF_JAVA_INTERFACE_PDF_MANUAL = \
ppl-devref-java-interface-@VERSION@.pdf

USER_JAVA_INTERFACE_PS_MANUAL = \
ppl-user-java-interface-@VERSION@.ps.gz
DEVREF_JAVA_INTERFACE_PS_MANUAL = \
ppl-devref-java-interface-@VERSION@.ps.gz

USER_JAVA_INTERFACE_HTML_DIR = \
ppl-user-java-interface-@VERSION@-html
DEVREF_JAVA_INTERFACE_HTML_DIR = \
ppl-devref-java-interface-@VERSION@-html

JAVA_INTERFACE_JAVA_FILES = \
../interfaces/Java/parma_polyhedra_library/Fake_Class_for_Doxygen.java \
../interfaces/Java/parma_polyhedra_library/Artificial_Parameter.java \
../interfaces/Java/parma_polyhedra_library/Artificial_Parameter_Sequence.java \
../interfaces/Java/parma_polyhedra_library/Bounded_Integer_Type_Overflow.java \
../interfaces/Java/parma_polyhedra_library/Bounded_Integer_Type_Representation.java \
../interfaces/Java/parma_polyhedra_library/Bounded_Integer_Type_Width.java \
../interfaces/Java/parma_polyhedra_library/By_Reference.java \
../interfaces/Java/parma_polyhedra_library/Coefficient.java \
../interfaces/Java/parma_polyhedra_library/Complexity_Class.java \
../interfaces/Java/parma_polyhedra_library/Congruence.java \
../interfaces/Java/parma_polyhedra_library/Congruence_System.java \
../interfaces/Java/parma_polyhedra_library/Constraint.java \
../interfaces/Java/parma_polyhedra_library/Constraint_System.java \
../interfaces/Java/parma_polyhedra_library/Control_Parameter_Name.java \
../interfaces/Java/parma_polyhedra_library/Control_Parameter_Value.java \
../interfaces/Java/parma_polyhedra_library/Degenerate_Element.java \
../interfaces/Java/parma_polyhedra_library/Domain_Error_Exception.java \
../interfaces/Java/parma_polyhedra_library/Generator.java \
../interfaces/Java/parma_polyhedra_library/Generator_System.java \
../interfaces/Java/parma_polyhedra_library/Generator_Type.java \
../interfaces/Java/parma_polyhedra_library/Grid_Generator.java \
../interfaces/Java/parma_polyhedra_library/Grid_Generator_System.java \
../interfaces/Java/parma_polyhedra_library/Grid_Generator_Type.java \
../interfaces/Java/parma_polyhedra_library/IO.java \
../interfaces/Java/parma_polyhedra_library/Invalid_Argument_Exception.java \
../interfaces/Java/parma_polyhedra_library/Length_Error_Exception.java \
../interfaces/Java/parma_polyhedra_library/Linear_Expression.java \
../interfaces/Java/parma_polyhedra_library/Linear_Expression_Coefficient.java \
../interfaces/Java/parma_polyhedra_library/Linear_Expression_Difference.java \
../interfaces/Java/parma_polyhedra_library/Linear_Expression_Sum.java \
../interfaces/Java/parma_polyhedra_library/Linear_Expression_Times.java \
../interfaces/Java/parma_polyhedra_library/Linear_Expression_Unary_Minus.java \
../interfaces/Java/parma_polyhedra_library/Linear_Expression_Variable.java \
../interfaces/Java/parma_polyhedra_library/Logic_Error_Exception.java \
../interfaces/Java/parma_polyhedra_library/MIP_Problem.java \
../interfaces/Java/parma_polyhedra_library/MIP_Problem_Status.java \
../interfaces/Java/parma_polyhedra_library/Optimization_Mode.java \
../interfaces/Java/parma_polyhedra_library/Overflow_Error_Exception.java \
../interfaces/Java/parma_polyhedra_library/PIP_Decision_Node.java \
../interfaces/Java/parma_polyhedra_library/PIP_Problem.java \
../interfaces/Java/parma_polyhedra_library/PIP_Problem_Control_Parameter_Name.java \
../interfaces/Java/parma_polyhedra_library/PIP_Problem_Control_Parameter_Value.java \
../interfaces/Java/parma_polyhedra_library/PIP_Problem_Status.java \
../interfaces/Java/parma_polyhedra_library/PIP_Solution_Node.java \
../interfaces/Java/parma_polyhedra_library/PIP_Tree_Node.java \
../interfaces/Java/parma_polyhedra_library/PPL_Object.java \
../interfaces/Java/parma_polyhedra_library/Pair.java \
../interfaces/Java/parma_polyhedra_library/Parma_Polyhedra_Library.java \
../interfaces/Java/parma_polyhedra_library/Partial_Function.java \
../interfaces/Java/parma_polyhedra_library/Poly_Con_Relation.java \
../interfaces/Java/parma_polyhedra_library/Poly_Gen_Relation.java \
../interfaces/Java/parma_polyhedra_library/Relation_Symbol.java \
../interfaces/Java/parma_polyhedra_library/Timeout_Exception.java \
../interfaces/Java/parma_polyhedra_library/Variable.java \
../interfaces/Java/parma_polyhedra_library/Variable_Stringifier.java \
../interfaces/Java/parma_polyhedra_library/Variables_Set.java

USER_JAVA_INTERFACE_STUFF = \
$(DOX_LICENSE_FILES) \
user-language-interface.tex \
ppl.sty \
$(JAVA_INTERFACE_JAVA_FILES)

DEVREF_JAVA_INTERFACE_STUFF = \
java-interface-namespaces.dox \
$(DOX_LICENSE_FILES) \
devref-language-interface.tex \
ppl.sty \
$(JAVA_INTERFACE_JAVA_FILES) \
../interfaces/Java/jni/ppl_java_common.cc \
../interfaces/Java/jni/ppl_java_common_defs.hh \
../interfaces/Java/jni/ppl_java_common_inlines.hh \
../interfaces/Java/jni/ppl_java_limits.hh \
../interfaces/Java/jni/ppl_java_globals.cc


# Configuration Dependent Java Language Interface Manuals.

USER_CONFIGURED_JAVA_INTERFACE_HTML_MANUAL = \
ppl-user-configured-java-interface-@VERSION@-html.tar.gz
DEVREF_CONFIGURED_JAVA_INTERFACE_HTML_MANUAL = \
ppl-devref-configured-java-interface-@VERSION@-html.tar.gz

USER_CONFIGURED_JAVA_INTERFACE_PDF_MANUAL = \
ppl-user-configured-java-interface-@VERSION@.pdf
DEVREF_CONFIGURED_JAVA_INTERFACE_PDF_MANUAL = \
ppl-devref-configured-java-interface-@VERSION@.pdf

USER_CONFIGURED_JAVA_INTERFACE_PS_MANUAL = \
ppl-user-configured-java-interface-@VERSION@.ps.gz
DEVREF_CONFIGURED_JAVA_INTERFACE_PS_MANUAL = \
ppl-devref-configured-java-interface-@VERSION@.ps.gz

USER_CONFIGURED_JAVA_INTERFACE_HTML_DIR = \
ppl-user-configured-java-interface-@VERSION@-html
DEVREF_CONFIGURED_JAVA_INTERFACE_HTML_DIR = \
ppl-devref-configured-java-interface-@VERSION@-html

USER_CONFIGURED_JAVA_INTERFACE_STUFF = \
$(USER_JAVA_INTERFACE_STUFF) \
configured-java-inputs.stamp \
$(CONFIGURED_JAVA_FILES)

CONFIGURED_JAVA_FILES = \
$(top_builddir)/interfaces/Java/parma_polyhedra_library/Termination.java \
$(addprefix $(top_builddir)/interfaces/Java/parma_polyhedra_library/, \
  @required_instantiations_java_sources@)

# Developer references include the selected native implementations as well
# as Java declarations.  Keep these explicit so rebuilding tracks both.
CONFIGURED_JAVA_IMPLEMENTATION_FILES = \
$(top_builddir)/interfaces/Java/jni/ppl_java_Termination.cc \
$(addprefix $(top_builddir)/interfaces/Java/jni/, \
  @required_instantiations_java_cxx_sources@)

DEVREF_CONFIGURED_JAVA_INTERFACE_STUFF = \
$(DEVREF_JAVA_INTERFACE_STUFF) \
configured-java-inputs.stamp \
$(CONFIGURED_JAVA_FILES) \
$(CONFIGURED_JAVA_IMPLEMENTATION_FILES)

endif BUILD_JAVA_INTERFACE

###################################################################

# Grouping of dirs and manuals.

USER_HTML_DIRS = \
$(USER_CORE_HTML_DIR) \
$(USER_C_INTERFACE_HTML_DIR) \
$(USER_PROLOG_INTERFACE_HTML_DIR) \
$(USER_OCAML_INTERFACE_HTML_DIR) \
$(USER_JAVA_INTERFACE_HTML_DIR) \
$(USER_CONFIGURED_C_INTERFACE_HTML_DIR) \
$(USER_CONFIGURED_PROLOG_INTERFACE_HTML_DIR) \
$(USER_CONFIGURED_OCAML_INTERFACE_HTML_DIR) \
$(USER_CONFIGURED_JAVA_INTERFACE_HTML_DIR)

DEVREF_HTML_DIRS = \
$(DEVREF_CORE_HTML_DIR) \
$(DEVREF_C_INTERFACE_HTML_DIR) \
$(DEVREF_PROLOG_INTERFACE_HTML_DIR) \
$(DEVREF_OCAML_INTERFACE_HTML_DIR) \
$(DEVREF_JAVA_INTERFACE_HTML_DIR) \
$(DEVREF_CONFIGURED_C_INTERFACE_HTML_DIR) \
$(DEVREF_CONFIGURED_PROLOG_INTERFACE_HTML_DIR) \
$(DEVREF_CONFIGURED_OCAML_INTERFACE_HTML_DIR) \
$(DEVREF_CONFIGURED_JAVA_INTERFACE_HTML_DIR)

HTML_DIRS = $(USER_HTML_DIRS) $(DEVREF_HTML_DIRS)

##### Distributed documentation #####

DIST_HTML_DOCS = \
$(USER_CORE_HTML_MANUAL) \
$(USER_C_INTERFACE_HTML_MANUAL) \
$(USER_PROLOG_INTERFACE_HTML_MANUAL) \
$(USER_OCAML_INTERFACE_HTML_MANUAL) \
$(USER_JAVA_INTERFACE_HTML_MANUAL)

DIST_PDF_DOCS = \
$(PDF_LICENSES) \
$(USER_CORE_PDF_MANUAL) \
$(USER_C_INTERFACE_PDF_MANUAL) \
$(USER_PROLOG_INTERFACE_PDF_MANUAL) \
$(USER_OCAML_INTERFACE_PDF_MANUAL) \
$(USER_JAVA_INTERFACE_PDF_MANUAL)

DIST_PS_DOCS = \
$(PS_LICENSES) \
$(USER_CORE_PS_MANUAL) \
$(USER_C_INTERFACE_PS_MANUAL) \
$(USER_PROLOG_INTERFACE_PS_MANUAL) \
$(USER_OCAML_INTERFACE_PS_MANUAL) \
$(USER_JAVA_INTERFACE_PS_MANUAL)

DIST_TXT_DOCS = \
$(TXT_LICENSES)

DIST_DOCS = \
$(DIST_HTML_DOCS) \
$(DIST_PDF_DOCS) \
$(DIST_PS_DOCS) \
$(DIST_TXT_DOCS)

NONDIST_MANUALS = \
$(USER_CONFIGURED_C_INTERFACE_HTML_MANUAL) \
$(USER_CONFIGURED_PROLOG_INTERFACE_HTML_MANUAL) \
$(USER_CONFIGURED_OCAML_INTERFACE_HTML_MANUAL) \
$(USER_CONFIGURED_JAVA_INTERFACE_HTML_MANUAL) \
$(USER_CONFIGURED_C_INTERFACE_PDF_MANUAL) \
$(USER_CONFIGURED_PROLOG_INTERFACE_PDF_MANUAL) \
$(USER_CONFIGURED_OCAML_INTERFACE_PDF_MANUAL) \
$(USER_CONFIGURED_JAVA_INTERFACE_PDF_MANUAL) \
$(USER_CONFIGURED_C_INTERFACE_PS_MANUAL) \
$(USER_CONFIGURED_PROLOG_INTERFACE_PS_MANUAL) \
$(USER_CONFIGURED_OCAML_INTERFACE_PS_MANUAL) \
$(USER_CONFIGURED_JAVA_INTERFACE_PS_MANUAL) \
$(DEVREF_CORE_HTML_MANUAL) \
$(DEVREF_C_INTERFACE_HTML_MANUAL) \
$(DEVREF_PROLOG_INTERFACE_HTML_MANUAL) \
$(DEVREF_OCAML_INTERFACE_HTML_MANUAL) \
$(DEVREF_JAVA_INTERFACE_HTML_MANUAL) \
$(DEVREF_CORE_PDF_MANUAL) \
$(DEVREF_C_INTERFACE_PDF_MANUAL) \
$(DEVREF_PROLOG_INTERFACE_PDF_MANUAL) \
$(DEVREF_OCAML_INTERFACE_PDF_MANUAL) \
$(DEVREF_JAVA_INTERFACE_PDF_MANUAL) \
$(DEVREF_CORE_PS_MANUAL) \
$(DEVREF_C_INTERFACE_PS_MANUAL) \
$(DEVREF_PROLOG_INTERFACE_PS_MANUAL) \
$(DEVREF_OCAML_INTERFACE_PS_MANUAL) \
$(DEVREF_JAVA_INTERFACE_PS_MANUAL) \
$(DEVREF_CONFIGURED_C_INTERFACE_HTML_MANUAL) \
$(DEVREF_CONFIGURED_PROLOG_INTERFACE_HTML_MANUAL) \
$(DEVREF_CONFIGURED_OCAML_INTERFACE_HTML_MANUAL) \
$(DEVREF_CONFIGURED_JAVA_INTERFACE_HTML_MANUAL) \
$(DEVREF_CONFIGURED_C_INTERFACE_PDF_MANUAL) \
$(DEVREF_CONFIGURED_PROLOG_INTERFACE_PDF_MANUAL) \
$(DEVREF_CONFIGURED_OCAML_INTERFACE_PDF_MANUAL) \
$(DEVREF_CONFIGURED_JAVA_INTERFACE_PDF_MANUAL) \
$(DEVREF_CONFIGURED_C_INTERFACE_PS_MANUAL) \
$(DEVREF_CONFIGURED_PROLOG_INTERFACE_PS_MANUAL) \
$(DEVREF_CONFIGURED_OCAML_INTERFACE_PS_MANUAL) \
$(DEVREF_CONFIGURED_JAVA_INTERFACE_PS_MANUAL)

dist_man_MANS = \
libppl.3 \
libppl_c.3 \
ppl-config.1

##### Build Targets #####

# Core and interface manuals are built by the explicit targets below.
# The requirements subdirectory builds its optional HTML during make all.
all:

user-html: \
$(USER_CORE_HTML_MANUAL) \
$(USER_C_INTERFACE_HTML_MANUAL) \
$(USER_PROLOG_INTERFACE_HTML_MANUAL) \
$(USER_OCAML_INTERFACE_HTML_MANUAL) \
$(USER_JAVA_INTERFACE_HTML_MANUAL)

user-pdf: \
$(USER_CORE_PDF_MANUAL) \
$(USER_C_INTERFACE_PDF_MANUAL) \
$(USER_PROLOG_INTERFACE_PDF_MANUAL) \
$(USER_OCAML_INTERFACE_PDF_MANUAL) \
$(USER_JAVA_INTERFACE_PDF_MANUAL)

user-ps: \
$(USER_CORE_PS_MANUAL) \
$(USER_C_INTERFACE_PS_MANUAL) \
$(USER_PROLOG_INTERFACE_PS_MANUAL) \
$(USER_OCAML_INTERFACE_PS_MANUAL) \
$(USER_JAVA_INTERFACE_PS_MANUAL)

user: user-html user-pdf user-ps

devref-html: \
$(DEVREF_CORE_HTML_MANUAL) \
$(DEVREF_C_INTERFACE_HTML_MANUAL) \
$(DEVREF_PROLOG_INTERFACE_HTML_MANUAL) \
$(DEVREF_OCAML_INTERFACE_HTML_MANUAL) \
$(DEVREF_JAVA_INTERFACE_HTML_MANUAL)

devref-pdf: \
$(DEVREF_CORE_PDF_MANUAL) \
$(DEVREF_C_INTERFACE_PDF_MANUAL) \
$(DEVREF_PROLOG_INTERFACE_PDF_MANUAL) \
$(DEVREF_OCAML_INTERFACE_PDF_MANUAL) \
$(DEVREF_JAVA_INTERFACE_PDF_MANUAL)

devref-ps: \
$(DEVREF_CORE_PS_MANUAL) \
$(DEVREF_C_INTERFACE_PS_MANUAL) \
$(DEVREF_PROLOG_INTERFACE_PS_MANUAL) \
$(DEVREF_OCAML_INTERFACE_PS_MANUAL) \
$(DEVREF_JAVA_INTERFACE_PS_MANUAL)

devref: devref-html devref-pdf devref-ps

user-configured-html: \
$(USER_CONFIGURED_C_INTERFACE_HTML_MANUAL) \
$(USER_CONFIGURED_PROLOG_INTERFACE_HTML_MANUAL) \
$(USER_CONFIGURED_OCAML_INTERFACE_HTML_MANUAL) \
$(USER_CONFIGURED_JAVA_INTERFACE_HTML_MANUAL)

user-configured-pdf: \
$(USER_CONFIGURED_C_INTERFACE_PDF_MANUAL) \
$(USER_CONFIGURED_PROLOG_INTERFACE_PDF_MANUAL) \
$(USER_CONFIGURED_OCAML_INTERFACE_PDF_MANUAL) \
$(USER_CONFIGURED_JAVA_INTERFACE_PDF_MANUAL)

user-configured-ps: \
$(USER_CONFIGURED_C_INTERFACE_PS_MANUAL) \
$(USER_CONFIGURED_PROLOG_INTERFACE_PS_MANUAL) \
$(USER_CONFIGURED_OCAML_INTERFACE_PS_MANUAL) \
$(USER_CONFIGURED_JAVA_INTERFACE_PS_MANUAL)

user-configured: \
user-configured-html \
user-configured-pdf \
user-configured-ps

devref-configured-html: \
$(DEVREF_CONFIGURED_C_INTERFACE_HTML_MANUAL) \
$(DEVREF_CONFIGURED_PROLOG_INTERFACE_HTML_MANUAL) \
$(DEVREF_CONFIGURED_OCAML_INTERFACE_HTML_MANUAL) \
$(DEVREF_CONFIGURED_JAVA_INTERFACE_HTML_MANUAL)

devref-configured-pdf: \
$(DEVREF_CONFIGURED_C_INTERFACE_PDF_MANUAL) \
$(DEVREF_CONFIGURED_PROLOG_INTERFACE_PDF_MANUAL) \
$(DEVREF_CONFIGURED_OCAML_INTERFACE_PDF_MANUAL) \
$(DEVREF_CONFIGURED_JAVA_INTERFACE_PDF_MANUAL)

devref-configured-ps: \
$(DEVREF_CONFIGURED_C_INTERFACE_PS_MANUAL) \
$(DEVREF_CONFIGURED_PROLOG_INTERFACE_PS_MANUAL) \
$(DEVREF_CONFIGURED_OCAML_INTERFACE_PS_MANUAL) \
$(DEVREF_CONFIGURED_JAVA_INTERFACE_PS_MANUAL)

devref-configured: \
devref-configured-html \
devref-configured-pdf \
devref-configured-ps

user-all: user user-configured
devref-all: devref devref-configured

world: user-all devref-all

# Installation: all the distributed *core* docs, as well as
# the distributed docs for all the *enabled* language interfaces.

if BUILD_C_INTERFACE

INSTALL_C_INTERFACE_HTML_DOCS = $(USER_C_INTERFACE_HTML_MANUAL)
INSTALL_C_INTERFACE_PDF_DOCS = $(USER_C_INTERFACE_PDF_MANUAL)
INSTALL_C_INTERFACE_PS_DOCS = $(USER_C_INTERFACE_PS_MANUAL)

endif BUILD_C_INTERFACE

if BUILD_JAVA_INTERFACE

INSTALL_JAVA_INTERFACE_HTML_DOCS = $(USER_JAVA_INTERFACE_HTML_MANUAL)
INSTALL_JAVA_INTERFACE_PDF_DOCS = $(USER_JAVA_INTERFACE_PDF_MANUAL)
INSTALL_JAVA_INTERFACE_PS_DOCS = $(USER_JAVA_INTERFACE_PS_MANUAL)

endif BUILD_JAVA_INTERFACE

if BUILD_OCAML_INTERFACE

INSTALL_OCAML_INTERFACE_HTML_DOCS = $(USER_OCAML_INTERFACE_HTML_MANUAL)
INSTALL_OCAML_INTERFACE_PDF_DOCS = $(USER_OCAML_INTERFACE_PDF_MANUAL)
INSTALL_OCAML_INTERFACE_PS_DOCS = $(USER_OCAML_INTERFACE_PS_MANUAL)

endif BUILD_OCAML_INTERFACE

if BUILD_SOME_PROLOG_INTERFACES

INSTALL_PROLOG_INTERFACE_HTML_DOCS = $(USER_PROLOG_INTERFACE_HTML_MANUAL)
INSTALL_PROLOG_INTERFACE_PDF_DOCS = $(USER_PROLOG_INTERFACE_PDF_MANUAL)
INSTALL_PROLOG_INTERFACE_PS_DOCS = $(USER_PROLOG_INTERFACE_PS_MANUAL)

endif BUILD_SOME_PROLOG_INTERFACES


INSTALL_HTML_DOCS = \
$(USER_CORE_HTML_MANUAL) \
$(INSTALL_C_INTERFACE_HTML_DOCS) \
$(INSTALL_JAVA_INTERFACE_HTML_DOCS) \
$(INSTALL_OCAML_INTERFACE_HTML_DOCS) \
$(INSTALL_PROLOG_INTERFACE_HTML_DOCS)

INSTALL_PDF_DOCS = \
$(PDF_LICENSES) \
$(USER_CORE_PDF_MANUAL) \
$(INSTALL_C_INTERFACE_PDF_DOCS) \
$(INSTALL_JAVA_INTERFACE_PDF_DOCS) \
$(INSTALL_OCAML_INTERFACE_PDF_DOCS) \
$(INSTALL_PROLOG_INTERFACE_PDF_DOCS)

INSTALL_PS_DOCS = \
$(PS_LICENSES) \
$(USER_CORE_PS_MANUAL) \
$(INSTALL_C_INTERFACE_PS_DOCS) \
$(INSTALL_JAVA_INTERFACE_PS_DOCS) \
$(INSTALL_OCAML_INTERFACE_PS_DOCS) \
$(INSTALL_PROLOG_INTERFACE_PS_DOCS)


# Text licences and project notices are installed in either mode.
if INSTALL_MANUALS
automatic_manual_install_targets = install-html install-pdf install-ps
automatic_manual_installdirs_targets = installdirs-html installdirs-pdf installdirs-ps
automatic_manual_uninstall_targets = uninstall-html uninstall-pdf uninstall-ps
else !INSTALL_MANUALS
automatic_manual_install_targets =
automatic_manual_installdirs_targets =
automatic_manual_uninstall_targets =
endif !INSTALL_MANUALS

install-data-local: install-txt $(automatic_manual_install_targets)
installdirs-local: installdirs-txt $(automatic_manual_installdirs_targets)
uninstall-local: uninstall-txt $(automatic_manual_uninstall_targets)


if BUILD_DOCUMENTATION

CONTINUE_IF_NO_DOC = false

else !BUILD_DOCUMENTATION

CONTINUE_IF_NO_DOC = continue

endif !BUILD_DOCUMENTATION


# Installation and uninstallation of HTML documentation.
install-html:
	$(AM_V_at)for ball in $(INSTALL_HTML_DOCS); do \
	  test -f $$ball || test -f $(srcdir)/$$ball \
	    || $(CONTINUE_IF_NO_DOC) || $(MAKE) $$ball; \
	  dir=`basename $$ball .tar.gz`; \
	  $(MKDIR_P) "$(DESTDIR)$(htmldir)/$$dir"; \
	  gunzip -c `if test -f $$ball; then echo .; else echo $(srcdir); fi`/$$ball | tar xf - ; \
	  if test -d $$dir/ocamldoc; then \
	    $(MKDIR_P) "$(DESTDIR)$(htmldir)/$$dir/ocamldoc"; \
	    for file in $$dir/ocamldoc/*; do \
	      $(INSTALL_DATA) $$file \
	        "$(DESTDIR)$(htmldir)/$$dir/ocamldoc/`basename $$file`"; \
	    done; \
	  fi; \
	  for file in $$dir/*; do \
	    test -f "$$file" || continue; \
	    $(INSTALL_DATA) "$$file" "$(DESTDIR)$(htmldir)/$$dir/`basename $$file`"; \
	  done; \
	done

installdirs-html:
	$(AM_V_at)for ball in $(INSTALL_HTML_DOCS); do \
	  dir=`basename $$ball .tar.gz`; \
	  $(MKDIR_P) "$(DESTDIR)$(htmldir)/$$dir"; \
	done

uninstall-html:
	$(AM_V_at)for ball in $(INSTALL_HTML_DOCS); do \
	  dir=`basename $$ball .tar.gz`; \
	  rm -rf "$(DESTDIR)$(htmldir)/$$dir"; \
	done

# Installation and uninstallation of PDF documentation.
install-pdf:
	$(AM_V_at)$(MKDIR_P) "$(DESTDIR)$(pdfdir)"
	$(AM_V_at)for file in $(INSTALL_PDF_DOCS); do \
	  test -f $$file || test -f $(srcdir)/$$file \
	    || $(CONTINUE_IF_NO_DOC) || $(MAKE) $$file; \
	  $(INSTALL_DATA) `if test -f $$file; then echo .; else echo $(srcdir); fi`/$$file "$(DESTDIR)$(pdfdir)/$$file"; \
	done

installdirs-pdf:
	$(AM_V_at)$(MKDIR_P) "$(DESTDIR)$(pdfdir)"

uninstall-pdf:
	$(AM_V_at)for file in $(INSTALL_PDF_DOCS); do \
	  rm -f "$(DESTDIR)$(pdfdir)/$$file"; \
	done

# Installation and uninstallation of PostScript documentation.
# The PostScript documentation is obtained from the PDF one;
# the dependency is needed so as to make sure the PDF documentation
# is fully built before the conversion is performed.
install-ps: install-pdf
	$(AM_V_at)$(MKDIR_P) "$(DESTDIR)$(psdir)"
	$(AM_V_at)for file in $(INSTALL_PS_DOCS); do \
	  test -f $$file || test -f $(srcdir)/$$file \
	    || $(CONTINUE_IF_NO_DOC) || $(MAKE) $$file; \
	  $(INSTALL_DATA) `if test -f $$file; then echo .; else echo $(srcdir); fi`/$$file "$(DESTDIR)$(psdir)/$$file"; \
	done

installdirs-ps:
	$(AM_V_at)$(MKDIR_P) "$(DESTDIR)$(psdir)"

uninstall-ps:
	$(AM_V_at)for file in $(INSTALL_PS_DOCS); do \
	  rm -f "$(DESTDIR)$(psdir)/$$file"; \
	done

# Installation and uninstallation of pure text documentation.
markdown_doc_files = README.doc.md

install-txt:
	$(AM_V_at)$(MKDIR_P) "$(DESTDIR)$(txtdir)"
	$(AM_V_at)for file in $(srcdir)/*.txt $(addprefix $(srcdir)/,$(markdown_doc_files)); do \
	  $(INSTALL_DATA) "$$file" "$(DESTDIR)$(txtdir)/`basename $$file`"; \
	done
	$(AM_V_at)for file in BUGS.md COPYING CREDITS.md ChangeLog ChangeLog_2009-2025 NEWS.md \
	    README.md README.configure.md \
	    README.packaging.md; do \
	  $(INSTALL_DATA) "$(srcdir)/../$$file" "$(DESTDIR)$(txtdir)/$$file"; \
	done

installdirs-txt:
	$(AM_V_at)$(MKDIR_P) "$(DESTDIR)$(txtdir)"

uninstall-txt:
	$(AM_V_at)rm -f "$(DESTDIR)$(txtdir)"/*.txt
	$(AM_V_at)for file in $(markdown_doc_files); do \
	  rm -f "$(DESTDIR)$(txtdir)/$$file"; \
	done
	$(AM_V_at)for file in BUGS.md COPYING CREDITS.md ChangeLog ChangeLog_2009-2025 NEWS.md \
	    README.md README.configure.md \
	    README.packaging.md; do \
	  rm -f "$(DESTDIR)$(txtdir)/$$file"; \
	done

PPL_SOURCE_FILES = $(srcdir)/../src/*.hh $(srcdir)/../src/*.cc

LATEX_DIRS = \
user.latex-dir \
devref.latex-dir \
user-c-interface.latex-dir \
devref-c-interface.latex-dir \
user-prolog-interface.latex-dir \
devref-prolog-interface.latex-dir \
user-ocaml-interface.latex-dir \
devref-ocaml-interface.latex-dir \
user-java-interface.latex-dir \
devref-java-interface.latex-dir \
user-configured-c-interface.latex-dir \
devref-configured-c-interface.latex-dir \
user-configured-prolog-interface.latex-dir \
devref-configured-prolog-interface.latex-dir \
user-configured-ocaml-interface.latex-dir \
devref-configured-ocaml-interface.latex-dir \
user-configured-java-interface.latex-dir \
devref-configured-java-interface.latex-dir

# pdfTeX reads SOURCE_DATE_EPOCH for PDF metadata; FORCE_SOURCE_DATE also
# applies it to TeX's date registers (and hence the manual title date).
# The full developer reference exceeds common pdfTeX string-pool defaults.
# These per-process limits are overridable and never alter global TeX settings.
PPL_TEX_POOL_SIZE ?= 40000000
PPL_TEX_MAX_STRINGS ?= 2000000
TEX_ENV = pool_size=$(PPL_TEX_POOL_SIZE) max_strings=$(PPL_TEX_MAX_STRINGS) \
TEXINPUTS=.:$(abs_srcdir):$(TEXINPUTS) texmf_casefold_search=0 \
TZ=UTC FORCE_SOURCE_DATE=1

# Fixed relative input roots prevent Doxygen's directory-page hashes from
# depending on the absolute checkout and build locations.  Keep Makefile
# prerequisites on the real sources; only Doxygen's INPUT/header paths use
# these aliases.  Order-only prerequisites avoid needless rebuilds.
doxygen-source:
	$(AM_V_GEN)$(PERL) -e 'symlink($$ARGV[0], $$ARGV[1]) || ((readlink($$ARGV[1]) // "") eq $$ARGV[0]) || die "$$ARGV[1]: $$!\n"' "$(abs_top_srcdir)" "$@"

doxygen-build:
	$(AM_V_GEN)$(PERL) -e 'symlink($$ARGV[0], $$ARGV[1]) || ((readlink($$ARGV[1]) // "") eq $$ARGV[0]) || die "$$ARGV[1]: $$!\n"' "$(abs_top_builddir)" "$@"

# PDF-only headers and layout support do not affect generated HTML.
pdf_manual_headers = user.tex devref.tex user-language-interface.tex devref-language-interface.tex ppl-manual.sty

doxygen_latex_dirs = $(patsubst ppl-%-@VERSION@-html,%.latex-dir,$(HTML_DIRS))
requirement_specifications = $(wildcard $(srcdir)/requirements/specifications/*/*.sdoc)
requirement_registry_inputs = $(wildcard $(srcdir)/requirements/hlr/*.sdoc \
$(srcdir)/requirements/llr/*.sdoc) $(requirement_specifications)

if HAVE_PYTHON3
requirement_trace_check = PYTHONDONTWRITEBYTECODE=1 "$(PYTHON3)" \
  "$(srcdir)/requirements/check_traceability.py" --source-root "$(abs_top_srcdir)"
else !HAVE_PYTHON3
requirement_trace_check = :
endif !HAVE_PYTHON3

requirements.dox: $(requirement_registry_inputs) $(srcdir)/requirements_to_doxygen.pl \
$(srcdir)/requirements/check_traceability.py
	$(AM_V_at)$(requirement_trace_check)
	$(AM_V_GEN)tmp="$@.$$$$.tmp"; \
	  $(PERL) $(srcdir)/requirements_to_doxygen.pl $(requirement_registry_inputs) >"$$tmp" \
	  && mv -f "$$tmp" "$@" || { rm -f "$$tmp"; exit 1; }

$(HTML_DIRS) $(doxygen_latex_dirs): $(srcdir)/run_doxygen.sh requirements.dox
$(HTML_DIRS) $(doxygen_latex_dirs): | doxygen-source doxygen-build
$(filter-out user.latex-dir devref.latex-dir,$(doxygen_latex_dirs)): $(srcdir)/interfaces_latex.sed
$(filter-out $(USER_CORE_HTML_DIR) $(DEVREF_CORE_HTML_DIR),$(HTML_DIRS)): $(srcdir)/interfaces_html.sed

# Fix only evidenced Doxygen metadata defects, then reject broken local links.
HTML_NAVIGATION = $(PERL) $(srcdir)/fix_html_navigation.pl
$(HTML_DIRS): $(srcdir)/fix_html_navigation.pl

LATEX_MANUAL = $(PERL) $(srcdir)/fix_latex_manual.pl
user.latex-dir devref.latex-dir: $(srcdir)/fix_latex_manual.pl

.SECONDARY: $(LATEX_DIRS)

user.latex-dir: user.doxyconf-latex $(USER_CORE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) user.doxyconf-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

devref.latex-dir: devref.doxyconf-latex $(DEVREF_CORE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) devref.doxyconf-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

ppl-user-@VERSION@.pdf: user.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C user.latex-dir refman.pdf \
	    && cp -f user.latex-dir/refman.pdf $@

ppl-devref-@VERSION@.pdf: devref.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C devref.latex-dir refman.pdf \
	    && cp -f devref.latex-dir/refman.pdf $@

$(USER_CORE_HTML_DIR): user.doxyconf-html $(filter-out $(pdf_manual_headers),$(USER_CORE_STUFF))
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) user.doxyconf-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

$(DEVREF_CORE_HTML_DIR): devref.doxyconf-html $(filter-out $(pdf_manual_headers),$(DEVREF_CORE_STUFF))
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) devref.doxyconf-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

############################################################################

##### Configuration Independent Language Interface Targets #####

SED_HTML_OPTION = -f $(srcdir)/interfaces_html.sed
SED_LATEX_OPTION = -f $(srcdir)/interfaces_latex.sed

SED_USER_HTML_OPTION = $(SED_HTML_OPTION) \
-e 's|<PPL_SED_TAGFILES>|ppl-user-@VERSION@-html.tag=../ppl-user-@VERSION@-html|'

SED_DEVREF_HTML_OPTION = $(SED_HTML_OPTION) \
-e 's|<PPL_SED_TAGFILES>|ppl-devref-@VERSION@-html.tag=../ppl-devref-@VERSION@-html|'

SED_USER_LATEX_OPTION = \
$(SED_LATEX_OPTION) \
-e 's/<PPL_SED_TAGFILES>//'

SED_DEVREF_LATEX_OPTION = \
$(SED_LATEX_OPTION) \
-e 's/<PPL_SED_TAGFILES>//'

# C Language Interface Targets

# Doxygen does not emit source listings for .dox inputs.  An exact,
# build-only header copy preserves real definition links for the generic
# C declarations without changing the maintained documentation source.
C_interface.dox.h: $(srcdir)/../interfaces/C/C_interface.dox
	$(AM_V_GEN)$(INSTALL_DATA) "$<" "$@"

user-c-interface.latex-dir devref-c-interface.latex-dir \
ppl-user-c-interface-@VERSION@-html \
ppl-devref-c-interface-@VERSION@-html: C_interface.dox.h

if BUILD_C_INTERFACE
user-configured-c-interface.latex-dir devref-configured-c-interface.latex-dir \
$(USER_CONFIGURED_C_INTERFACE_HTML_DIR) \
$(DEVREF_CONFIGURED_C_INTERFACE_HTML_DIR): C_interface.dox.h
endif BUILD_C_INTERFACE


SED_C_NAMESPACE_OPTION = \
  -e 's|doxygen-source/src/namespaces.hh|doxygen-source/doc/c-interface-namespaces.dox|'

# C PDF headers load the shared layout support used by the core manuals.
# Complete brief-member detail and Markdown parsing retain requirement
# associations in brief-only entries and expanded macro comments.
SED_C_PDF_HEADER_OPTION = \
  -e 's|\\usepackage{ppl}|\\usepackage{ppl}\\usepackage{ppl-manual}|'

SED_C_OPTION = $(SED_C_NAMESPACE_OPTION) \
  -e 's/<PPL_SED_CONFIGURED_MANUAL>//' \
  -e 's/<PPL_SED_LANGUAGE_NAME>/C/' \
  -e 's/<PPL_SED_INTERFACE_NAME>/c-interface/' \
  -e 's/<PPL_SED_USEPACKAGE_OCAMLDOC>//'

user-c-interface.latex-dir devref-c-interface.latex-dir \
user-configured-c-interface.latex-dir devref-configured-c-interface.latex-dir: \
$(srcdir)/fix_latex_manual.pl $(srcdir)/ppl-manual.sty

SED_C_INPUT_USER = \
$(DOX_LICENSE_INPUT) \
doxygen-build/interfaces/C/ppl_c_version.h \
doxygen-source/interfaces/C/ppl_c_header.h \
doxygen-build/doc/C_interface.dox.h

SED_C_INPUT_DEVREF = \
$(DOX_LICENSE_INPUT) \
doxygen-build/interfaces/C/ppl_c_version.h \
doxygen-source/interfaces/C/ppl_c_header.h \
doxygen-build/doc/C_interface.dox.h \
doxygen-source/interfaces/C/ppl_c_implementation_common.cc \
doxygen-source/interfaces/C/ppl_c_implementation_common_defs.hh \
doxygen-source/interfaces/C/ppl_c_implementation_common_inlines.hh

user-c-interface.latex-dir: \
user-language-interface.doxyconf \
$(USER_C_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_C_OPTION) $(SED_C_PDF_HEADER_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-c-interface.tex
	$(AM_V_at)$(SED) $(SED_C_OPTION) $(SED_USER_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_C_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-c-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' \
	    >> Doxyfile.user-c-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-c-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

devref-c-interface.latex-dir: \
devref-language-interface.doxyconf \
$(DEVREF_C_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_C_OPTION) $(SED_C_PDF_HEADER_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-c-interface.tex
	$(AM_V_at)$(SED) $(SED_C_OPTION) $(SED_DEVREF_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_C_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-c-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' \
	    >> Doxyfile.devref-c-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-c-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

ppl-user-c-interface-@VERSION@.pdf: user-c-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C user-c-interface.latex-dir refman.pdf \
	    && cp -f user-c-interface.latex-dir/refman.pdf $@

ppl-devref-c-interface-@VERSION@.pdf: devref-c-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C devref-c-interface.latex-dir refman.pdf \
	    && cp -f devref-c-interface.latex-dir/refman.pdf $@

ppl-user-c-interface-@VERSION@-html: \
user-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(USER_C_INTERFACE_STUFF)) $(USER_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_C_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-c-interface.tex
	$(AM_V_at)$(SED) $(SED_C_OPTION) $(SED_USER_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_C_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-c-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-c-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

ppl-devref-c-interface-@VERSION@-html: \
$(srcdir)/publish_documentation_source.pl \
devref-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(DEVREF_C_INTERFACE_STUFF)) $(DEVREF_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_C_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-c-interface.tex
	$(AM_V_at)$(SED) $(SED_C_OPTION) $(SED_DEVREF_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_C_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-c-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-c-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(PERL) $(srcdir)/publish_documentation_source.pl \
	    $(srcdir)/../interfaces/C/C_interface.dox "$@/C__interface_8dox_source.html"
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

# (System Independent) Prolog Language Interface Targets

SED_PROLOG_NAMESPACE_OPTION = \
  -e 's|doxygen-source/src/namespaces.hh|doxygen-source/doc/prolog-interface-namespaces.dox|'

SED_PROLOG_PDF_HEADER_OPTION = \
  -e 's|\\usepackage{ppl}|\\usepackage{ppl}\\usepackage{ppl-manual}|' \
  -e 's|\\setcounter{tocdepth}{2}|\\setcounter{tocdepth}{3}|'

SED_PROLOG_OPTION = $(SED_PROLOG_NAMESPACE_OPTION) \
  -e 's/<PPL_SED_CONFIGURED_MANUAL>//' \
  -e 's/<PPL_SED_LANGUAGE_NAME>/Prolog/' \
  -e 's/<PPL_SED_INTERFACE_NAME>/prolog-interface/' \
  -e 's/<PPL_SED_USEPACKAGE_OCAMLDOC>//'

SED_PROLOG_INPUT_USER = \
$(DOX_LICENSE_INPUT) \
doxygen-source/interfaces/Prolog/Prolog_interface.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_sysindep.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_sysindep_domains.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_compilation.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_sysdep.dox

SED_PROLOG_INPUT_DEVREF = \
$(DOX_LICENSE_INPUT) \
doxygen-source/interfaces/Prolog/Prolog_interface.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_sysindep.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_sysindep_domains.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_compilation.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_sysdep.dox \
doxygen-source/interfaces/Prolog/ppl_prolog_domain_handles.hh \
doxygen-source/interfaces/Prolog/ppl_prolog_pip_handles.hh \
doxygen-source/interfaces/Prolog/ppl_prolog_common_defs.hh \
doxygen-source/interfaces/Prolog/ppl_prolog_common.cc

user-prolog-interface.latex-dir devref-prolog-interface.latex-dir \
user-configured-prolog-interface.latex-dir devref-configured-prolog-interface.latex-dir: \
$(srcdir)/fix_latex_manual.pl $(srcdir)/ppl-manual.sty

user-prolog-interface.latex-dir: \
user-language-interface.doxyconf \
$(USER_PROLOG_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_PROLOG_OPTION) $(SED_PROLOG_PDF_HEADER_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-prolog-interface.tex
	$(AM_V_at)$(SED) $(SED_PROLOG_OPTION) $(SED_USER_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_PROLOG_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-prolog-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' \
	    >> Doxyfile.user-prolog-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-prolog-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

devref-prolog-interface.latex-dir: \
devref-language-interface.doxyconf \
$(DEVREF_PROLOG_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_PROLOG_OPTION) $(SED_PROLOG_PDF_HEADER_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-prolog-interface.tex
	$(AM_V_at)$(SED) $(SED_PROLOG_OPTION) $(SED_DEVREF_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_PROLOG_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-prolog-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' \
	    >> Doxyfile.devref-prolog-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-prolog-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

ppl-user-prolog-interface-@VERSION@.pdf: user-prolog-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C user-prolog-interface.latex-dir refman.pdf \
	    && cp -f user-prolog-interface.latex-dir/refman.pdf $@

ppl-devref-prolog-interface-@VERSION@.pdf: devref-prolog-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C devref-prolog-interface.latex-dir refman.pdf \
	    && cp -f devref-prolog-interface.latex-dir/refman.pdf $@

ppl-user-prolog-interface-@VERSION@-html: \
user-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(USER_PROLOG_INTERFACE_STUFF)) $(USER_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_PROLOG_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-prolog-interface.tex
	$(AM_V_at)$(SED) $(SED_PROLOG_OPTION) $(SED_USER_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_PROLOG_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-prolog-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-prolog-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

ppl-devref-prolog-interface-@VERSION@-html: \
devref-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(DEVREF_PROLOG_INTERFACE_STUFF)) $(DEVREF_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_PROLOG_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-prolog-interface.tex
	$(AM_V_at)$(SED) $(SED_PROLOG_OPTION) $(SED_DEVREF_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_PROLOG_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf > \
	    Doxyfile.devref-prolog-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-prolog-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

# OCaml Language Interface Targets

SED_OCAML_NAMESPACE_OPTION = \
  -e 's|doxygen-source/src/namespaces.hh|doxygen-source/doc/ocaml-interface-namespaces.dox|'

SED_OCAML_PDF_HEADER_OPTION = \
  -e 's|\\usepackage{ppl}|\\usepackage{ppl}\\usepackage{ppl-manual}|' \
  -e 's|\\setcounter{tocdepth}{2}|\\setcounter{tocdepth}{3}|'

SED_OCAML_OPTION = $(SED_OCAML_NAMESPACE_OPTION) \
  -e 's/^\(ENABLED_SECTIONS[[:space:]]*=.*\)/\1 OCaml_Polyhedron_API/' \
  -e 's/<PPL_SED_CONFIGURED_MANUAL>//' \
  -e 's/<PPL_SED_LANGUAGE_NAME>/OCaml/' \
  -e 's/<PPL_SED_INTERFACE_NAME>/ocaml-interface/' \
  -e 's/<PPL_SED_USEPACKAGE_OCAMLDOC>/\\usepackage{ocamldoc}/'

SED_OCAML_INPUT_USER = \
$(DOX_LICENSE_INPUT) \
doxygen-source/interfaces/OCaml/OCaml_interface.dox

SED_OCAML_INPUT_DEVREF = \
$(DOX_LICENSE_INPUT) \
doxygen-source/interfaces/OCaml/OCaml_interface.dox \
doxygen-source/interfaces/OCaml/ppl_ocaml_common.cc \
doxygen-source/interfaces/OCaml/ppl_ocaml_common_defs.hh \
doxygen-source/interfaces/OCaml/ppl_ocaml_common_inlines.hh

OCAMLDOC_HTML_OPTIONS = \
-I "@zarith_dir@" -I $(top_builddir)/interfaces/OCaml -html

OCAMLDOC_LATEX_OPTIONS = \
-I "@zarith_dir@" -I $(top_builddir)/interfaces/OCaml \
-latex -noheader -notrailer -notoc -latextitle 0,subsubsection

user-ocaml-interface.latex-dir devref-ocaml-interface.latex-dir \
user-configured-ocaml-interface.latex-dir devref-configured-ocaml-interface.latex-dir: \
$(srcdir)/fix_latex_manual.pl $(srcdir)/ppl-manual.sty

user-ocaml-interface.latex-dir: \
user-language-interface.doxyconf \
$(USER_OCAML_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_OCAML_OPTION) $(SED_OCAML_PDF_HEADER_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-ocaml-interface.tex
	$(AM_V_at)$(SED) $(SED_OCAML_OPTION) $(SED_USER_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_OCAML_INPUT_USER)"'|' \
	    user-language-interface.doxyconf > \
	    Doxyfile.user-ocaml-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' \
	    >> Doxyfile.user-ocaml-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-ocaml-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(OCAMLDOC) $(OCAMLDOC_LATEX_OPTIONS) -o $@/ocamldoc.tex \
		$(srcdir)/../interfaces/OCaml/ppl_ocaml_globals.mli || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

devref-ocaml-interface.latex-dir: \
devref-language-interface.doxyconf \
$(DEVREF_OCAML_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_OCAML_OPTION) $(SED_OCAML_PDF_HEADER_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-ocaml-interface.tex
	$(AM_V_at)$(SED) $(SED_OCAML_OPTION) $(SED_DEVREF_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_OCAML_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-ocaml-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' \
	    >> Doxyfile.devref-ocaml-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-ocaml-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(OCAMLDOC) $(OCAMLDOC_LATEX_OPTIONS) -o $@/ocamldoc.tex \
		$(srcdir)/../interfaces/OCaml/ppl_ocaml_globals.mli || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

ppl-user-ocaml-interface-@VERSION@.pdf: user-ocaml-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C user-ocaml-interface.latex-dir refman.pdf \
	    && cp -f user-ocaml-interface.latex-dir/refman.pdf $@

ppl-devref-ocaml-interface-@VERSION@.pdf: devref-ocaml-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C devref-ocaml-interface.latex-dir refman.pdf \
	    && cp -f devref-ocaml-interface.latex-dir/refman.pdf $@

ppl-user-ocaml-interface-@VERSION@-html: \
user-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(USER_OCAML_INTERFACE_STUFF)) $(USER_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_OCAML_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-ocaml-interface.tex
	$(AM_V_at)$(SED) $(SED_OCAML_OPTION) $(SED_USER_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_OCAML_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-ocaml-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-ocaml-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)mkdir $@/ocamldoc || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(OCAMLDOC) $(OCAMLDOC_HTML_OPTIONS) -d $@/ocamldoc \
		$(srcdir)/../interfaces/OCaml/ppl_ocaml_globals.mli || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

ppl-devref-ocaml-interface-@VERSION@-html: \
devref-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(DEVREF_OCAML_INTERFACE_STUFF)) $(DEVREF_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_OCAML_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-ocaml-interface.tex
	$(AM_V_at)$(SED) $(SED_OCAML_OPTION) $(SED_DEVREF_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_OCAML_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-ocaml-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-ocaml-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)mkdir $@/ocamldoc || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(OCAMLDOC) $(OCAMLDOC_HTML_OPTIONS) -d $@/ocamldoc \
		$(srcdir)/../interfaces/OCaml/ppl_ocaml_globals.mli || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

# Java Language Interface Targets

SED_JAVA_NAMESPACE_OPTION = \
  -e 's|doxygen-source/src/namespaces.hh|doxygen-source/doc/java-interface-namespaces.dox|'

SED_JAVA_PDF_HEADER_OPTION = \
  -e 's|\\usepackage{ppl}|\\usepackage{ppl}\\usepackage{ppl-manual}|' \
  -e 's|\\hyperlink{GFDL}|\\hyperlink{_g_f_d_l}|g' \
  -e 's|\\hyperlink{AGPL}|\\hyperlink{_a_g_p_l}|g'

SED_JAVA_OPTION = $(SED_JAVA_NAMESPACE_OPTION) \
  -e 's/<PPL_SED_CONFIGURED_MANUAL>//' \
  -e 's/<PPL_SED_LANGUAGE_NAME>/Java/' \
  -e 's/<PPL_SED_INTERFACE_NAME>/java-interface/' \
  -e 's/<PPL_SED_USEPACKAGE_OCAMLDOC>//'

user-java-interface.latex-dir devref-java-interface.latex-dir \
user-configured-java-interface.latex-dir devref-configured-java-interface.latex-dir: \
$(srcdir)/fix_latex_manual.pl $(srcdir)/ppl-manual.sty

SED_JAVA_INPUT_USER = \
$(DOX_LICENSE_INPUT) \
doxygen-source/interfaces/Java/parma_polyhedra_library

SED_JAVA_INPUT_DEVREF = \
$(DOX_LICENSE_INPUT) \
doxygen-source/interfaces/Java/parma_polyhedra_library \
doxygen-source/interfaces/Java/jni/ppl_java_common.cc \
doxygen-source/interfaces/Java/jni/ppl_java_common_defs.hh \
doxygen-source/interfaces/Java/jni/ppl_java_common_inlines.hh \
doxygen-source/interfaces/Java/jni/ppl_java_limits.hh \
doxygen-source/interfaces/Java/jni/ppl_java_globals.cc

user-java-interface.latex-dir: \
user-language-interface.doxyconf \
$(USER_JAVA_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_JAVA_OPTION) $(SED_JAVA_PDF_HEADER_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-java-interface.tex
	$(AM_V_at)$(SED) $(SED_JAVA_OPTION) $(SED_USER_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_JAVA_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-java-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' 'CASE_SENSE_NAMES = NO' \
	    >> Doxyfile.user-java-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-java-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

devref-java-interface.latex-dir: \
devref-language-interface.doxyconf \
$(DEVREF_JAVA_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_JAVA_OPTION) $(SED_JAVA_PDF_HEADER_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-java-interface.tex
	$(AM_V_at)$(SED) $(SED_JAVA_OPTION) $(SED_DEVREF_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_JAVA_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-java-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' 'CASE_SENSE_NAMES = NO' \
	    >> Doxyfile.devref-java-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-java-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

ppl-user-java-interface-@VERSION@.pdf: user-java-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C user-java-interface.latex-dir refman.pdf \
	    && cp -f user-java-interface.latex-dir/refman.pdf $@

ppl-devref-java-interface-@VERSION@.pdf: devref-java-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C devref-java-interface.latex-dir refman.pdf \
	    && cp -f devref-java-interface.latex-dir/refman.pdf $@

ppl-user-java-interface-@VERSION@-html: \
user-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(USER_JAVA_INTERFACE_STUFF)) $(USER_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_JAVA_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-java-interface.tex
	$(AM_V_at)$(SED) $(SED_JAVA_OPTION) $(SED_USER_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_JAVA_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-java-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-java-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

ppl-devref-java-interface-@VERSION@-html: \
devref-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(DEVREF_JAVA_INTERFACE_STUFF)) $(DEVREF_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_JAVA_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-java-interface.tex
	$(AM_V_at)$(SED) $(SED_JAVA_OPTION) $(SED_DEVREF_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_JAVA_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-java-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-java-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

############################################################################

##### Configuration Dependent Language Interface Targets #####

# The configured interfaces share the instantiation registry.
$(top_builddir)/interfaces/ppl_interface_instantiations.m4: $(top_builddir)/interfaces/Makefile
	$(AM_V_GEN)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces ppl_interface_instantiations.m4

# Configuration-Dependent C Language Interface Targets
if BUILD_C_INTERFACE

# Delegate generated inputs to their owning Makefile once per update,
# without building the numerical library.  Track its generator inputs here
# too, so an explicit documentation build cannot use stale C declarations.
configured_c_inputs = \
$(top_builddir)/interfaces/C/ppl_c.h \
$(top_builddir)/interfaces/C/ppl_c_implementation_domains.hh \
$(top_builddir)/interfaces/C/ppl_c_implementation_domains.cc.stamp \
$(CONFIGURED_C_IMPLEMENTATION_FILES)

configured_c_generator_inputs = \
$(wildcard $(srcdir)/../interfaces/C/ppl_interface_generator_c_*.m4) \
$(wildcard $(srcdir)/../interfaces/ppl_interface_generator_common*.m4) \
$(srcdir)/../interfaces/ppl_interface_generator_copyright \
$(srcdir)/../interfaces/C/ppl_c_header.h \
$(srcdir)/../interfaces/C/ppl_c_version.h.in \
$(srcdir)/../utils/build_header.pl.in \
$(top_builddir)/interfaces/C/Makefile \
$(top_builddir)/interfaces/C/ppl_c_version.h \
$(top_builddir)/interfaces/ppl_interface_instantiations.m4

# A missing generated member must invalidate the shared stamp as well.
configured_c_missing_inputs = $(filter-out $(wildcard $(configured_c_inputs)),$(configured_c_inputs))
.PHONY: $(if $(configured_c_missing_inputs),configured-c-inputs.stamp)

configured-c-inputs.stamp: $(configured_c_generator_inputs)
	$(AM_V_GEN)if test -n "$(configured_c_missing_inputs)"; then \
	  rm -f $(top_builddir)/interfaces/C/ppl_c_implementation_domains.hh \
	    $(top_builddir)/interfaces/C/ppl_c_implementation_domains.cc.stamp; \
	fi
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/utils build_header.pl
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces/C \
	  ppl_c.h ppl_c_implementation_domains.hh ppl_c_implementation_domains.cc.stamp
	$(AM_V_at)touch $@

$(configured_c_inputs): | configured-c-inputs.stamp

SED_CONFIGURED_C_OPTION = $(SED_C_NAMESPACE_OPTION) \
  -e 's/<PPL_SED_CONFIGURED_MANUAL>/PPL_DOXYGEN_CONFIGURED_MANUAL/' \
  -e 's/<PPL_SED_LANGUAGE_NAME>/Configured C/' \
  -e 's/^EXTRACT_ALL[[:space:]]*=.*/EXTRACT_ALL = YES/' \
  -e 's/<PPL_SED_INTERFACE_NAME>/configured-c-interface/' \
  -e 's/<PPL_SED_USEPACKAGE_OCAMLDOC>//'

SED_CONFIGURED_C_INPUT_USER = \
$(DOX_LICENSE_INPUT) \
doxygen-build/interfaces/C/ppl_c.h

SED_CONFIGURED_C_INPUT_DEVREF = \
$(DOX_LICENSE_INPUT) \
doxygen-build/interfaces/C/ppl_c.h \
doxygen-source/interfaces/C/ppl_c_implementation_common.cc \
doxygen-source/interfaces/C/ppl_c_implementation_common_defs.hh \
doxygen-source/interfaces/C/ppl_c_implementation_common_inlines.hh \
$(patsubst $(top_builddir)/%,doxygen-build/%,$(CONFIGURED_C_IMPLEMENTATION_FILES))

user-configured-c-interface.latex-dir: \
user-language-interface.doxyconf \
$(USER_CONFIGURED_C_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_C_OPTION) $(SED_C_PDF_HEADER_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-configured-c-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_C_OPTION) $(SED_USER_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_C_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-configured-c-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' \
	    >> Doxyfile.user-configured-c-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-configured-c-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

devref-configured-c-interface.latex-dir: \
devref-language-interface.doxyconf \
$(DEVREF_CONFIGURED_C_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_C_OPTION) $(SED_C_PDF_HEADER_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-configured-c-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_C_OPTION) $(SED_DEVREF_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_C_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-configured-c-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' \
	    >> Doxyfile.devref-configured-c-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-configured-c-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

ppl-user-configured-c-interface-@VERSION@.pdf: \
user-configured-c-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C user-configured-c-interface.latex-dir refman.pdf \
	  && cp -f user-configured-c-interface.latex-dir/refman.pdf $@

ppl-devref-configured-c-interface-@VERSION@.pdf: \
devref-configured-c-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C devref-configured-c-interface.latex-dir refman.pdf \
	    && cp -f devref-configured-c-interface.latex-dir/refman.pdf $@

ppl-user-configured-c-interface-@VERSION@-html: \
user-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(USER_CONFIGURED_C_INTERFACE_STUFF)) $(USER_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_C_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-configured-c-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_C_OPTION) $(SED_USER_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_C_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-configured-c-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-configured-c-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

ppl-devref-configured-c-interface-@VERSION@-html: \
devref-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(DEVREF_CONFIGURED_C_INTERFACE_STUFF)) $(DEVREF_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_C_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-configured-c-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_C_OPTION) $(SED_DEVREF_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_C_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-configured-c-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-configured-c-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

endif BUILD_C_INTERFACE

# Configuration-Dependent Prolog Language Interface Targets
if BUILD_SOME_PROLOG_INTERFACES

# Generate the selected documentation and native source inputs through
# their owning Makefile, without compiling the numerical library.
configured_prolog_inputs = \
$(top_builddir)/interfaces/Prolog/Prolog_configured_domains.dox \
$(top_builddir)/interfaces/Prolog/ppl_prolog_domains.hh \
$(top_builddir)/interfaces/Prolog/ppl_prolog_domains.cc.stamp \
$(CONFIGURED_PROLOG_IMPLEMENTATION_FILES)

configured_prolog_generator_inputs = \
$(wildcard $(srcdir)/../interfaces/Prolog/ppl_interface_generator_prolog_*.m4) \
$(wildcard $(srcdir)/../interfaces/ppl_interface_generator_common*.m4) \
$(srcdir)/../interfaces/ppl_interface_generator_copyright \
$(top_builddir)/interfaces/Prolog/Makefile \
$(top_builddir)/interfaces/ppl_interface_instantiations.m4

configured_prolog_missing_inputs = $(filter-out $(wildcard $(configured_prolog_inputs)),$(configured_prolog_inputs))
.PHONY: $(if $(configured_prolog_missing_inputs),configured-prolog-inputs.stamp)

configured-prolog-inputs.stamp: $(configured_prolog_generator_inputs)
	$(AM_V_GEN)if test -n "$(configured_prolog_missing_inputs)"; then \
	  rm -f $(top_builddir)/interfaces/Prolog/ppl_prolog_domains.hh \
	    $(top_builddir)/interfaces/Prolog/ppl_prolog_domains.cc.stamp; \
	fi
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces/Prolog \
	  Prolog_configured_domains.dox ppl_prolog_domains.hh ppl_prolog_domains.cc.stamp
	$(AM_V_at)touch $@

$(configured_prolog_inputs): | configured-prolog-inputs.stamp

SED_CONFIGURED_PROLOG_OPTION = $(SED_PROLOG_NAMESPACE_OPTION) \
  -e 's/<PPL_SED_CONFIGURED_MANUAL>/PPL_DOXYGEN_CONFIGURED_MANUAL/' \
  -e 's/<PPL_SED_LANGUAGE_NAME>/Configured Prolog/' \
  -e 's/<PPL_SED_INTERFACE_NAME>/configured-prolog-interface/' \
  -e 's/<PPL_SED_USEPACKAGE_OCAMLDOC>//'

SED_CONFIGURED_PROLOG_INPUT_USER = \
$(DOX_LICENSE_INPUT) \
doxygen-source/interfaces/Prolog/Prolog_configured_interface.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_sysindep.dox \
doxygen-build/interfaces/Prolog/Prolog_configured_domains.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_compilation.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_sysdep.dox

SED_CONFIGURED_PROLOG_INPUT_DEVREF = \
$(DOX_LICENSE_INPUT) \
doxygen-source/interfaces/Prolog/Prolog_configured_interface.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_sysindep.dox \
doxygen-build/interfaces/Prolog/Prolog_configured_domains.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_compilation.dox \
doxygen-source/interfaces/Prolog/Prolog_interface_sysdep.dox \
doxygen-source/interfaces/Prolog/ppl_prolog_domain_handles.hh \
doxygen-source/interfaces/Prolog/ppl_prolog_pip_handles.hh \
doxygen-source/interfaces/Prolog/ppl_prolog_common_defs.hh \
doxygen-source/interfaces/Prolog/ppl_prolog_common.cc \
$(patsubst $(top_builddir)/%,doxygen-build/%,$(CONFIGURED_PROLOG_IMPLEMENTATION_FILES))

user-configured-prolog-interface.latex-dir: \
user-language-interface.doxyconf \
$(USER_CONFIGURED_PROLOG_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_PROLOG_OPTION) $(SED_PROLOG_PDF_HEADER_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-configured-prolog-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_PROLOG_OPTION) $(SED_USER_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_PROLOG_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-configured-prolog-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' \
	    >> Doxyfile.user-configured-prolog-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-configured-prolog-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

devref-configured-prolog-interface.latex-dir: \
devref-language-interface.doxyconf \
$(DEVREF_CONFIGURED_PROLOG_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_PROLOG_OPTION) $(SED_PROLOG_PDF_HEADER_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-configured-prolog-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_PROLOG_OPTION) $(SED_DEVREF_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_PROLOG_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-configured-prolog-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' \
	    >> Doxyfile.devref-configured-prolog-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-configured-prolog-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

ppl-user-configured-prolog-interface-@VERSION@.pdf: \
user-configured-prolog-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C user-configured-prolog-interface.latex-dir \
	    refman.pdf \
	    && cp -f user-configured-prolog-interface.latex-dir/refman.pdf $@

ppl-devref-configured-prolog-interface-@VERSION@.pdf: \
devref-configured-prolog-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C devref-configured-prolog-interface.latex-dir \
	    refman.pdf \
	    && cp -f devref-configured-prolog-interface.latex-dir/refman.pdf $@

ppl-user-configured-prolog-interface-@VERSION@-html: \
user-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(USER_CONFIGURED_PROLOG_INTERFACE_STUFF)) $(USER_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_PROLOG_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-configured-prolog-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_PROLOG_OPTION) $(SED_USER_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_PROLOG_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-configured-prolog-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-configured-prolog-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

ppl-devref-configured-prolog-interface-@VERSION@-html: \
devref-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(DEVREF_CONFIGURED_PROLOG_INTERFACE_STUFF)) $(DEVREF_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_PROLOG_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-configured-prolog-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_PROLOG_OPTION) $(SED_DEVREF_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_PROLOG_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-configured-prolog-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-configured-prolog-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

endif BUILD_SOME_PROLOG_INTERFACES

# Configuration-Dependent OCaml Language Interface Targets
if BUILD_OCAML_INTERFACE

# Generate documentation inputs through their owning Makefile without
# compiling the OCaml module or native stubs. Include the shared declarations
# because the configured interface incorporates their contents.
configured_ocaml_inputs = \
$(top_builddir)/interfaces/OCaml/ppl_ocaml.mli \
$(top_builddir)/interfaces/OCaml/ppl_ocaml_domains_cc_files.stamp \
$(CONFIGURED_OCAML_IMPLEMENTATION_FILES)

configured_ocaml_generator_inputs = \
$(wildcard $(srcdir)/../interfaces/OCaml/ppl_interface_generator_ocaml_*.m4) \
$(wildcard $(srcdir)/../interfaces/ppl_interface_generator_common*.m4) \
$(srcdir)/../interfaces/ppl_interface_generator_copyright \
$(srcdir)/../interfaces/OCaml/ppl_ocaml_globals.mli \
$(top_builddir)/interfaces/OCaml/Makefile \
$(top_builddir)/interfaces/ppl_interface_instantiations.m4

configured_ocaml_missing_inputs = $(filter-out $(wildcard $(configured_ocaml_inputs)),$(configured_ocaml_inputs))
.PHONY: $(if $(configured_ocaml_missing_inputs),configured-ocaml-inputs.stamp)

configured-ocaml-inputs.stamp: $(configured_ocaml_generator_inputs)
	$(AM_V_GEN)if test -n "$(configured_ocaml_missing_inputs)"; then \
	  rm -f $(top_builddir)/interfaces/OCaml/ppl_ocaml_domains.hh \
	    $(top_builddir)/interfaces/OCaml/ppl_ocaml_domains_cc_files.stamp; \
	fi
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces/OCaml \
	  ppl_ocaml.mli ppl_ocaml_domains.hh ppl_ocaml_domains_cc_files.stamp
	$(AM_V_at)touch $@

$(configured_ocaml_inputs): | configured-ocaml-inputs.stamp

# Match the narrative chapter to the actual selected Polyhedron bindings.
configured_ocaml_sections = $(if $(filter ppl_ocaml_Polyhedron.cc,@required_instantiations_ocaml_cxx_sources@),OCaml_Polyhedron_API)

SED_CONFIGURED_OCAML_OPTION = $(SED_OCAML_NAMESPACE_OPTION) \
  -e 's/^\(ENABLED_SECTIONS[[:space:]]*=.*\)/\1 $(configured_ocaml_sections)/' \
  -e 's/<PPL_SED_CONFIGURED_MANUAL>/PPL_DOXYGEN_CONFIGURED_MANUAL/' \
  -e 's/<PPL_SED_LANGUAGE_NAME>/Configured OCaml/' \
  -e 's/<PPL_SED_INTERFACE_NAME>/configured-ocaml-interface/' \
  -e 's/<PPL_SED_USEPACKAGE_OCAMLDOC>/\\usepackage{ocamldoc}/'

SED_CONFIGURED_OCAML_INPUT_USER = \
$(DOX_LICENSE_INPUT) \
doxygen-source/interfaces/OCaml/OCaml_interface.dox

SED_CONFIGURED_OCAML_INPUT_DEVREF = \
$(DOX_LICENSE_INPUT) \
doxygen-source/interfaces/OCaml/OCaml_interface.dox \
doxygen-source/interfaces/OCaml/ppl_ocaml_common.cc \
doxygen-source/interfaces/OCaml/ppl_ocaml_common_defs.hh \
doxygen-source/interfaces/OCaml/ppl_ocaml_common_inlines.hh \
$(patsubst $(top_builddir)/%,doxygen-build/%,$(CONFIGURED_OCAML_IMPLEMENTATION_FILES))

user-configured-ocaml-interface.latex-dir: \
user-language-interface.doxyconf \
$(USER_CONFIGURED_OCAML_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_OCAML_OPTION) $(SED_OCAML_PDF_HEADER_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-configured-ocaml-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_OCAML_OPTION) $(SED_USER_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_OCAML_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-configured-ocaml-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' \
	    >> Doxyfile.user-configured-ocaml-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-configured-ocaml-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(OCAMLDOC) $(OCAMLDOC_LATEX_OPTIONS) -o $@/ocamldoc.tex \
		../interfaces/OCaml/ppl_ocaml.mli || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

devref-configured-ocaml-interface.latex-dir: \
devref-language-interface.doxyconf \
$(DEVREF_CONFIGURED_OCAML_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_OCAML_OPTION) $(SED_OCAML_PDF_HEADER_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-configured-ocaml-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_OCAML_OPTION) $(SED_DEVREF_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_OCAML_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-configured-ocaml-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' \
	    >> Doxyfile.devref-configured-ocaml-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-configured-ocaml-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(OCAMLDOC) $(OCAMLDOC_LATEX_OPTIONS) -o $@/ocamldoc.tex \
		../interfaces/OCaml/ppl_ocaml.mli || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

ppl-user-configured-ocaml-interface-@VERSION@.pdf: \
user-configured-ocaml-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C user-configured-ocaml-interface.latex-dir \
	    refman.pdf \
	    && cp -f user-configured-ocaml-interface.latex-dir/refman.pdf $@

ppl-devref-configured-ocaml-interface-@VERSION@.pdf: \
devref-configured-ocaml-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C devref-configured-ocaml-interface.latex-dir \
	    refman.pdf \
	    && cp -f devref-configured-ocaml-interface.latex-dir/refman.pdf $@

ppl-user-configured-ocaml-interface-@VERSION@-html: \
user-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(USER_CONFIGURED_OCAML_INTERFACE_STUFF)) $(USER_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_OCAML_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-configured-ocaml-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_OCAML_OPTION) $(SED_USER_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_OCAML_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-configured-ocaml-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-configured-ocaml-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)mkdir $@/ocamldoc || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(OCAMLDOC) $(OCAMLDOC_HTML_OPTIONS) -d $@/ocamldoc \
		../interfaces/OCaml/ppl_ocaml.mli || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

ppl-devref-configured-ocaml-interface-@VERSION@-html: \
devref-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(DEVREF_CONFIGURED_OCAML_INTERFACE_STUFF)) $(DEVREF_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_OCAML_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-configured-ocaml-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_OCAML_OPTION) $(SED_DEVREF_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_OCAML_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-configured-ocaml-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-configured-ocaml-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)mkdir $@/ocamldoc || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(OCAMLDOC) $(OCAMLDOC_HTML_OPTIONS) -d $@/ocamldoc \
		../interfaces/OCaml/ppl_ocaml.mli || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

endif BUILD_OCAML_INTERFACE

# Configuration-Dependent Java Language Interface Targets
if BUILD_JAVA_INTERFACE

# Generate selected Java declarations and JNI sources once per update,
# without compiling Java classes or the native library. Track the owning
# generators so explicit documentation builds cannot read stale inputs.
configured_java_inputs = \
$(CONFIGURED_JAVA_FILES) \
$(CONFIGURED_JAVA_IMPLEMENTATION_FILES) \
$(top_builddir)/interfaces/Java/parma_polyhedra_library/source_generation.stamp \
$(top_builddir)/interfaces/Java/jni/ppl_java_implementation_domains.cc.stamp

configured_java_generator_inputs = \
$(wildcard $(srcdir)/../interfaces/Java/parma_polyhedra_library/ppl_interface_generator_java_*.m4) \
$(wildcard $(srcdir)/../interfaces/Java/jni/ppl_interface_generator_java_*.m4) \
$(srcdir)/../interfaces/Java/ppl_interface_generator_java_procedure_generators.m4 \
$(wildcard $(srcdir)/../interfaces/ppl_interface_generator_common*.m4) \
$(srcdir)/../interfaces/ppl_interface_generator_copyright \
$(top_builddir)/interfaces/Java/parma_polyhedra_library/Makefile \
$(top_builddir)/interfaces/Java/jni/Makefile \
$(top_builddir)/interfaces/ppl_interface_instantiations.m4

# Recover a missing generated member through the shared generation stamp.
configured_java_missing_inputs = $(filter-out $(wildcard $(configured_java_inputs)),$(configured_java_inputs))
.PHONY: $(if $(configured_java_missing_inputs),configured-java-inputs.stamp)

configured-java-inputs.stamp: $(configured_java_generator_inputs)
	$(AM_V_GEN)if test -n "$(configured_java_missing_inputs)"; then \
	  rm -f $(top_builddir)/interfaces/Java/parma_polyhedra_library/source_generation.stamp \
	    $(top_builddir)/interfaces/Java/jni/ppl_java_implementation_domains.cc.stamp; \
	fi
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces/Java/parma_polyhedra_library source_generation.stamp
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces/Java/jni ppl_java_implementation_domains.cc.stamp
	$(AM_V_at)touch $@

$(configured_java_inputs): | configured-java-inputs.stamp

# The configured developer reference has large JNI relation lists. Give
# its TeX subprocess overridable extra memory without changing other PDFs
# or any machine-wide TeX configuration.
PPL_JAVA_DEVREF_EXTRA_MEM_TOP ?= 20000000
PPL_JAVA_DEVREF_EXTRA_MEM_BOT ?= 20000000
CONFIGURED_JAVA_DEVREF_TEX_ENV = $(TEX_ENV) \
extra_mem_top=$(PPL_JAVA_DEVREF_EXTRA_MEM_TOP) \
extra_mem_bot=$(PPL_JAVA_DEVREF_EXTRA_MEM_BOT)

SED_CONFIGURED_JAVA_OPTION = $(SED_JAVA_NAMESPACE_OPTION) \
  -e 's/<PPL_SED_CONFIGURED_MANUAL>/PPL_DOXYGEN_CONFIGURED_MANUAL/' \
  -e 's/<PPL_SED_LANGUAGE_NAME>/Configured Java/' \
  -e 's/<PPL_SED_INTERFACE_NAME>/configured-java-interface/' \
  -e 's/<PPL_SED_USEPACKAGE_OCAMLDOC>//'

SED_CONFIGURED_JAVA_INPUT_USER = \
$(SED_JAVA_INPUT_USER) \
$(patsubst $(top_builddir)/%,doxygen-build/%,$(CONFIGURED_JAVA_FILES))

SED_CONFIGURED_JAVA_INPUT_DEVREF = \
$(SED_JAVA_INPUT_DEVREF) \
$(patsubst $(top_builddir)/%,doxygen-build/%,$(CONFIGURED_JAVA_FILES)) \
$(patsubst $(top_builddir)/%,doxygen-build/%,$(CONFIGURED_JAVA_IMPLEMENTATION_FILES))

# NOTE: as an exception to the common policy,
# for the user-configured-java case we override the setting
# for Doxygen configuration variables HIDE_UNDOC_MEMBERS (set to NO)
# and EXCLUDE (set to Fake_Class_for_Doxygen.java)

user-configured-java-interface.latex-dir: \
user-language-interface.doxyconf \
$(USER_CONFIGURED_JAVA_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_JAVA_OPTION) $(SED_JAVA_PDF_HEADER_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-configured-java-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_JAVA_OPTION) $(SED_USER_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_JAVA_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-configured-java-interface-latex
	$(AM_V_at)echo "HIDE_UNDOC_MEMBERS = NO" \
	    >> Doxyfile.user-configured-java-interface-latex
	$(AM_V_at)echo "EXCLUDE_PATTERNS = */Fake_Class_for_Doxygen*" \
	    >> Doxyfile.user-configured-java-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' 'CASE_SENSE_NAMES = NO' \
	    >> Doxyfile.user-configured-java-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-configured-java-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

devref-configured-java-interface.latex-dir: \
devref-language-interface.doxyconf \
$(DEVREF_CONFIGURED_JAVA_INTERFACE_STUFF)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_JAVA_OPTION) $(SED_JAVA_PDF_HEADER_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-configured-java-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_JAVA_OPTION) $(SED_DEVREF_LATEX_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_JAVA_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-configured-java-interface-latex
	$(AM_V_at)echo "EXCLUDE_PATTERNS = */Fake_Class_for_Doxygen*" \
	    >> Doxyfile.devref-configured-java-interface-latex
	$(AM_V_at)printf '%s\n' 'GENERATE_REQUIREMENTS = YES' 'REQ_TRACEABILITY_INFO = NO' \
	    'ALWAYS_DETAILED_SEC = YES' 'MARKDOWN_SUPPORT = YES' 'CASE_SENSE_NAMES = NO' \
	    >> Doxyfile.devref-configured-java-interface-latex
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-configured-java-interface-latex || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(LATEX_MANUAL) "$@" || { rm -rf "$@"; exit 1; }

ppl-user-configured-java-interface-@VERSION@.pdf: \
user-configured-java-interface.latex-dir
	$(AM_V_GEN)$(TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C user-configured-java-interface.latex-dir \
	    refman.pdf \
	    && cp -f user-configured-java-interface.latex-dir/refman.pdf $@

ppl-devref-configured-java-interface-@VERSION@.pdf: \
devref-configured-java-interface.latex-dir
	$(AM_V_GEN)$(CONFIGURED_JAVA_DEVREF_TEX_ENV) $(MAKE) $(ppl_latex_makeflags) -C devref-configured-java-interface.latex-dir \
	    refman.pdf \
	    && cp -f devref-configured-java-interface.latex-dir/refman.pdf $@

ppl-user-configured-java-interface-@VERSION@-html: \
user-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(USER_CONFIGURED_JAVA_INTERFACE_STUFF)) $(USER_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_JAVA_OPTION) \
	    $(srcdir)/user-language-interface.tex \
	    > user-configured-java-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_JAVA_OPTION) $(SED_USER_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_JAVA_INPUT_USER)"'|' \
	    user-language-interface.doxyconf \
	    > Doxyfile.user-configured-java-interface-html
	$(AM_V_at)echo "HIDE_UNDOC_MEMBERS = NO" \
	    >> Doxyfile.user-configured-java-interface-html
	$(AM_V_at)echo "EXCLUDE_PATTERNS = */Fake_Class_for_Doxygen*" \
	    >> Doxyfile.user-configured-java-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.user-configured-java-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

ppl-devref-configured-java-interface-@VERSION@-html: \
devref-language-interface.doxyconf \
$(filter-out $(pdf_manual_headers),$(DEVREF_CONFIGURED_JAVA_INTERFACE_STUFF)) $(DEVREF_CORE_HTML_DIR)
	$(AM_V_GEN)rm -rf $@
	$(AM_V_at)$(SED) $(SED_CONFIGURED_JAVA_OPTION) \
	    $(srcdir)/devref-language-interface.tex \
	    > devref-configured-java-interface.tex
	$(AM_V_at)$(SED) $(SED_CONFIGURED_JAVA_OPTION) $(SED_DEVREF_HTML_OPTION) \
	    -e 's|<PPL_SED_INPUT>|'"$(SED_CONFIGURED_JAVA_INPUT_DEVREF)"'|' \
	    devref-language-interface.doxyconf \
	    > Doxyfile.devref-configured-java-interface-html
	$(AM_V_at)echo "EXCLUDE_PATTERNS = */Fake_Class_for_Doxygen*" \
	    >> Doxyfile.devref-configured-java-interface-html
	$(AM_V_at)$(TEX_ENV) $(RUN_DOXYGEN) Doxyfile.devref-configured-java-interface-html || { rm -rf "$@"; exit 1; }
	$(AM_V_at)$(HTML_NAVIGATION) "$@" || { rm -rf "$@"; exit 1; }

endif BUILD_JAVA_INTERFACE

############################################################################

# During regeneration, archives and manuals importing their tag files must
# share the same render target in the parent make graph. Keep these build-only
# dependencies disabled when using prebuilt documentation without its tools.
if BUILD_DOCUMENTATION
# Extracting a prebuilt HTML archive restores the directory without the
# sibling tag file. Regenerate that shared producer before any archive or
# importing manual consumes it. Valid directory/tag pairs remain cached.
missing_core_html_tag_dirs = \
$(if $(wildcard $(USER_CORE_HTML_DIR).tag),,$(USER_CORE_HTML_DIR)) \
$(if $(wildcard $(DEVREF_CORE_HTML_DIR).tag),,$(DEVREF_CORE_HTML_DIR))
.PHONY: $(missing_core_html_tag_dirs)

core_html_render_dependency = $(USER_CORE_HTML_DIR)
c_html_render_dependency = $(USER_C_INTERFACE_HTML_DIR)
prolog_html_render_dependency = $(USER_PROLOG_INTERFACE_HTML_DIR)
ocaml_html_render_dependency = $(USER_OCAML_INTERFACE_HTML_DIR)
java_html_render_dependency = $(USER_JAVA_INTERFACE_HTML_DIR)
endif BUILD_DOCUMENTATION

# Distributed archives retain source-only prerequisites when using prebuilt
# documentation. Regeneration also uses the render dependencies above, so a
# recursive archive build cannot race another consumer of the same HTML tree.

manual_source_inputs = $(addprefix $(srcdir)/,$(filter-out $(pdf_manual_headers) ../src/ppl.hh,$(1)))
manual_registry_sources = $(requirement_registry_inputs) $(srcdir)/requirements_to_doxygen.pl \
$(srcdir)/run_doxygen.sh $(srcdir)/fix_html_navigation.pl $(srcdir)/Makefile.am $(top_srcdir)/configure.ac

$(USER_CORE_HTML_MANUAL): $(core_html_render_dependency) $(srcdir)/user.doxyconf-html.in \
$(call manual_source_inputs,$(USER_CORE_STUFF)) $(wildcard $(PPL_SOURCE_FILES)) \
$(srcdir)/../src/Makefile.am $(manual_registry_sources) $(srcdir)/make_archive.sh
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) $(USER_CORE_HTML_DIR)
	$(AM_V_at)$(ppl_shell) $(srcdir)/make_archive.sh "$(DOC_TAR)" "$(USER_CORE_HTML_DIR)" "$@"

$(USER_C_INTERFACE_HTML_MANUAL): $(c_html_render_dependency) $(USER_CORE_HTML_MANUAL) \
$(srcdir)/user-language-interface.doxyconf.in $(call manual_source_inputs,$(USER_C_INTERFACE_STUFF)) \
$(manual_registry_sources) $(srcdir)/interfaces_html.sed $(srcdir)/make_archive.sh
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) $(USER_C_INTERFACE_HTML_DIR)
	$(AM_V_at)$(ppl_shell) $(srcdir)/make_archive.sh "$(DOC_TAR)" "$(USER_C_INTERFACE_HTML_DIR)" "$@"

$(USER_PROLOG_INTERFACE_HTML_MANUAL): $(prolog_html_render_dependency) $(USER_CORE_HTML_MANUAL) \
$(srcdir)/user-language-interface.doxyconf.in $(call manual_source_inputs,$(USER_PROLOG_INTERFACE_STUFF)) \
$(manual_registry_sources) $(srcdir)/interfaces_html.sed $(srcdir)/make_archive.sh
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) $(USER_PROLOG_INTERFACE_HTML_DIR)
	$(AM_V_at)$(ppl_shell) $(srcdir)/make_archive.sh "$(DOC_TAR)" "$(USER_PROLOG_INTERFACE_HTML_DIR)" "$@"

$(USER_OCAML_INTERFACE_HTML_MANUAL): $(ocaml_html_render_dependency) $(USER_CORE_HTML_MANUAL) \
$(srcdir)/user-language-interface.doxyconf.in $(call manual_source_inputs,$(USER_OCAML_INTERFACE_STUFF)) \
$(manual_registry_sources) $(srcdir)/interfaces_html.sed $(srcdir)/make_archive.sh
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) $(USER_OCAML_INTERFACE_HTML_DIR)
	$(AM_V_at)$(ppl_shell) $(srcdir)/make_archive.sh "$(DOC_TAR)" "$(USER_OCAML_INTERFACE_HTML_DIR)" "$@"

$(USER_JAVA_INTERFACE_HTML_MANUAL): $(java_html_render_dependency) $(USER_CORE_HTML_MANUAL) \
$(srcdir)/user-language-interface.doxyconf.in $(call manual_source_inputs,$(USER_JAVA_INTERFACE_STUFF)) \
$(manual_registry_sources) $(srcdir)/interfaces_html.sed $(srcdir)/make_archive.sh
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) $(USER_JAVA_INTERFACE_HTML_DIR)
	$(AM_V_at)$(ppl_shell) $(srcdir)/make_archive.sh "$(DOC_TAR)" "$(USER_JAVA_INTERFACE_HTML_DIR)" "$@"

############################################################################

%.tar.gz: % $(srcdir)/make_archive.sh
	$(AM_V_GEN)$(ppl_shell) $(srcdir)/make_archive.sh "$(DOC_TAR)" "$<" "$@"

%.tar: % $(srcdir)/make_archive.sh
	$(AM_V_GEN)$(ppl_shell) $(srcdir)/make_archive.sh "$(DOC_TAR)" "$<" "$@"

SUFFIXES = .ps .ps.gz

.ps.ps.gz:
	$(AM_V_GEN)gzip -n --best --force "$<"

%.pdf: %.tex
	$(AM_V_GEN)$(TEX_ENV) pdflatex $<

%.ps:	%.pdf
	$(AM_V_GEN)pdftops $< $@

EXTRA_DIST= \
$(BIBLIOGRAPHIES) \
$(DIST_DOCS) \
$(DOX_FILES) \
README.doc.md \
check_reproducible.sh \
check_reproducible_pdf.sh \
check_reproducible_html.sh \
check_parallel_html_archive.sh \
check_html_navigation.sh \
check_documentation_source.sh \
check_prolog_generic_ranking.sh \
publish_documentation_source.pl \
check_doxygen_version.sh \
check_manual_failures.sh \
check_latex_manual.sh \
fix_latex_manual.pl \
check_install_manuals.sh \
run_doxygen.sh \
requirements_to_doxygen.pl \
fix_html_navigation.pl \
make_archive.sh \
bugseng_logo.pdf \
devref-language-interface.tex \
devref.tex \
fdl.tex \
agpl.tex \
gpl.tex \
interfaces_html.sed \
interfaces_latex.sed \
c-interface-namespaces.dox \
java-interface-namespaces.dox \
ocaml-interface-namespaces.dox \
prolog-interface-namespaces.dox \
ppl.sty \
ppl-manual.sty \
ppl_logo.pdf \
ppl_logo_no_ppl.pdf \
user-language-interface.tex \
user.tex

GENERATED_LATEX_HEADER_FILES = \
devref-configured-c-interface.tex \
devref-configured-java-interface.tex \
devref-configured-ocaml-interface.tex \
devref-configured-prolog-interface.tex \
devref-c-interface.tex \
devref-java-interface.tex \
devref-ocaml-interface.tex \
devref-prolog-interface.tex \
user-configured-c-interface.tex \
user-configured-java-interface.tex \
user-configured-ocaml-interface.tex \
user-configured-prolog-interface.tex \
user-c-interface.tex \
user-java-interface.tex \
user-ocaml-interface.tex \
user-prolog-interface.tex

mostlyclean-local:
	$(AM_V_at)rm -f doxygen-source doxygen-build .ppl-doxygen.lock
	$(AM_V_at)rm -rf $(HTML_DIRS) $(LATEX_DIRS) $(NONDIST_MANUALS) *.aux *.log
	$(AM_V_at)rm -rf $(GENERATED_LATEX_HEADER_FILES) Doxyfile.*

# A VPATH build can regenerate distributed manuals.  Remove its copies even
# when the corresponding optional interface is disabled, but preserve the
# distributed originals when cleaning an in-source build.
distclean-local:
	$(AM_V_GEN)if test "$(abs_srcdir)" != "$(abs_builddir)"; then \
	  rm -f ppl-*-@VERSION@-html.tar.gz \
	    ppl-*-@VERSION@.pdf ppl-*-@VERSION@.ps.gz; \
	fi

CLEANFILES = \
configured-c-inputs.stamp \
configured-prolog-inputs.stamp \
configured-ocaml-inputs.stamp \
configured-java-inputs.stamp \
C_interface.dox.h \
requirements.dox requirements.dox.*.tmp \
$(USER_CORE_HTML_DIR).tag \
$(DEVREF_CORE_HTML_DIR).tag

../ppl-config.h: ../config.h $(srcdir)/../ppl_config.sed
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C .. ppl-config.h

../utils/build_header.pl: $(srcdir)/../utils/build_header.pl.in
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C ../utils build_header.pl

# Let the src Makefile check the complete set of public-header inputs.
# An up-to-date header keeps its timestamp, so cached manuals remain valid.
.PHONY: check-ppl-header
../src/ppl.hh: check-ppl-header ../ppl-config.h ../utils/build_header.pl
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C ../src ppl.hh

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

include $(top_srcdir)/tests/test_driver.am
AM_TESTS_ENVIRONMENT += PPL_TEST_MAKE="$(MAKE)"; export PPL_TEST_MAKE;

JAVAROOT = .

TEST_EXTENSIONS = .sh

interface_generator_files = \
ppl_interface_generator_java_test_java.m4 \
ppl_interface_generator_java_test_java_code.m4

interface_generator_dependencies = \
$(interface_generator_files) \
$(top_builddir)/interfaces/ppl_interface_instantiations.m4 \
../../ppl_interface_generator_common.m4 \
../../ppl_interface_generator_common_dat.m4 \
../../ppl_interface_generator_copyright \
../../ppl_interface_generator_common_procedure_generators.m4 \
../ppl_interface_generator_java_procedure_generators.m4 \
ppl_java_tests_common

# Even if the Java sources are not really needed, they are built by m4,
# we need to include them to invoke the Automake Java build system.
EXTRA_DIST = \
$(interface_generator_files) \
check_jni_utf_chars.sh check_native_publication.sh \
check_test_schemas.sh \
Test_Executor.java \
Termination_test1.java \
Linear_Expression_test1.java \
PIP_Lifetime_test1.java \
Powerset_Lifetime_test1.java \
PPL_Test_Reflection.java \
Reflection_Overloads_test1.java \
Native_Handle_test1.java \
JNI_UTF_Chars_test1.java \
Native_Publication_test1.java \
C_Polyhedron_test1.java \
NNC_Polyhedron_test1.java \
MIP_Problem_test1.java \
PIP_Problem_test1.java \
Parma_Polyhedra_Library_test1.java \
Parma_Polyhedra_Library_test2.java \
PPL_Test.java \
ppl_java_tests_common \
Custom_Variable_Stringifier.java \
Variable_Output_test1.java \
Variable_Output_thread_safe1.java \
Null_Arguments_test1.java

if ENABLE_SHARED

AM_CPPFLAGS = @JNIFLAGS@ -I$(srcdir)/../jni

check_PROGRAMS = unsignedlimits1 jni_rounding1
TESTS = unsignedlimits1 jni_rounding1 check_jni_utf_chars.sh check_native_publication.sh
SH_LOG_COMPILER = $(SHELL)
SH_LOG_DRIVER = $(LOG_DRIVER)
# Keep class and native-module prerequisites visible to the parent make,
# including direct check-TESTS and parallel test-log requests.
check_jni_utf_chars.log: libjni_utf_chars_test.la classcheck.stamp
check_native_publication.log: libjni_native_publication_test.la classcheck.stamp
unsignedlimits1_SOURCES = unsignedlimits1.cc
jni_rounding1_SOURCES = jni_rounding1.cc
jni_rounding1_CPPFLAGS = $(AM_CPPFLAGS) \
-I$(top_builddir)/src -I$(top_srcdir)/src -I$(top_srcdir)/interfaces @extra_includes@
jni_rounding1_LDADD = $(top_builddir)/src/libppl.la @extra_libraries@

check_JAVA = \
ppl_java_generated_tests.java \
Test_Executor.java \
Termination_test1.java \
Linear_Expression_test1.java \
PIP_Lifetime_test1.java \
Powerset_Lifetime_test1.java \
PPL_Test_Reflection.java \
Reflection_Overloads_test1.java \
Native_Handle_test1.java \
JNI_UTF_Chars_test1.java \
Native_Publication_test1.java \
Parma_Polyhedra_Library_test1.java \
Custom_Variable_Stringifier.java \
Variable_Output_thread_safe1.java \
PPL_Test.java

CLASSPATH = ../ppl_java.jar:.
JAVACFLAGS = -classpath $(CLASSPATH)

PPL_DLOPEN = -dlopen ../../../src/libppl.la

# Java-only Makefiles do not receive Automake's Libtool verbosity variable.
ppl_java_v_lt = $(ppl_java_v_lt_$(V))
ppl_java_v_lt_ = $(ppl_java_v_lt_$(AM_DEFAULT_VERBOSITY))
ppl_java_v_lt_0 = --silent
ppl_java_v_lt_1 =

# On Darwin, /usr/bin/env strips inherited DYLD_* variables. Restore the
# uninstalled PPL search path explicitly when env adds a preload assignment.
# Otherwise the helper is loaded before PPL has been installed by distcheck.
if HOST_OS_DARWIN
java_test_loader_environment = \
DYLD_LIBRARY_PATH="$(abs_top_builddir)/src/.libs$${DYLD_LIBRARY_PATH:+:$$DYLD_LIBRARY_PATH}"
endif HOST_OS_DARWIN

java_test_launcher = \
$(LIBTOOL) $(ppl_java_v_lt) --mode=execute $(PPL_DLOPEN)

java_test_command = \
$(JAVA) -classpath .:../ppl_java.jar \
	-Dppl.thread_safe=$(java_test_thread_safe) \
	-Dppl.checked_coefficients=$(wrap_test_checked_coefficients) \
	-Djava.library.path=../jni/.libs

java_test_environment = $(java_test_launcher) $(java_test_command)

# Keep overflow expectations tied to the configured policy. Native profiles
# must not execute wrapping fixtures whose intermediates exceed their range.
if USE_CHECKED_INTEGERS
wrap_test_checked_coefficients = true
else
wrap_test_checked_coefficients = false
endif

ppl_java_generated_tests.java: $(interface_generator_dependencies) Makefile
	$(AM_V_GEN)$(M4) --prefix-builtin \
		-Dm4_test_checked_coefficients=$(wrap_test_checked_coefficients) -I../.. \
		-I$(srcdir) -I$(srcdir)/.. -I$(srcdir)/../.. \
		$(srcdir)/ppl_interface_generator_java_test_java.m4 \
			> $@

if THREAD_SAFE

java_test_thread_safe = true

check_thread_safety:
	$(AM_V_at)$(java_test_environment) Variable_Output_thread_safe1

else !THREAD_SAFE

java_test_thread_safe = false

check_thread_safety:

endif !THREAD_SAFE

check_LTLIBRARIES = libjni_utf_chars_test.la libjni_native_publication_test.la
libjni_utf_chars_test_la_SOURCES = jni_utf_chars_test.cc
libjni_utf_chars_test_la_CPPFLAGS = $(AM_CPPFLAGS) \
-I$(top_builddir)/src -I$(top_srcdir)/src @extra_includes@
libjni_utf_chars_test_la_LIBADD = $(top_builddir)/src/libppl.la @extra_libraries@
libjni_utf_chars_test_la_LDFLAGS = -avoid-version -rpath $(abs_builddir)
if HOST_OS_DARWIN
libjni_utf_chars_test_la_LDFLAGS += -shrext .jnilib
endif HOST_OS_DARWIN
if HOST_OS_MINGW
libjni_utf_chars_test_la_CPPFLAGS += -D_JNI_IMPLEMENTATION_
libjni_utf_chars_test_la_LDFLAGS += -no-undefined -Wl,--kill-at
endif HOST_OS_MINGW

check-jni-utf-chars: libjni_utf_chars_test.la classcheck.stamp
	$(AM_V_at)jni_test_dlname=`$(SED) -n "s/^dlname='\(.*\)'/\1/p" libjni_utf_chars_test.la`; \
	  jni_test_library="$(abs_builddir)/.libs/$$jni_test_dlname"; \
	  jni_test_inject=false; jni_test_preload=; \
	  case '@host_os@:@PPL_CXX_NEW_INTERPOSITION_RESULT@' in \
	    darwin*:yes) jni_test_preload="DYLD_INSERT_LIBRARIES=$$jni_test_library"; jni_test_inject=true ;; \
	    linux*:yes) jni_test_preload="LD_PRELOAD=$$jni_test_library"; jni_test_inject=true ;; \
	  esac; \
	  $(java_test_launcher) env $(java_test_loader_environment) \
	    $${jni_test_preload:+"$$jni_test_preload"} $(java_test_command) \
	    "-Dppl.jni_utf_test_library=$$jni_test_library" \
	    "-Dppl.inject_cpp_allocations=$$jni_test_inject" JNI_UTF_Chars_test1

libjni_native_publication_test_la_SOURCES = jni_native_publication_test.cc
libjni_native_publication_test_la_CPPFLAGS = $(AM_CPPFLAGS) \
-I$(top_builddir)/src -I$(top_srcdir)/src @extra_includes@
libjni_native_publication_test_la_LIBADD = $(top_builddir)/src/libppl.la @extra_libraries@
libjni_native_publication_test_la_LDFLAGS = -avoid-version -rpath $(abs_builddir)
if HOST_OS_DARWIN
libjni_native_publication_test_la_LDFLAGS += -shrext .jnilib
endif HOST_OS_DARWIN
if HOST_OS_MINGW
libjni_native_publication_test_la_CPPFLAGS += -D_JNI_IMPLEMENTATION_
libjni_native_publication_test_la_LDFLAGS += -no-undefined -Wl,--kill-at
endif HOST_OS_MINGW

check-native-publication: libjni_native_publication_test.la classcheck.stamp
	$(AM_V_at)jni_test_dlname=`$(SED) -n "s/^dlname='\(.*\)'/\1/p" libjni_native_publication_test.la`; \
	  jni_test_library="$(abs_builddir)/.libs/$$jni_test_dlname"; \
	  jni_test_inject=false; jni_test_preload=; \
	  case '@host_os@:@PPL_CXX_NEW_INTERPOSITION_RESULT@' in \
	    darwin*:yes) jni_test_preload="DYLD_INSERT_LIBRARIES=$$jni_test_library"; jni_test_inject=true ;; \
	    linux*:yes) jni_test_preload="LD_PRELOAD=$$jni_test_library"; jni_test_inject=true ;; \
	  esac; \
	  $(java_test_launcher) env $(java_test_loader_environment) \
	    $${jni_test_preload:+"$$jni_test_preload"} $(java_test_command) \
	    "-Dppl.native_publication_test_library=$$jni_test_library" \
	    "-Dppl.inject_cpp_allocations=$$jni_test_inject" Native_Publication_test1

check-local: ppl_java_generated_tests.java check_thread_safety check-test-schemas-local
	$(AM_V_at)$(java_test_environment) ppl_java_generated_tests
	$(AM_V_at)$(java_test_environment) Termination_test1
	$(AM_V_at)$(java_test_environment) Linear_Expression_test1
	$(AM_V_at)$(java_test_environment) PIP_Lifetime_test1
	$(AM_V_at)$(java_test_environment) Reflection_Overloads_test1
	$(AM_V_at)$(java_test_environment) Powerset_Lifetime_test1
	$(AM_V_at)$(java_test_environment) Native_Handle_test1
	$(AM_V_at)$(java_test_environment) Parma_Polyhedra_Library_test1
	$(AM_V_at)case " @required_instantiations_java_sources@ " in \
	*" Polyhedron.java "*) \
	  $(JAVAC) $(JAVACFLAGS) -d . \
	    $(srcdir)/C_Polyhedron_test1.java \
	    $(srcdir)/NNC_Polyhedron_test1.java \
	    $(srcdir)/MIP_Problem_test1.java \
	    $(srcdir)/PIP_Problem_test1.java \
	    $(srcdir)/Variable_Output_test1.java \
	    $(srcdir)/Parma_Polyhedra_Library_test2.java \
	    $(srcdir)/Null_Arguments_test1.java \
	  && $(java_test_environment) C_Polyhedron_test1 \
	  && $(java_test_environment) NNC_Polyhedron_test1 \
	  && $(java_test_environment) MIP_Problem_test1 \
	  && $(java_test_environment) PIP_Problem_test1 \
	  && $(java_test_environment) Variable_Output_test1 \
	  && $(java_test_environment) Parma_Polyhedra_Library_test2 \
	  && $(java_test_environment) Null_Arguments_test1 ;; \
	esac

CLEANFILES = \
ppl_java_generated_tests.java

endif ENABLE_SHARED

$(top_builddir)/interfaces/ppl_interface_instantiations.m4:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces ppl_interface_instantiations.m4

.PHONY: check-test-schemas-local check-jni-utf-chars check-native-publication
check-test-schemas-local:
	$(AM_V_at)$(ppl_shell) "$(srcdir)/check_test_schemas.sh" "$(srcdir)/ppl_interface_generator_java_test_java_code.m4" \
	  "$(top_srcdir)/interfaces/ppl_interface_generator_common_procedure_generators.m4" \
	  "$(srcdir)/../ppl_interface_generator_java_procedure_generators.m4"

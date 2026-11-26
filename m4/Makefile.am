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

# M4 macro files to be used by the client applications with Autoconf.
include $(top_srcdir)/tests/configured_tools.am

m4datadir = $(datadir)/aclocal
m4data_DATA = \
ppl.m4 \
ppl_c.m4

# M4 macro files for internal use.
m4macros = \
ac_check_ciao.m4 \
ac_check_c18.m4 \
ac_check_cxx20.m4 \
ac_check_fpu_control.m4 \
ac_check_gmp.m4 \
ac_check_gnu_prolog.m4 \
ac_check_jni.m4 \
ac_check_sicstus_prolog.m4 \
ac_check_strictdoc.m4 \
ac_check_swi_prolog.m4 \
ac_check_xsb_prolog.m4 \
ac_clang_warning_workarounds.m4 \
ac_cxx_attribute_weak.m4 \
ac_cxx_double_binary_format.m4 \
ac_cxx_zero_length_arrays.m4 \
ac_cxx_float_binary_format.m4 \
ac_cxx_ieee_inexact_flag.m4 \
ac_cxx_limit_memory.m4 \
ac_cxx_long_double_binary_format.m4 \
ac_cxx_plain_char_is_signed.m4 \
ac_cxx_proper_long_double.m4 \
ac_mcdc_coverage.m4 \
ac_prog_jar.m4 \
ac_prog_java.m4 \
ac_prog_javac.m4 \
ac_text_md5sum.m4 \
ac_use_libtool.m4 \
libtool.m4 \
ltoptions.m4 \
ltsugar.m4 \
ltversion.m4 \
lt~obsolete.m4

m4macros += ppl_cxx_runtime.m4 \
ppl_cxx_test_capabilities.m4 \
ppl_distcheck.m4

EXTRA_DIST = $(m4macros) $(m4data_DATA) \
check_java_tools.sh check_java_tool_wrappers.sh check_gmp_include.sh check_gmp_runtime.sh \
check_ppl_fallbacks.sh check_ppl_version.sh check_ppl_config_path.sh \
check_ppl_prefix_flags.sh

EXTRA_DIST += check_distcheck_configure.sh

TESTS = check_gmp_include.sh check_gmp_runtime.sh check_java_tool_wrappers.sh \
check_ppl_fallbacks.sh check_ppl_version.sh check_ppl_config_path.sh \
check_ppl_prefix_flags.sh check_distcheck_configure.sh
TEST_EXTENSIONS = .sh
SH_LOG_COMPILER = $(SHELL)
TESTS_ENVIRONMENT = MAKE="$(MAKE)" srcdir="$(srcdir)" SED="$(SED)" GREP="$(GREP)" \
  CC="$(CC)" CXX="$(CXX)" CPPFLAGS="$(CPPFLAGS)" \
  CFLAGS="$(CFLAGS)" CXXFLAGS="$(CXXFLAGS)" LDFLAGS="$(LDFLAGS)" \
  LIBS="$(LIBS)" GMP_TEST_CPPFLAGS="$(extra_includes)" \
  GMP_TEST_LIBS="$(extra_libraries)" \
  GMP_TEST_LIBTOOL="$(abs_top_builddir)/libtool" PYTHON3="$(PYTHON3)"

if BUILD_JAVA_INTERFACE
TESTS += check_java_tools.sh
TESTS_ENVIRONMENT += JAVA="$(JAVA)" JAVAC="$(JAVAC)"
endif BUILD_JAVA_INTERFACE

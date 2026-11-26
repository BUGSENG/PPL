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

TEST_EXTENSIONS = .sh
SH_LOG_COMPILER = $(SHELL)
SH_LOG_DRIVER = $(LOG_DRIVER)

SUBDIRS = examples

AM_CPPFLAGS = \
-I$(top_builddir) \
-I$(top_builddir)/src \
-I$(top_srcdir)/utils \
@extra_includes@

bin_PROGRAMS = ppl_lcdd

check_PROGRAMS =
TESTS = check_named_output.sh check_stdin_output.sh

if THREAD_SAFE

PPL_LCDD_MODE = directory

check_PROGRAMS += outputnamespec1
TESTS += outputnamespec1
outputnamespec1_SOURCES = outputnamespec1.cc
outputnamespec1_LDADD = $(ppl_lcdd_LDADD)

PPL_LCDD_MULTITHREADED_SOURCES = \
Thread_Pool_defs.hh \
Thread_Pool_templates.hh

else !THREAD_SAFE

PPL_LCDD_MODE = file

PPL_LCDD_MULTITHREADED_SOURCES =

endif !THREAD_SAFE

ppl_lcdd_SOURCES = \
$(PPL_LCDD_MULTITHREADED_SOURCES) \
ppl_lcdd.cc

ppl_lcdd_LDADD = \
$(top_builddir)/src/libppl.la \
$(top_builddir)/utils/libppl_utils.a \
@extra_libraries@

TESTS_ENVIRONMENT = \
PPL_LCDD="$(abs_builddir)/ppl_lcdd$(EXEEXT)" \
PPL_LCDD_POLYLIB="$(abs_builddir)/polylib_lcdd$(EXEEXT)" \
PPL_LCDD_POLKA="$(abs_builddir)/polka_lcdd$(EXEEXT)" \
PPL_LCDD_POLKA_LIMITS="$(abs_builddir)/polka_lcdd_limits$(EXEEXT)" \
PPL_LCDD_MODE="$(PPL_LCDD_MODE)" \
PPL_LCDD_SRCDIR="$(abs_srcdir)" \
PPL_LCDD_TEXT_MD5SUM="$(TEXT_MD5SUM)" \
CONFIG_SHELL="$(SHELL)"

dist_man_MANS = \
ppl_lcdd.1

noinst_PROGRAMS =

if BUILD_POLKA_LCDD

noinst_PROGRAMS += polka_lcdd
polka_lcdd_SOURCES = ppl_lcdd.cc
polka_lcdd_CPPFLAGS = $(AM_CPPFLAGS) $(POLKA_CPPFLAGS) -DUSE_POLKA
polka_lcdd_LDADD = \
$(top_builddir)/utils/libppl_utils.a \
$(POLKA_LIBS) \
@extra_libraries@

check_PROGRAMS += polka_lcdd_limits
polka_lcdd_limits_SOURCES = ppl_lcdd.cc
polka_lcdd_limits_CPPFLAGS = $(polka_lcdd_CPPFLAGS) -DPPL_POLKA_MAX_ROWS=7
polka_lcdd_limits_LDADD = $(polka_lcdd_LDADD)

TESTS += check_polka_backend.sh

endif BUILD_POLKA_LCDD


if BUILD_POLYLIB_LCDD

noinst_PROGRAMS += polylib_lcdd
polylib_lcdd_SOURCES = ppl_lcdd.cc
polylib_lcdd_CPPFLAGS = $(AM_CPPFLAGS) $(POLYLIB_CPPFLAGS) -DUSE_POLYLIB
polylib_lcdd_LDADD = \
$(top_builddir)/utils/libppl_utils.a \
$(POLYLIB_LIBS) \
@extra_libraries@

TESTS += check_polylib_backend.sh

endif BUILD_POLYLIB_LCDD

EXTRA_DIST = \
check_named_output.sh \
check_stdin_output.sh \
check_polylib_backend.sh \
check_polka_backend.sh \
check_examples.sh \
check_examples_harness.sh \
expected_mpz \
expected_mpz_a \
expected_int8 \
expected_int8_a \
expected_int16 \
expected_int16_a \
expected_int32 \
expected_int32_a \
expected_int64 \
expected_int64_a

if HAVE_MD5SUM

TESTS += check_examples_harness.sh

COEFFICIENT_MNEMONIC = @coefficient_mnemonic@

ASSERTION_TOUGH_EXAMPLES = \
ccc6.ext \
ccp6.ext \
cp6.ext \
cut32_16.ext \
cyclic16-10.ext \
reg600-5_m.ext \
cyclic17_8.ine \
in6.ine \
in7.ine \
kq20_11_m.ine \
mit31-20.ine \
sampleh8.ine \
trunc10.ine

if USE_NATIVE_INTEGERS

# Use the same successful checked-int8 subset in both assertion modes.
EXPECTED = $(abs_builddir)/native_expected
TOUGH_EXAMPLES_IF_ASSERTIONS_ENABLED = $(ASSERTION_TOUGH_EXAMPLES)

else !USE_NATIVE_INTEGERS

if ASSERTIONS_ENABLED
TOUGH_EXAMPLES_IF_ASSERTIONS_ENABLED = $(ASSERTION_TOUGH_EXAMPLES)
EXPECTED = $(abs_srcdir)/expected_$(COEFFICIENT_MNEMONIC)_a
else !ASSERTIONS_ENABLED
EXPECTED = $(abs_srcdir)/expected_$(COEFFICIENT_MNEMONIC)
endif !ASSERTIONS_ENABLED

endif !USE_NATIVE_INTEGERS

TOUGH_EXAMPLES = \
cp7.ext \
cyclic25_13.ext \
prodst62.ext \
cp6.ine \
mit.ine \
mit288-281.ine \
mit41-16.ine \
mit708-9.ine \
mit71-61.ine \
mit90-86.ine \
$(TOUGH_EXAMPLES_IF_ASSERTIONS_ENABLED)

check-local: ppl_lcdd$(EXEEXT)
	printf '%s\n' $(TOUGH_EXAMPLES) >tough_examples
if USE_NATIVE_INTEGERS
	$(AM_V_at)$(SED) '/  overflow  -$$/d' \
	  "$(srcdir)/expected_int8_a" >native_expected
	$(AM_V_at)$(SED) -n 's/  overflow  -$$//p' \
	  "$(srcdir)/expected_int8_a" >>tough_examples
endif USE_NATIVE_INTEGERS
	$(ppl_shell) "$(srcdir)/check_examples.sh" \
	  "$(abs_builddir)/ppl_lcdd$(EXEEXT)" "$(PPL_LCDD_MODE)" \
	  "$(abs_srcdir)/examples" "$(EXPECTED)" \
	  "$(abs_builddir)/obtained" "$(abs_builddir)/tough_examples" \
	  $(TEXT_MD5SUM)

MOSTLYCLEANFILES = \
native_expected \
tough_examples \
obtained

endif HAVE_MD5SUM

$(top_builddir)/utils/libppl_utils.a:
	$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/utils libppl_utils.a

$(top_builddir)/src/libppl.la:
	$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/src libppl.la

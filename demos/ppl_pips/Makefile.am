# Automake source file for the Parma Polyhedra Library.
# Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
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
# site: http://bugseng.com/products/ppl/ .

SUBDIRS = examples

if VALGRIND_TESTS_ENABLED

CHECKER = \
$(VALGRIND) --tool=memcheck -q --trace-children=yes --leak-check=yes \
--num-callers=40 --leak-resolution=high \
--suppressions=$(top_srcdir)/tests/valgrind_suppressions

else !VALGRIND_TESTS_ENABLED

CHECKER =

endif !VALGRIND_TESTS_ENABLED

AM_CPPFLAGS = \
-I$(top_builddir) \
-I$(top_builddir)/src \
-I$(top_srcdir)/utils \
@extra_includes@

bin_PROGRAMS = ppl_pips
ppl_pips_SOURCES = ppl_pips.cc
ppl_pips_CPPFLAGS = $(AM_CPPFLAGS)
ppl_pips_LDADD = \
$(top_builddir)/src/libppl.la \
$(top_builddir)/utils/libppl_utils.a

if HAVE_PPL_PIPS_ISL

ppl_pips_SOURCES += \
ppl_pips_check.hh \
ppl_pips_check.cc \
ppl_pips_reference.cc
ppl_pips_CPPFLAGS += $(ISL_CPPFLAGS) -DPPL_PIPS_HAVE_ISL
ppl_pips_LDADD += $(ISL_LIBS)

check_PROGRAMS = check_verifier_limits
check_verifier_limits_SOURCES = \
check_verifier_limits.cc \
ppl_pips_check.hh \
ppl_pips_check.cc \
ppl_pips_reference.cc
check_verifier_limits_CPPFLAGS = $(ppl_pips_CPPFLAGS)
check_verifier_limits_LDADD = $(ppl_pips_LDADD)

endif HAVE_PPL_PIPS_ISL

ppl_pips_LDADD += @extra_libraries@

TESTS = check_parser check_cpu check_semantics

if HAVE_PPL_PIPS_ISL
TESTS += check_verifier_limits
endif HAVE_PPL_PIPS_ISL

TESTS_ENVIRONMENT = \
PPL_PIPS="$(abs_builddir)/ppl_pips$(EXEEXT)" \
PPL_PIPS_SRCDIR="$(abs_srcdir)" \
PPL_PIPS_ISL="@ppl_pips_isl@" \
PPL_PIPS_TEXT_MD5SUM="$(TEXT_MD5SUM)" \
PPL_PIPS_CHECKER="$(CHECKER)" \
CONFIG_SHELL="$(SHELL)"

dist_man_MANS = \
ppl_pips.1

piplib_pips.o: $(srcdir)/ppl_pips.cc $(top_builddir)/utils/libppl_utils.a
	$(CXXCOMPILE) -c -o $@ -DUSE_PIPLIB $(srcdir)/ppl_pips.cc

piplib_pips: piplib_pips.o
	$(CXXLINK) piplib_pips.o\
	    -lpip -lgmpxx -lgmp $(top_builddir)/utils/libppl_utils.a

EXTRA_DIST = \
check_parser \
check_cpu \
check_semantics \
check_examples \
check_examples_harness \
regressions/context.pip \
regressions/context.dat \
regressions/context.expected \
regressions/check/big.pip \
regressions/check/bottom.ll \
regressions/check/bounded.ll \
regressions/check/bounded.pip \
regressions/check/context.ll \
regressions/check/context.pip \
regressions/check/empty-context.pip \
regressions/check/floor-negative-divisor.ll \
regressions/check/floor-reordered.ll \
regressions/check/floor-signed.ll \
regressions/check/floor.ll \
regressions/check/floor.pip \
regressions/check/fractional.ll \
regressions/check/identity-gap.ll \
regressions/check/identity-nonminimal.ll \
regressions/check/identity-split.ll \
regressions/check/identity.ll \
regressions/check/identity.dat \
regressions/check/identity.pip \
regressions/check/infeasible.pip \
regressions/check/lex-reversed.ll \
regressions/check/lex.ll \
regressions/check/lex.pip \
regressions/check/max-bounded.ll \
regressions/check/max-bounded.pip \
regressions/check/negative.ll \
regressions/check/void.ll \
regressions/check/zero-vars.ll \
regressions/check/zero-vars.pip \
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

TESTS += check_examples_harness

COEFFICIENT_MNEMONIC = @coefficient_mnemonic@

if ASSERTIONS_ENABLED

TOUGH_EXAMPLES_IF_ASSERTIONS_ENABLED =

EXPECTED = expected_$(COEFFICIENT_MNEMONIC)_a

else !ASSERTIONS_ENABLED

EXPECTED = expected_$(COEFFICIENT_MNEMONIC)

endif !ASSERTIONS_ENABLED

TOUGH_EXAMPLES = \
$(TOUGH_EXAMPLES_IF_ASSERTIONS_ENABLED)

check-local: ppl_pips$(EXEEXT)
	printf '%s\n' $(TOUGH_EXAMPLES) >tough_examples
	PPL_PIPS_CHECKER="$(CHECKER)" $(SHELL) "$(srcdir)/check_examples" \
	  "$(abs_builddir)/ppl_pips$(EXEEXT)" "$(abs_srcdir)/examples" \
	  "$(abs_srcdir)/$(EXPECTED)" "$(abs_builddir)/obtained" \
	  "$(abs_builddir)/tough_examples" $(TEXT_MD5SUM)

MOSTLYCLEANFILES = \
tough_examples \
obtained

endif HAVE_MD5SUM

$(top_builddir)/utils/libppl_utils.a:
	$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/utils libppl_utils.a

$(top_builddir)/src/libppl.la:
	$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/src libppl.la

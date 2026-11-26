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

check_PROGRAMS = check_output_cache
check_output_cache_SOURCES = check_output_cache.cc
check_output_cache_CPPFLAGS = $(AM_CPPFLAGS)
check_output_cache_LDADD = \
$(top_builddir)/src/libppl.la \
$(top_builddir)/utils/libppl_utils.a \
@extra_libraries@

if HAVE_PPL_PIPS_ISL

ppl_pips_SOURCES += \
ppl_pips_check.hh \
ppl_pips_check.cc \
ppl_pips_reference.cc
ppl_pips_CPPFLAGS += $(ISL_CPPFLAGS) -DPPL_PIPS_HAVE_ISL
ppl_pips_LDADD += $(ISL_LIBS)

check_PROGRAMS += check_verifier_limits
check_verifier_limits_SOURCES = \
check_verifier_limits.cc \
ppl_pips_check.hh \
ppl_pips_check.cc \
ppl_pips_reference.cc
check_verifier_limits_CPPFLAGS = $(ppl_pips_CPPFLAGS)
check_verifier_limits_LDADD = $(ppl_pips_LDADD)

endif HAVE_PPL_PIPS_ISL

ppl_pips_LDADD += @extra_libraries@

TESTS = check_parser.sh check_cpu.sh check_semantics.sh check_pips_captures.sh
TESTS += check_piplib_examples.sh
TESTS += check_output_cache

if HAVE_PPL_PIPS_ISL
TESTS += check_verifier_limits
endif HAVE_PPL_PIPS_ISL

TESTS_ENVIRONMENT = \
PPL_PIPS="$(abs_builddir)/ppl_pips$(EXEEXT)" \
PPL_PIPS_SRCDIR="$(abs_srcdir)" \
PPL_PIPS_ISL="@ppl_pips_isl@" \
PPL_PIPS_COEFFICIENT="@coefficient_mnemonic@" \
PPL_PIPS_TEXT_MD5SUM="$(TEXT_MD5SUM)" \
PPL_PIPS_CHECKER="$(CHECKER)" \
CONFIG_SHELL="$(SHELL)"

dist_man_MANS = \
ppl_pips.1

EXTRA_DIST = \
check_parser.sh \
check_cpu.sh \
check_semantics.sh \
check_pips_captures.sh \
check_examples.sh \
check_examples_harness.sh \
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
regressions/pips/README.md \
regressions/pips/provenance.json \
regressions/pips/choles-bound.dat \
regressions/pips/choles-bound.ll \
regressions/pips/choles-bound.expected \
regressions/pips/choles-infeasible.dat \
regressions/pips/choles-infeasible.ll \
regressions/pips/choles-infeasible.expected \
regressions/pips/maslov-integrality.dat \
regressions/pips/maslov-integrality.ll \
regressions/pips/maslov-integrality.expected \
regressions/pips/many-calls-signed.dat \
regressions/pips/many-calls-signed.ll \
regressions/pips/many-calls-signed.expected \
regressions/pips/test8-equalities.dat \
regressions/pips/test8-equalities.ll \
regressions/pips/test8-equalities.expected \
regressions/pips/cholwolfe-duplicate.dat \
regressions/pips/cholwolfe-duplicate.ll \
regressions/pips/cholwolfe-duplicate.expected \
regressions/pips/choles-coupled.dat \
regressions/pips/choles-coupled.ll \
regressions/pips/choles-coupled.expected \
regressions/pips/jacobi-signed3.dat \
regressions/pips/jacobi-signed3.ll \
regressions/pips/jacobi-signed3.expected \
regressions/pips/jacobi-signed4.dat \
regressions/pips/jacobi-signed4.ll \
regressions/pips/jacobi-signed4.expected \
regressions/pips/jacobi-infeasible4.dat \
regressions/pips/jacobi-infeasible4.ll \
regressions/pips/jacobi-infeasible4.expected \
regressions/pips/many-calls-infeasible.dat \
regressions/pips/many-calls-infeasible.ll \
regressions/pips/many-calls-infeasible.expected \
regressions/pips/gewpp-equalities.dat \
regressions/pips/gewpp-equalities.ll \
regressions/pips/gewpp-equalities.expected \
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

if USE_NATIVE_INTEGERS

# Reuse the successful, range-safe checked-int8 examples for every native width.
EXPECTED = $(abs_builddir)/native_expected

else !USE_NATIVE_INTEGERS

if ASSERTIONS_ENABLED
EXPECTED = $(abs_srcdir)/expected_$(COEFFICIENT_MNEMONIC)_a
else !ASSERTIONS_ENABLED
EXPECTED = $(abs_srcdir)/expected_$(COEFFICIENT_MNEMONIC)
endif !ASSERTIONS_ENABLED

endif !USE_NATIVE_INTEGERS

check-local: ppl_pips$(EXEEXT)
if USE_NATIVE_INTEGERS
	$(AM_V_at)$(SED) '/  overflow  -$$/d' \
	  "$(srcdir)/expected_int8_a" >native_expected
	$(AM_V_at)$(SED) -n 's/  overflow  -$$//p' \
	  "$(srcdir)/expected_int8_a" >tough_examples
else !USE_NATIVE_INTEGERS
	$(AM_V_at): >tough_examples
endif !USE_NATIVE_INTEGERS
	PPL_PIPS_CHECKER="$(CHECKER)" $(ppl_shell) "$(srcdir)/check_examples.sh" \
	  "$(abs_builddir)/ppl_pips$(EXEEXT)" "$(abs_srcdir)/examples" \
	  "$(EXPECTED)" "$(abs_builddir)/obtained" \
	  "$(abs_builddir)/tough_examples" $(TEXT_MD5SUM)

MOSTLYCLEANFILES = \
native_expected \
tough_examples \
obtained

endif HAVE_MD5SUM

$(top_builddir)/utils/libppl_utils.a:
	$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/utils libppl_utils.a

$(top_builddir)/src/libppl.la:
	$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/src libppl.la

# Additional attributed upstream fixtures; external PIPLib is not needed.
EXTRA_DIST += \
check_piplib_examples.sh \
regressions/piplib/LICENSE.piplib \
regressions/piplib/inventory.json \
regressions/piplib/NOTICE \
regressions/piplib/README.md \
regressions/piplib/crescat.dat \
regressions/piplib/crescat.expected \
regressions/piplib/crescat.ll \
regressions/piplib/discr.dat \
regressions/piplib/discr.expected \
regressions/piplib/discr.ll \
regressions/piplib/equus.dat \
regressions/piplib/equus.expected \
regressions/piplib/equus.ll \
regressions/piplib/esced.dat \
regressions/piplib/esced.expected \
regressions/piplib/esced.ll \
regressions/piplib/negative.expected \
regressions/piplib/negative.ll \
regressions/piplib/negative.pip \
regressions/piplib/provenance.json \
regressions/piplib/small.expected \
regressions/piplib/small.ll \
regressions/piplib/small.pip \
regressions/piplib/sven.expected \
regressions/piplib/sven.ll \
regressions/piplib/sven.pip \
regressions/piplib/test10i.dat \
regressions/piplib/test10i.expected \
regressions/piplib/test10i.ll \
regressions/piplib/test11i.dat \
regressions/piplib/test11i.expected \
regressions/piplib/test11i.ll \
regressions/piplib/test2i.dat \
regressions/piplib/test2i.expected \
regressions/piplib/test2i.ll \
regressions/piplib/test4i.dat \
regressions/piplib/test4i.expected \
regressions/piplib/test4i.ll \
regressions/piplib/test5i.dat \
regressions/piplib/test5i.expected \
regressions/piplib/test5i.ll \
regressions/piplib/test6i.dat \
regressions/piplib/test6i.expected \
regressions/piplib/test6i.ll \
regressions/piplib/test7i.dat \
regressions/piplib/test7i.expected \
regressions/piplib/test7i.ll \
regressions/piplib/test8i.dat \
regressions/piplib/test8i.expected \
regressions/piplib/test8i.ll \
regressions/piplib/test9i.dat \
regressions/piplib/test9i.expected \
regressions/piplib/test9i.ll \
regressions/piplib/upstream/esced.ll \
regressions/piplib/upstream/negative.ll \
regressions/piplib/upstream/small.ll \
regressions/piplib/upstream/sven.ll

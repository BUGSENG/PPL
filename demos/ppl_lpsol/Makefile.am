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
AM_TESTS_ENVIRONMENT += COEFFICIENT_MNEMONIC='$(COEFFICIENT_MNEMONIC)'; \
	export COEFFICIENT_MNEMONIC;

SUBDIRS = examples

EXTRA_DIST = \
ppl_lpsol.1 \
ppl_lpsol.c \
check_output.sh \
lpsol_test_functions.sh \
run_lpsol.sh \
skip_legacy_mps.sh \
check_output_test.sh \
check_options_test.sh \
check_incremental_test.sh \
check_quiet_test.sh \
check_objective_test.sh \
check_bounds_test.sh \
check_worker_output_test.sh \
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

if BUILD_C_INTERFACE
if HAVE_GLPK

man_MANS = ppl_lpsol.1

AM_CPPFLAGS = \
-I$(top_builddir)/interfaces/C \
$(GLPK_CPPFLAGS) \
@extra_includes@

AM_LDFLAGS = $(GLPK_LDFLAGS)

bin_PROGRAMS = ppl_lpsol

# dummy.cc serves the only purpose to force linking using the C++ compiler.
ppl_lpsol_SOURCES = \
ppl_lpsol.c \
output_name.h \
dummy.cc

if GCC

# Use the configured C18 mode; the source selects its POSIX interfaces.
ppl_lpsol_CFLAGS = -pedantic
endif GCC

ppl_lpsol_LDADD = \
libexact_lp.a \
$(GLPK_LIBS) \
$(top_builddir)/interfaces/C/libppl_c.la \
$(top_builddir)/src/libppl.la \
@extra_libraries@

check_PROGRAMS = timings1 timings1_noassert memory1 outputname1 outputname1_windows exactlp1
TESTS = $(check_PROGRAMS) check_output_test.sh check_options_test.sh \
check_incremental_test.sh check_quiet_test.sh check_objective_test.sh check_bounds_test.sh
if THREAD_SAFE
TESTS += check_worker_output_test.sh
endif THREAD_SAFE
outputname1_SOURCES = outputname1.c output_name.h
outputname1_CFLAGS = $(ppl_lpsol_CFLAGS)
outputname1_CPPFLAGS = $(AM_CPPFLAGS) -DPPL_LPSOL_WINDOWS_PATHS=0
outputname1_windows_SOURCES = $(outputname1_SOURCES)
outputname1_windows_CFLAGS = $(ppl_lpsol_CFLAGS)
outputname1_windows_CPPFLAGS = $(AM_CPPFLAGS) -DPPL_LPSOL_WINDOWS_PATHS=1
exactlp1_SOURCES = exactlp1.c
exactlp1_LDADD = $(GLPK_LIBS) @extra_libraries@
memory1_SOURCES = memory1.c dummy.cc
memory1_CFLAGS = $(ppl_lpsol_CFLAGS)
memory1_LDADD = $(ppl_lpsol_LDADD)
timings1_SOURCES = timings1.c dummy.cc
timings1_CFLAGS = $(ppl_lpsol_CFLAGS)
timings1_LDADD = $(ppl_lpsol_LDADD)
timings1_noassert_SOURCES = $(timings1_SOURCES)
timings1_noassert_CFLAGS = $(ppl_lpsol_CFLAGS)
timings1_noassert_CPPFLAGS = $(AM_CPPFLAGS) -DPPL_LPSOL_TEST_NDEBUG
timings1_noassert_LDADD = $(ppl_lpsol_LDADD)

noinst_LIBRARIES = libexact_lp.a
libexact_lp_a_SOURCES = exact_lp.c exact_lp.h

COEFFICIENT_MNEMONIC = @coefficient_mnemonic@

if ASSERTIONS_ENABLED

TOUGH_EXAMPLES_FOR_ENUM_IF_ASSERTIONS_ENABLED = \
afiro.mps

TOUGH_EXAMPLES_FOR_SIMPLEX_IF_ASSERTIONS_ENABLED = \
opt1217.mps \
rout.mps

TOUGH_EXAMPLES_FOR_BB_SATISFIABILTY_IF_ASSERTIONS_ENABLED = \
mas74.mps \
mas76.mps \
modglob.mps \
noswot.mps \
opt1217.mps \
pk1.mps \
rout.mps

EXPECTED = expected_$(COEFFICIENT_MNEMONIC)_a

CHECK_OPTION =

else !ASSERTIONS_ENABLED

EXPECTED = expected_$(COEFFICIENT_MNEMONIC)

CHECK_OPTION = -c

endif !ASSERTIONS_ENABLED

TOUGH_EXAMPLES_FOR_ENUM = \
adlittle.mps \
blend.mps \
boeing1.mps \
boeing2.mps \
egout.mps \
kb2.mps \
lseu.mps \
markshare1.mps \
markshare2.mps \
mas74.mps \
mas76.mps \
modglob.mps \
noswot.mps \
opt1217.mps \
p0033.mps \
pk1.mps \
rout.mps \
sc105.mps \
sc50a.mps \
sc50b.mps \
ship08l.mps \
$(TOUGH_EXAMPLES_FOR_ENUM_IF_ASSERTIONS_ENABLED)

TOUGH_EXAMPLES_FOR_SIMPLEX = \
ship08l.mps\
$(TOUGH_EXAMPLES_FOR_SIMPLEX_IF_ASSERTIONS_ENABLED)

TOUGH_EXAMPLES_FOR_BB_SATISFIABILITY = \
$(TOUGH_EXAMPLES_FOR_BB_SATISFIABILTY_IF_ASSERTIONS_ENABLED)

TOUGH_EXAMPLES_FOR_BB_OPTIMALITY = \
egout.mps \
lseu.mps \
markshare1.mps \
markshare2.mps \
mas74.mps \
mas76.mps \
modglob.mps \
noswot.mps \
opt1217.mps \
pk1.mps \
rout.mps

LP_PROBLEMS = \
adlittle.mps \
afiro.mps \
bgprtr.mps \
blend.mps \
boeing1.mps \
boeing2.mps \
kb2.mps \
sample.mps \
sc105.mps \
sc50a.mps \
sc50b.mps \
ship08l.mps

DO_NOT_OUTPUT_OPTIMUM_LOCATION_PROBLEMS = \
adlittle.mps \
boeing1.mps \
boeing2.mps \
rout.mps

INDIVIDUALLY_CHECKED_PROBLEMS = \
boeing1.mps \
boeing2.mps \
ex12.mps \
mas74.mps \
modglob.mps

# NOTE: use exact steepest-edge pricing (-p1) instead float-based one.
# This has an efficiency penalty, but it guarantees deterministic
# results across different architectures.
SIMPLEX = $(SHELL) $(srcdir)/run_lpsol.sh ./ppl_lpsol$(EXEEXT) obtained -s -p1 $(CHECK_OPTION)
SIMPLEX_NOCHECK = $(SHELL) $(srcdir)/run_lpsol.sh ./ppl_lpsol$(EXEEXT) obtained -s -p1
ECHO_SIMPLEX = echo "***" ./ppl_lpsol$(EXEEXT) -s -p1 $(CHECK_OPTION) -oobtained
ECHO_SIMPLEX_NOCHECK = echo "***" ./ppl_lpsol$(EXEEXT) -s -p1 -oobtained

# Save the status even for an expected bounded-coefficient overflow.
RECORD_STATUS = status=$$?; echo $$status >>obtained_status || exit 1

if USE_NATIVE_INTEGERS
TESTS += skip_legacy_mps.sh
else !USE_NATIVE_INTEGERS

check-local: ppl_lpsol$(EXEEXT)
	$(AM_V_at): >obtained
	$(AM_V_at): >obtained_status
	$(AM_V_at)echo $(LP_PROBLEMS) >lp_problems
	$(AM_V_at)echo $(INDIVIDUALLY_CHECKED_PROBLEMS) >individually_checked_problems
	$(AM_V_at)echo $(TOUGH_EXAMPLES_FOR_BB_SATISFIABILITY) >tough_examples
	$(AM_V_at)export LC_ALL=C; \
	for path in $(srcdir)/examples/*.mps; \
	do \
	  file=`basename $$path`; \
	  $(FGREP) $$file lp_problems >/dev/null 2>&1 && continue; \
	  $(FGREP) $$file individually_checked_problems >/dev/null 2>&1 && continue; \
	  $(FGREP) $$file tough_examples >/dev/null 2>&1 && continue; \
	  $(ECHO_SIMPLEX) "-n $$m $$file" >>obtained; \
	  $(SIMPLEX) -n $$path >/dev/null; $(RECORD_STATUS); \
	done
	$(AM_V_at)echo $(TOUGH_EXAMPLES_FOR_BB_OPTIMALITY) >tough_examples
	$(AM_V_at)export LC_ALL=C; \
	for path in $(srcdir)/examples/*.mps; \
	do \
	  file=`basename $$path`; \
	  $(FGREP) $$file lp_problems >/dev/null 2>&1 && continue; \
	  $(FGREP) $$file individually_checked_problems >/dev/null 2>&1 && continue; \
	  $(FGREP) $$file tough_examples >/dev/null 2>&1 && continue; \
	  for m in -m -M; \
	  do \
	    $(ECHO_SIMPLEX) "$$m $$file" >>obtained; \
	    $(SIMPLEX) $$m $$path >/dev/null; $(RECORD_STATUS); \
	  done \
	done
	$(AM_V_at)echo $(TOUGH_EXAMPLES_FOR_SIMPLEX) >tough_examples
	$(AM_V_at)echo $(DO_NOT_OUTPUT_OPTIMUM_LOCATION_PROBLEMS) >do_not_output_location
	$(AM_V_at)export LC_ALL=C; \
	for path in $(srcdir)/examples/*.mps; \
	do \
	 file=`basename $$path`; \
	 $(FGREP) $$file individually_checked_problems >/dev/null 2>&1 && continue; \
	 $(FGREP) $$file tough_examples >/dev/null 2>&1 && continue; \
	 verbosity=''; \
	 $(FGREP) $$file do_not_output_location >/dev/null 2>&1 && verbosity='-v 2'; \
	 for m in -m -M; \
	 do \
	    $(ECHO_SIMPLEX) "-r $$m $$file" >>obtained; \
	    $(SIMPLEX) -r $$verbosity $$m $$path >/dev/null; $(RECORD_STATUS); \
	  done \
	done
	$(AM_V_at)echo $(TOUGH_EXAMPLES_FOR_ENUM) >tough_examples
	$(AM_V_at)export LC_ALL=C; \
	for path in $(srcdir)/examples/*.mps; \
	do \
	  file=`basename $$path`; \
	  $(FGREP) $$file individually_checked_problems >/dev/null 2>&1 && continue; \
	  $(FGREP) $$file tough_examples >/dev/null 2>&1 && continue; \
	  echo "*** ppl_lpsol -e -r $$m -oobtained $$file" >>obtained; \
	  $(ppl_shell) $(srcdir)/run_lpsol.sh ./ppl_lpsol$(EXEEXT) obtained -e -r $(CHECK_OPTION) $$m $$path >/dev/null; $(RECORD_STATUS); \
	done
	$(AM_V_at)if test -f "$(srcdir)/examples/boeing1.mps"; then \
	  $(ECHO_SIMPLEX_NOCHECK) "-r -m -c0.00000000518 boeing1.mps" >>obtained; \
	  LC_ALL=C $(SIMPLEX_NOCHECK) -r -m -c0.00000000518 "$(srcdir)/examples/boeing1.mps" >/dev/null; $(RECORD_STATUS); \
	  $(ECHO_SIMPLEX_NOCHECK) "-r -M -c0.0000000105 boeing1.mps" >>obtained; \
	  LC_ALL=C $(SIMPLEX_NOCHECK) -r -M -c0.0000000105 "$(srcdir)/examples/boeing1.mps" >/dev/null; $(RECORD_STATUS); \
	  $(ECHO_SIMPLEX) "-n boeing1.mps" >>obtained; \
	  LC_ALL=C $(SIMPLEX) -n "$(srcdir)/examples/boeing1.mps" >/dev/null; $(RECORD_STATUS); \
	fi
	$(AM_V_at)if test -f "$(srcdir)/examples/boeing2.mps"; then \
	  $(ECHO_SIMPLEX_NOCHECK) "-r -m -c0.00000000863 boeing2.mps" >>obtained; \
	  LC_ALL=C $(SIMPLEX_NOCHECK) -r -m -c0.00000000863 "$(srcdir)/examples/boeing2.mps" >/dev/null; $(RECORD_STATUS); \
	  $(ECHO_SIMPLEX_NOCHECK) "-r -M -c0.00000000213 boeing2.mps" >>obtained; \
	  LC_ALL=C $(SIMPLEX_NOCHECK) -r -M -c0.00000000213 "$(srcdir)/examples/boeing2.mps" >/dev/null; $(RECORD_STATUS); \
	  $(ECHO_SIMPLEX) "-n boeing2.mps" >>obtained; \
	  LC_ALL=C $(SIMPLEX) -n "$(srcdir)/examples/boeing2.mps" >/dev/null; $(RECORD_STATUS); \
	fi
	$(AM_V_at)if test -f "$(srcdir)/examples/mas74.mps"; then \
	  $(ECHO_SIMPLEX) "-r -m mas74.mps" >>obtained; \
	  LC_ALL=C $(SIMPLEX) -r -m "$(srcdir)/examples/mas74.mps" >/dev/null; $(RECORD_STATUS); \
	  $(ECHO_SIMPLEX_NOCHECK) "-r -M -c0.000123 mas74.mps" >>obtained; \
	  LC_ALL=C $(SIMPLEX_NOCHECK) -r -M -c0.000123 "$(srcdir)/examples/mas74.mps" >/dev/null; $(RECORD_STATUS); \
	  $(ECHO_SIMPLEX) "-n mas74.mps" >>obtained; \
	  LC_ALL=C $(SIMPLEX) -n "$(srcdir)/examples/mas74.mps" >/dev/null; $(RECORD_STATUS); \
	fi
	$(AM_V_at)if test -f "$(srcdir)/examples/modglob.mps"; then \
	  $(ECHO_SIMPLEX_NOCHECK) "-r -m -c0.0000273 modglob.mps" >>obtained; \
	  LC_ALL=C $(SIMPLEX_NOCHECK) -r -m -c0.0000273 "$(srcdir)/examples/modglob.mps" >/dev/null; $(RECORD_STATUS); \
	  $(ECHO_SIMPLEX_NOCHECK) "-r -M -c0.0290 modglob.mps" >>obtained; \
	  LC_ALL=C $(SIMPLEX_NOCHECK) -r -M -c0.0290 "$(srcdir)/examples/modglob.mps" >/dev/null; $(RECORD_STATUS); \
	  $(ECHO_SIMPLEX) "-n modglob.mps" >>obtained; \
	  LC_ALL=C $(SIMPLEX) -n "$(srcdir)/examples/modglob.mps" >/dev/null; $(RECORD_STATUS); \
	fi
	$(AM_V_at)AWK="$(AWK)" SED="$(SED)" $(ppl_shell) $(srcdir)/check_output.sh \
	  $(srcdir)/$(EXPECTED) obtained obtained_status "$(host_os)" \
	  "$(srcdir)/examples"

endif !USE_NATIVE_INTEGERS

endif HAVE_GLPK
endif BUILD_C_INTERFACE

MOSTLYCLEANFILES = \
individually_checked_problems \
do_not_output_location \
lp_problems \
obtained \
obtained_status \
obtained_status.expected \
obtained.normalized \
obtained.expected-normalized \
obtained.expected-selected \
tough_examples

$(top_builddir)/interfaces/C/libppl_c.la:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces/C libppl_c.la

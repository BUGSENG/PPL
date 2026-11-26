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

AM_CPPFLAGS = -I$(srcdir)/..
check_PROGRAMS = pip_handles1 domain_handles1
TESTS = pip_handles1 domain_handles1
pip_handles1_SOURCES = pip_handles1.cc
domain_handles1_SOURCES = domain_handles1.cc

CLPQ_TESTS_NONSTRICT = \
ack.clpq \
ackn.clpq \
fib.clpq \
mc91.clpq \
smm.clpq \
sumto.clpq \
tak.clpq

CLPQ_TESTS_STRICT = \
schedule.clpq

CLPQ_TESTS = $(CLPQ_TESTS_NONSTRICT) $(CLPQ_TESTS_STRICT)

EXTRA_DIST = \
check_test_bodies.awk check_test_bodies_test.sh \
select_test_driver.awk check_test_driver_selector.sh legacy_test_driver.am \
generated_test_driver.am \
expected_pchk_common expected_pchk_common_int8 \
clpq.pl script_clpq \
clpq2.pl script_clpq2 script_clpq2_int8 \
$(CLPQ_TESTS) \
pl_check.pl \
ppl_prolog_generated_test_common.pl \
ppl_interface_generator_prolog_generated_test_pl.m4 \
ppl_interface_generator_prolog_generated_test_pl_code.m4 \
expected_clpq_mpz expected_clpq2_mpz expected_pchk_mpz \
expected_clpq_int8 expected_clpq2_int8 expected_pchk_int8 \
expected_clpq_int16 expected_clpq2_int16 expected_pchk_int16 \
expected_clpq_int32 expected_clpq2_int32 expected_pchk_int32 \
expected_clpq_int64 expected_clpq2_int64 expected_pchk_int64 \
expected_clpq_mpz_a expected_clpq2_mpz_a expected_pchk_mpz_a \
expected_clpq_int8_a expected_clpq2_int8_a expected_pchk_int8_a \
expected_clpq_int16_a expected_clpq2_int16_a expected_pchk_int16_a \
expected_clpq_int32_a expected_clpq2_int32_a expected_pchk_int32_a \
expected_clpq_int64_a expected_clpq2_int64_a expected_pchk_int64_a \
expected_pgt

check-local: ensure-generated-tests pl_check_selected.pl check-generated-test-bodies check-legacy-test-selector

.PHONY: check-generated-test-bodies check-legacy-test-selector
check-generated-test-bodies:
	$(AM_V_at)$(ppl_shell) $(srcdir)/check_test_bodies_test.sh "$(AWK)" $(srcdir)/check_test_bodies.awk

check-legacy-test-selector:
	$(AM_V_at)$(ppl_shell) $(srcdir)/check_test_driver_selector.sh "$(AWK)" $(srcdir)

if USE_NATIVE_INTEGERS
test_coefficient_kind = native
else !USE_NATIVE_INTEGERS
if USE_CHECKED_INTEGERS
test_coefficient_kind = checked
else !USE_CHECKED_INTEGERS
test_coefficient_kind = unbounded
endif !USE_CHECKED_INTEGERS
endif !USE_NATIVE_INTEGERS

pl_check_selected.pl: pl_check.pl select_test_driver.awk Makefile
	$(AM_V_GEN)$(AWK) -v polyhedron=@has_polyhedron_interface@ \
	  -v coefficient_kind=$(test_coefficient_kind) \
	  -f $(srcdir)/select_test_driver.awk $(srcdir)/pl_check.pl >$@.tmp
	$(AM_V_at)mv -f $@.tmp $@

interface_generator_dependencies = \
$(top_builddir)/interfaces/ppl_interface_instantiations.m4 \
../../ppl_interface_generator_common.m4 \
../../ppl_interface_generator_common_dat.m4 \
../../ppl_interface_generator_copyright \
../../ppl_interface_generator_common_procedure_generators.m4 \
../ppl_interface_generator_prolog_systems.m4 \
../ppl_interface_generator_prolog_procedure_generators.m4 \
ppl_interface_generator_prolog_generated_test_pl.m4 \
ppl_interface_generator_prolog_generated_test_pl_code.m4 \
ppl_prolog_generated_test_common.pl \
check_test_bodies.awk

generated_test_sources = \
ppl_prolog_generated_test_main.pl \
@required_instantiations_prolog_generated_test_sources@

.PHONY: ensure-generated-tests
ensure-generated-tests:
	$(AM_V_at)set -e; for generated in $(generated_test_sources); do \
	  if test ! -f "$$generated"; then \
	    rm -f ppl_prolog_generated_test.stamp; break; \
	  fi; \
	done
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) ppl_prolog_generated_test.stamp

# Concurrent backend checks may regenerate the same sources. Prepare and check
# each complete result privately, then publish whole files and finally the stamp.
ppl_prolog_generated_test.stamp: $(interface_generator_dependencies)
	$(AM_V_GEN)set -e; test_tmpdir=`mktemp -d ppl-prolog-tests.XXXXXX`; \
	trap 'rm -rf "$$test_tmpdir"' 0; trap 'exit 1' 1 2 15; \
	$(M4) --prefix-builtin -I../.. \
	  -I$(srcdir) -I$(srcdir)/.. -I$(srcdir)/../.. \
	  $(srcdir)/ppl_interface_generator_prolog_generated_test_pl.m4 \
	  > "$$test_tmpdir/blob"; \
	$(AWK) -f $(srcdir)/check_test_bodies.awk "$$test_tmpdir/blob" >&2; \
	(cd "$$test_tmpdir" && \
	  "$(abs_top_srcdir)/utils/cm_cleaner.sh" ./blob && \
	  "$(abs_top_srcdir)/utils/cm_splitter.sh" ./blob); \
	for generated in $(generated_test_sources); do \
	  test -f "$$test_tmpdir/$$generated" || { \
	    echo "Missing generated Prolog source: $$generated" >&2; exit 1; }; \
	done; \
	for generated in $(generated_test_sources); do \
	  mv -f "$$test_tmpdir/$$generated" "$$generated"; \
	done; \
	echo timestamp > "$$test_tmpdir/stamp"; \
	mv -f "$$test_tmpdir/stamp" $@

CLEANFILES = \
pl_check_selected.pl pl_check_selected.pl.tmp \
@required_instantiations_prolog_generated_test_sources@ \
ppl_prolog_generated_test.stamp \
ppl_prolog_generated_test_main.pl

$(top_builddir)/interfaces/ppl_interface_instantiations.m4:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces ppl_interface_instantiations.m4

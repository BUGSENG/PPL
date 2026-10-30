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
check_test_bodies.awk check_test_bodies_test \
select_test_driver.awk check_test_driver_selector legacy_test_driver.am \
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

check-local: ppl_prolog_generated_test.stamp pl_check_selected.pl check-generated-test-bodies check-legacy-test-selector

.PHONY: check-generated-test-bodies check-legacy-test-selector
check-generated-test-bodies:
	$(SHELL) $(srcdir)/check_test_bodies_test "$(AWK)" $(srcdir)/check_test_bodies.awk

check-legacy-test-selector:
	$(SHELL) $(srcdir)/check_test_driver_selector "$(AWK)" $(srcdir)

pl_check_selected.pl: pl_check.pl select_test_driver.awk Makefile
	$(AWK) -v polyhedron=@has_polyhedron_interface@ \
	  -f $(srcdir)/select_test_driver.awk $(srcdir)/pl_check.pl >$@.tmp
	mv -f $@.tmp $@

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
check_test_bodies.awk

ppl_prolog_generated_test.stamp: $(interface_generator_dependencies)
	$(M4) --prefix-builtin -I../.. \
		-I$(srcdir) -I$(srcdir)/.. -I$(srcdir)/../.. \
		$(srcdir)/ppl_interface_generator_prolog_generated_test_pl.m4 \
			> ppl_prolog_generated_test_blob
	$(AWK) -f $(srcdir)/check_test_bodies.awk ppl_prolog_generated_test_blob >&2
	$(top_srcdir)/utils/cm_cleaner.sh ./ppl_prolog_generated_test_blob
	$(top_srcdir)/utils/cm_splitter.sh ./ppl_prolog_generated_test_blob
	rm -f ppl_prolog_generated_test_blob
	echo timestamp >$@

CLEANFILES = \
pl_check_selected.pl pl_check_selected.pl.tmp \
@required_instantiations_prolog_generated_test_sources@ \
ppl_prolog_generated_test.stamp \
ppl_prolog_generated_test_main.pl

$(top_builddir)/interfaces/ppl_interface_instantiations.m4:
	$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/interfaces ppl_interface_instantiations.m4

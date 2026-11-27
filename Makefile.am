#/** @file
# @satisfies PPL-SPEC-001704 Defines source distribution subdirectories and extra inputs.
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

# Tell aclocal where to find `.m4' files.
include $(top_srcdir)/tests/configured_tools.am

ACLOCAL_AMFLAGS = -I m4

SUBDIRS = . utils src tests interfaces demos doc m4

dist_noinst_SCRIPTS = \
configure

nodist_noinst_HEADERS = \
ppl-config.h

dist_noinst_HEADERS = \
instchk.hh

ppl-config.h: config.h $(srcdir)/ppl_config.sed
	$(AM_V_GEN)$(SED) -f $(srcdir)/ppl_config.sed config.h >$@

ppl-config.h.in: $(srcdir)/config.h.in $(srcdir)/ppl_config.sed
	$(AM_V_GEN)$(SED) -f $(srcdir)/ppl_config.sed $(srcdir)/config.h.in >$@

# Automake puts caller-supplied DISTCHECK_CONFIGURE_FLAGS after these defaults.
AM_DISTCHECK_CONFIGURE_FLAGS = \
--enable-shared @ppl_distcheck_configure_flags@

# Kludge: we need to force building `ppl-config.h' on `make dist',
# hence we list it in `EXTRA_DIST';  but we do not want to distribute
# it, hence we erase it in `dist-hook'.
dist-hook:
	$(AM_V_at)rm -f $(distdir)/ppl-config.h \
	&& $(SED) -e "s/^enableval=thorough$$/enableval=quick/g" \
	          -e "s/^default_interfaces=\$${available_interfaces}$$/default_interfaces=\$${non_prolog_interfaces}/g" \
		<$(distdir)/configure.ac >$(distdir)/configure.ac.new \
	&& touch -r $(distdir)/configure.ac $(distdir)/configure.ac.new \
	&& mv -f $(distdir)/configure.ac.new $(distdir)/configure.ac
	$(AM_V_at)$(SED) -e "s/^enableval=thorough$$/enableval=quick/g" \
	          -e "s/^default_interfaces=\$${available_interfaces}$$/default_interfaces=\$${non_prolog_interfaces}/g" \
		<$(distdir)/configure >$(distdir)/configure.new \
	&& touch -r $(distdir)/configure $(distdir)/configure.new \
	&& mv -f $(distdir)/configure.new $(distdir)/configure \
	&& chmod +x $(distdir)/configure

# Kludge: we need to force building `ppl-config.h' on `make dist',
# hence we list it in `EXTRA_DIST';  but we do not want to distribute
# it, hence we erase it in `dist-hook'.
EXTRA_DIST = \
COPYING.GPL-2 \
COPYING.GPL-3 \
COPYING.LGPL-2.1 \
COPYING.LGPL-3 \
COPYING.FDL-1.3 \
COPYING.BSL-1.0 \
ppl-config.h \
ppl-config.h.in \
ppl_config.sed \
README.md \
NEWS.md \
BUGS.md \
SECURITY.md \
CREDITS.md \
ChangeLog_2001-2008 \
ChangeLog_2009-2025 \
README.arm.md \
README.configure.md \
README.gmp-relocation.md \
README.polka.md \
README.packaging.md \
README.solaris.md \
patches/gmp-6.3.0-relocation.patch \
STANDARDS.md \
devtools/README.md \
devtools/coverage.sh \
devtools/git2cl.pl \
devtools/check_coverage.sh

EXTRA_DIST += devtools/build_standalone_polka.sh devtools/standalone-polka-c.patch

DISTCLEANFILES = \
ppl-config.h

distcleancheck_listfiles = \
  find . -type f -exec sh -c 'test -f "$(srcdir)/$$1" || printf "%s\n" "$$1"' sh {} ';'

# The recursive make keeps the caller's parallelism through the jobserver.
.PHONY: coverage coverage-report coverage-clean check-build-contracts
if MCDC_COVERAGE_ENABLED
coverage_environment = \
  PPL_COVERAGE_DIR="$(abs_builddir)/coverage" \
  LLVM_COV="$(LLVM_COV)" LLVM_PROFDATA="$(LLVM_PROFDATA)" AR="$(AR)"

# Keep fixture profiles separate from any enclosing coverage collection.
check-local:
	$(AM_V_at)LLVM_COV="$(LLVM_COV)" LLVM_PROFDATA="$(LLVM_PROFDATA)" AR="$(AR)" \
	  $(ppl_shell) "$(abs_srcdir)/devtools/check_coverage.sh" \
	  "$(abs_srcdir)" "$(abs_builddir)" c \
	  $(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS)
	$(AM_V_at)LLVM_COV="$(LLVM_COV)" LLVM_PROFDATA="$(LLVM_PROFDATA)" AR="$(AR)" \
	  $(ppl_shell) "$(abs_srcdir)/devtools/check_coverage.sh" \
	  "$(abs_srcdir)" "$(abs_builddir)" c++ \
	  $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(LDFLAGS)

coverage:
	+$(AM_V_at)$(coverage_environment) $(ppl_shell) "$(abs_srcdir)/devtools/coverage.sh" \
	  run "$(abs_builddir)" "$(abs_srcdir)" $(MAKE) $(AM_MAKEFLAGS)

coverage-report:
	$(AM_V_at)$(coverage_environment) $(ppl_shell) "$(abs_srcdir)/devtools/coverage.sh" \
	  report "$(abs_builddir)" "$(abs_srcdir)"

else !MCDC_COVERAGE_ENABLED
coverage coverage-report:
	$(AM_V_at)echo 'Configure with --enable-mcdc-coverage to use this target.' >&2
	$(AM_V_at)exit 1
endif !MCDC_COVERAGE_ENABLED

# Also allow cleanup after reconfiguring with coverage disabled.
coverage-clean:
	$(AM_V_at)$(ppl_shell) "$(abs_srcdir)/devtools/coverage.sh" \
	  clean "$(abs_builddir)" "$(abs_srcdir)"

distclean-local: coverage-clean

EXTRA_DIST += README.thread-safe.md

EXTRA_DIST += README.interfaced-boxes.md

EXTRA_DIST += devtools/check_numerical_profiles.py

# Explicit opt-in native PIP comparison tools; no default build dependency.
EXTRA_DIST += \
  devtools/pip-benchmarks/README.md \
  devtools/pip-benchmarks/phase_driver.cc \
  devtools/pip-benchmarks/canonical_parser.hh \
  devtools/pip-benchmarks/build.py \
  devtools/pip-benchmarks/check.py \
  devtools/pip-benchmarks/test_native.cc

# Archive verification is separate from check to avoid recursive dist checks.
EXTRA_DIST += tests/build_contracts.py
if HAVE_PYTHON3
check-build-contracts:
	+$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) dist-xz DIST_DOCS=
	$(AM_V_at)PYTHONDONTWRITEBYTECODE=1 "$(PYTHON3)" \
	  "$(srcdir)/tests/build_contracts.py" --archive "$(distdir).tar.xz" \
	  --make "$(MAKE)" -- $(AM_DISTCHECK_CONFIGURE_FLAGS) $(DISTCHECK_CONFIGURE_FLAGS)
endif HAVE_PYTHON3

# Catch unconfigured matcher calls before they reach a less permissive host.
TESTS = tests/check_configured_grep.sh
TEST_EXTENSIONS = .sh
SH_LOG_COMPILER = $(SHELL)
TESTS_ENVIRONMENT = PYTHON3="$(PYTHON3)" \
  PPL_GREP_SOURCE_ROOT="$(abs_top_srcdir)" \
  PPL_GREP_CHECK_DOCUMENTATION="$(ppl_grep_check_documentation)"
EXTRA_DIST += tests/check_configured_grep.sh tests/configured_grep.py \
  tests/configured_tools.am

if BUILD_DOCUMENTATION
ppl_grep_check_documentation = yes
else !BUILD_DOCUMENTATION
ppl_grep_check_documentation = no
endif !BUILD_DOCUMENTATION

# Maintainer audit covers documentation sources without running documentation.
.PHONY: check-configured-grep-all
if HAVE_PYTHON3
check-configured-grep-all:
	$(AM_V_at)PYTHONDONTWRITEBYTECODE=1 "$(PYTHON3)" \
	  "$(srcdir)/tests/configured_grep.py" "$(abs_srcdir)"
check-build-contracts: check-configured-grep-all
endif HAVE_PYTHON3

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

AM_CPPFLAGS = \
-I$(top_srcdir)/src \
@extra_includes@

noinst_LIBRARIES = libppl_utils.a
libppl_utils_a_SOURCES = \
$(top_srcdir)/src/thread_safe.hh \
timings.hh \
timings.cc

dist_noinst_SCRIPTS = \
build_header.pl.in \
text2cxxarray.pl.in \
cm_cleaner.sh \
cm_splitter.sh

noinst_SCRIPTS = \
build_header.pl \
text2cxxarray.pl

# Even if the scripts listed in noinst_SCRIPTS are not distributed
# (only the corresponding *.in files are), we need them to actually
# generating the distribution.  Using dist-hook is the best solution
# we came up with to obtain this effect.
dist-hook: $(noinst_SCRIPTS)

generated_automatically = Generated automatically: \
do not modify; modify the .in file instead.

do_subst = $(SED) -e 's,[@]PERL[@],$(PERL),g' \
	-e 's,[@]generated_automatically[@],$(generated_automatically),g'

build_header.pl: build_header.pl.in
	$(AM_V_GEN)$(do_subst) < $(srcdir)/build_header.pl.in > build_header.pl
	$(AM_V_at)chmod +x build_header.pl

text2cxxarray.pl: text2cxxarray.pl.in
	$(AM_V_GEN)$(do_subst) < $(srcdir)/text2cxxarray.pl.in > text2cxxarray.pl
	$(AM_V_at)chmod +x text2cxxarray.pl

CLEANFILES = $(noinst_SCRIPTS)

EXTRA_DIST = escape_c_string.sed escape_pc_path.sed

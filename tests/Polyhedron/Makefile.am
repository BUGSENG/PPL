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

if VALGRIND_TESTS_ENABLED

CHECKER = \
libtool --mode=execute \
$(VALGRIND) --tool=memcheck -q --trace-children=yes --leak-check=yes \
--num-callers=40 --leak-resolution=high \
--suppressions=$(top_srcdir)/tests/valgrind_suppressions

else !VALGRIND_TESTS_ENABLED

CHECKER =

endif !VALGRIND_TESTS_ENABLED

TESTS_ENVIRONMENT = $(CHECKER)

include $(top_srcdir)/tests/test_driver.am

AM_CPPFLAGS = \
-I$(top_srcdir)/src \
-I$(top_builddir)/src \
-I$(top_srcdir)/utils \
-I$(top_srcdir)/tests \
@extra_includes@ \
@debug_flag@

LDADD = \
$(top_builddir)/utils/libppl_utils.a \
$(top_builddir)/tests/libppl_tests.a \
$(top_builddir)/src/libppl.la \
@extra_libraries@


if THREAD_SAFE

THREAD_SAFETY_TESTS = \
threadsafe1 \
threadsafe2

else !THREAD_SAFE

THREAD_SAFETY_TESTS =

endif !THREAD_SAFE


ORIGINAL_TESTS = \
$(THREAD_SAFETY_TESTS) \
addcongruence1 \
addcongruences1 \
addconstraint1 \
addconstraints1 addconstraints2 \
addgenerator1 addgenerator2 \
addgenerators1 addgenerators2 \
addspacedims1 addspacedims2 \
affineimage1 affineimage2 \
affinepreimage1 \
affinetrans \
append1 append2 \
ascii_dump_load1 ascii_dump_load2 ascii_dump_load3 \
bgp99extrapolation1 bgp99extrapolation2 \
bhrz03widening1 bhrz03widening2 bhrz03widening3 \
bhz03widening1 \
bounded1 \
boundedaffineimage1 \
boundedaffinepreimage1 \
boundedbhrz03extrapolation1 \
boundedh79extrapolation1 \
bounds1 \
cnncconversion1 \
concatenate1 \
congruences1 \
constrains1 \
constraints1 \
contains1 contains2 \
containsintegerpoint1 \
disjoint1 disjoint2 \
dropsomenonintegerpoints1 dropsomenonintegerpoints2 \
dualhypercubes \
empty1 \
equals1 \
exceptions1 exceptions2  exceptions3 \
expandspacedim1 expandspacedim2 \
foldspacedims1 foldspacedims2 \
frequency1 \
frombdshape1 \
frombox1 frombox2 \
fromgrid1 \
fromoctagonalshape1 \
generalizedaffineimage1 generalizedaffineimage2 \
generalizedaffinepreimage1 generalizedaffinepreimage2 \
generators1 \
geomcovers1 \
h79widening1 h79widening2 \
hybrid \
hypercubes \
intersection1 \
limitedbhrz03extrapolation1 \
limitedh79extrapolation1 \
linearpartition1 \
mapspacedims1 \
max_min1 \
maxspacedim1 \
mc91 \
membytes1 \
memory2 \
minconstraints1 minconstraints2 \
mingenerators1 mingenerators2 \
nncminimize1 nncminimize2 \
nncpostimeelapse1 \
onepoint \
permute \
polydifference1 polydifference2 \
polyhull1 polyhull2 \
polyhullifexact1 polyhullifexact2 \
randphull1 \
refinewithcongruence1 \
refinewithcongruences1 \
refinewithconstraint1 \
refinewithconstraints1 \
relations1 relations2 relations3 \
removespacedims1 removespacedims2 \
simplifyusingcontext1 simplifyusingcontext2 simplifyusingcontext3 \
smm1 \
termination1 termination2 \
timeelapse1 timeelapse2 \
topclosed1 \
topclosure1 \
unconstrain1 \
universe1 universe2 \
watchdog1 \
weightwatch1 \
wrap1 wrap2 \
writeconsys1 \
writegensys1 \
writepolyhedron1 writepolyhedron2 \
writerelation1

DERIVED_TESTS = \
nnc_addcongruence1 \
nnc_addcongruences1 \
nnc_addconstraint1 \
nnc_addconstraints1 \
nnc_addgenerator1 \
nnc_addgenerators1 \
nnc_addspacedims1 \
nnc_affineimage1 \
nnc_affinepreimage1 \
nnc_affinetrans \
nnc_append1 nnc_append2 \
nnc_ascii_dump_load1 nnc_ascii_dump_load2 \
nnc_bgp99extrapolation1 \
nnc_bhrz03widening1 nnc_bhrz03widening2 \
nnc_bounded1 \
nnc_boundedaffineimage1 \
nnc_boundedaffinepreimage1 \
nnc_boundedbhrz03extrapolation1 \
nnc_boundedh79extrapolation1 \
nnc_bounds1 \
nnc_concatenate1 \
nnc_congruences1 \
nnc_constrains1 \
nnc_constraints1 \
nnc_contains1 \
nnc_containsintegerpoint1 \
nnc_disjoint1 \
nnc_dropsomenonintegerpoints1 \
nnc_empty1 \
nnc_equals1 \
nnc_exceptions1 nnc_exceptions3 \
nnc_expandspacedim1 \
nnc_foldspacedims1 \
nnc_frombdshape1 \
nnc_frombox1 \
nnc_fromgrid1 \
nnc_fromoctagonalshape1 \
nnc_generalizedaffineimage1 \
nnc_generalizedaffinepreimage1 \
nnc_generators1 \
nnc_geomcovers1 \
nnc_h79widening1 \
nnc_intersection1 \
nnc_simplifyusingcontext1 \
nnc_limitedbhrz03extrapolation1 \
nnc_limitedh79extrapolation1 \
nnc_linearpartition1 \
nnc_mapspacedims1 \
nnc_max_min1 \
nnc_mc91 \
nnc_membytes1 \
nnc_minconstraints1 \
nnc_mingenerators1 \
nnc_onepoint \
nnc_permute \
nnc_polydifference1 \
nnc_polyhull1 \
nnc_polyhullifexact1 \
nnc_randphull1 \
nnc_relations1 nnc_relations2 \
nnc_removespacedims1 \
nnc_smm1 \
nnc_timeelapse1 \
nnc_unconstrain1 \
nnc_universe1 \
nnc_wrap1 nnc_wrap2 \
nnc_writepolyhedron1

#
# Sources for the tests
#

threadsafe1_SOURCES = threadsafe1.cc
threadsafe2_SOURCES = threadsafe2.cc

addcongruence1_SOURCES = addcongruence1.cc

addcongruences1_SOURCES = addcongruences1.cc

addconstraint1_SOURCES = addconstraint1.cc

addconstraints1_SOURCES = addconstraints1.cc
addconstraints2_SOURCES = addconstraints2.cc

addgenerator1_SOURCES = addgenerator1.cc
addgenerator2_SOURCES = addgenerator2.cc

addgenerators1_SOURCES = addgenerators1.cc
addgenerators2_SOURCES = addgenerators2.cc

addspacedims1_SOURCES = addspacedims1.cc
addspacedims2_SOURCES = addspacedims2.cc

affineimage1_SOURCES = affineimage1.cc
affineimage2_SOURCES = affineimage2.cc

affinepreimage1_SOURCES = affinepreimage1.cc

affinetrans_SOURCES = affinetrans.cc

append1_SOURCES = append1.cc
append2_SOURCES = append2.cc

ascii_dump_load1_SOURCES = ascii_dump_load1.cc
ascii_dump_load2_SOURCES = ascii_dump_load2.cc
ascii_dump_load3_SOURCES = ascii_dump_load3.cc

bgp99extrapolation1_SOURCES = bgp99extrapolation1.cc
bgp99extrapolation2_SOURCES = bgp99extrapolation2.cc

bhrz03widening1_SOURCES = bhrz03widening1.cc
bhrz03widening2_SOURCES = bhrz03widening2.cc
bhrz03widening3_SOURCES = bhrz03widening3.cc

bhz03widening1_SOURCES = bhz03widening1.cc

bounded1_SOURCES = bounded1.cc

boundedaffineimage1_SOURCES = boundedaffineimage1.cc

boundedaffinepreimage1_SOURCES = boundedaffinepreimage1.cc

boundedbhrz03extrapolation1_SOURCES = boundedbhrz03extrapolation1.cc

boundedh79extrapolation1_SOURCES = boundedh79extrapolation1.cc

bounds1_SOURCES = bounds1.cc

cnncconversion1_SOURCES = cnncconversion1.cc

concatenate1_SOURCES = concatenate1.cc

congruences1_SOURCES = congruences1.cc

constrains1_SOURCES = constrains1.cc

constraints1_SOURCES = constraints1.cc

contains1_SOURCES = contains1.cc
contains2_SOURCES = contains2.cc

containsintegerpoint1_SOURCES = containsintegerpoint1.cc

disjoint1_SOURCES = disjoint1.cc
disjoint2_SOURCES = disjoint2.cc

dropsomenonintegerpoints1_SOURCES = dropsomenonintegerpoints1.cc
dropsomenonintegerpoints2_SOURCES = dropsomenonintegerpoints2.cc

dualhypercubes_SOURCES = dualhypercubes.cc

empty1_SOURCES = empty1.cc

equals1_SOURCES = equals1.cc

exceptions1_SOURCES = exceptions1.cc
exceptions2_SOURCES = exceptions2.cc
exceptions3_SOURCES = exceptions3.cc

expandspacedim1_SOURCES = expandspacedim1.cc
expandspacedim2_SOURCES = expandspacedim2.cc

foldspacedims1_SOURCES = foldspacedims1.cc
foldspacedims2_SOURCES = foldspacedims2.cc

frequency1_SOURCES = frequency1.cc

frombdshape1_SOURCES = frombdshape1.cc

frombox1_SOURCES = frombox1.cc
frombox2_SOURCES = frombox2.cc

fromgrid1_SOURCES = fromgrid1.cc

fromoctagonalshape1_SOURCES = fromoctagonalshape1.cc

generalizedaffineimage1_SOURCES = generalizedaffineimage1.cc
generalizedaffineimage2_SOURCES = generalizedaffineimage2.cc

generalizedaffinepreimage1_SOURCES = generalizedaffinepreimage1.cc
generalizedaffinepreimage2_SOURCES = generalizedaffinepreimage2.cc

generators1_SOURCES = generators1.cc

geomcovers1_SOURCES = geomcovers1.cc

h79widening1_SOURCES = h79widening1.cc
h79widening2_SOURCES = h79widening2.cc

hybrid_SOURCES = hybrid.cc

hypercubes_SOURCES = hypercubes.cc

intersection1_SOURCES = intersection1.cc

simplifyusingcontext1_SOURCES = simplifyusingcontext1.cc

simplifyusingcontext3_SOURCES = simplifyusingcontext3.cc

# Compile allocation sites directly so replacement-new observes both
# exception scopes in this executable.
simplifyusingcontext2_SOURCES = simplifyusingcontext2.cc \
	simplifyusingcontext2_polyhedron_public.cc \
	simplifyusingcontext2_mip_problem.cc
simplifyusingcontext2_CPPFLAGS = $(AM_CPPFLAGS)

limitedbhrz03extrapolation1_SOURCES = limitedbhrz03extrapolation1.cc

limitedh79extrapolation1_SOURCES = limitedh79extrapolation1.cc

linearpartition1_SOURCES = linearpartition1.cc


mapspacedims1_SOURCES = mapspacedims1.cc

max_min1_SOURCES = max_min1.cc

maxspacedim1_SOURCES = maxspacedim1.cc

mc91_SOURCES = mc91.cc

membytes1_SOURCES = membytes1.cc

memory2_SOURCES = memory2.cc
# The executable's GMP initialization hook must override the library default.
# Prefer static binding where available, including on two-level-namespace hosts.
if ENABLE_STATIC
memory2_LDFLAGS = -static
endif ENABLE_STATIC

minconstraints1_SOURCES = minconstraints1.cc
minconstraints2_SOURCES = minconstraints2.cc

mingenerators1_SOURCES = mingenerators1.cc
mingenerators2_SOURCES = mingenerators2.cc



nncminimize1_SOURCES = nncminimize1.cc \
	nncminimize1_polyhedron_public.cc \
	nncminimize1_polyhedron_nonpublic.cc \
	nncminimize1_mip_problem.cc
nncminimize1_CPPFLAGS = $(AM_CPPFLAGS)
nncminimize2_SOURCES = nncminimize2.cc

nncpostimeelapse1_SOURCES = nncpostimeelapse1.cc

onepoint_SOURCES = onepoint.cc

permute_SOURCES = permute.cc

polydifference1_SOURCES = polydifference1.cc
polydifference2_SOURCES = polydifference2.cc

polyhull1_SOURCES = polyhull1.cc
polyhull2_SOURCES = polyhull2.cc

polyhullifexact1_SOURCES = polyhullifexact1.cc
polyhullifexact2_SOURCES = polyhullifexact2.cc

randphull1_SOURCES = randphull1.cc

refinewithconstraint1_SOURCES = refinewithconstraint1.cc
refinewithconstraints1_SOURCES = refinewithconstraints1.cc
refinewithcongruence1_SOURCES = refinewithcongruence1.cc
refinewithcongruences1_SOURCES = refinewithcongruences1.cc

relations1_SOURCES = relations1.cc
relations2_SOURCES = relations2.cc
relations3_SOURCES = relations3.cc

removespacedims1_SOURCES = removespacedims1.cc
removespacedims2_SOURCES = removespacedims2.cc

smm1_SOURCES = smm1.cc

termination1_SOURCES = termination1.cc
termination2_SOURCES = termination2.cc

timeelapse1_SOURCES = timeelapse1.cc
timeelapse2_SOURCES = timeelapse2.cc

topclosed1_SOURCES = topclosed1.cc

topclosure1_SOURCES = topclosure1.cc

unconstrain1_SOURCES = unconstrain1.cc

universe1_SOURCES = universe1.cc
universe2_SOURCES = universe2.cc

watchdog1_SOURCES = watchdog1.cc

weightwatch1_SOURCES = weightwatch1.cc
weightwatch1_CPPFLAGS = $(AM_CPPFLAGS)

wrap1_SOURCES = wrap1.cc
wrap2_SOURCES = wrap2.cc

writeconsys1_SOURCES = writeconsys1.cc

writegensys1_SOURCES = writegensys1.cc

writepolyhedron1_SOURCES = writepolyhedron1.cc
writepolyhedron2_SOURCES = writepolyhedron2.cc

writerelation1_SOURCES = writerelation1.cc

#
# Sources and compilation flags for the derived check programs
#

DERIVED_CXXFLAGS = -DDERIVED_TEST $(AM_CXXFLAGS)

nnc_addcongruence1_SOURCES = addcongruence1.cc
nnc_addcongruence1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_addcongruences1_SOURCES = addcongruences1.cc
nnc_addcongruences1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_addconstraint1_SOURCES = addconstraint1.cc
nnc_addconstraint1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_addconstraints1_SOURCES = addconstraints1.cc
nnc_addconstraints1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_addgenerator1_SOURCES = addgenerator1.cc
nnc_addgenerator1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_addgenerators1_SOURCES = addgenerators1.cc
nnc_addgenerators1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_addspacedims1_SOURCES = addspacedims1.cc
nnc_addspacedims1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_affineimage1_SOURCES = affineimage1.cc
nnc_affineimage1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_affinepreimage1_SOURCES = affinepreimage1.cc
nnc_affinepreimage1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_affinetrans_SOURCES = affinetrans.cc
nnc_affinetrans_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_append1_SOURCES = append1.cc
nnc_append1_CXXFLAGS = $(DERIVED_CXXFLAGS)
nnc_append2_SOURCES = append2.cc
nnc_append2_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_ascii_dump_load1_SOURCES = ascii_dump_load1.cc
nnc_ascii_dump_load1_CXXFLAGS = $(DERIVED_CXXFLAGS)
nnc_ascii_dump_load2_SOURCES = ascii_dump_load2.cc
nnc_ascii_dump_load2_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_bgp99extrapolation1_SOURCES = bgp99extrapolation1.cc
nnc_bgp99extrapolation1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_bhrz03widening1_SOURCES = bhrz03widening1.cc
nnc_bhrz03widening1_CXXFLAGS = $(DERIVED_CXXFLAGS)
nnc_bhrz03widening2_SOURCES = bhrz03widening2.cc
nnc_bhrz03widening2_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_bounded1_SOURCES = bounded1.cc
nnc_bounded1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_boundedaffineimage1_SOURCES = boundedaffineimage1.cc
nnc_boundedaffineimage1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_boundedaffinepreimage1_SOURCES = boundedaffinepreimage1.cc
nnc_boundedaffinepreimage1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_boundedbhrz03extrapolation1_SOURCES = boundedbhrz03extrapolation1.cc
nnc_boundedbhrz03extrapolation1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_boundedh79extrapolation1_SOURCES = boundedh79extrapolation1.cc
nnc_boundedh79extrapolation1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_bounds1_SOURCES = bounds1.cc
nnc_bounds1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_concatenate1_SOURCES = concatenate1.cc
nnc_concatenate1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_congruences1_SOURCES = congruences1.cc
nnc_congruences1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_constrains1_SOURCES = constrains1.cc
nnc_constrains1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_constraints1_SOURCES = constraints1.cc
nnc_constraints1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_contains1_SOURCES = contains1.cc
nnc_contains1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_containsintegerpoint1_SOURCES = containsintegerpoint1.cc
nnc_containsintegerpoint1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_disjoint1_SOURCES = disjoint1.cc
nnc_disjoint1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_dropsomenonintegerpoints1_SOURCES = dropsomenonintegerpoints1.cc
nnc_dropsomenonintegerpoints1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_empty1_SOURCES = empty1.cc
nnc_empty1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_equals1_SOURCES = equals1.cc
nnc_equals1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_exceptions1_SOURCES = exceptions1.cc
nnc_exceptions1_CXXFLAGS = $(DERIVED_CXXFLAGS)
nnc_exceptions3_SOURCES = exceptions3.cc
nnc_exceptions3_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_expandspacedim1_SOURCES = expandspacedim1.cc
nnc_expandspacedim1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_foldspacedims1_SOURCES = foldspacedims1.cc
nnc_foldspacedims1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_frombdshape1_SOURCES = frombdshape1.cc
nnc_frombdshape1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_frombox1_SOURCES = frombox1.cc
nnc_frombox1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_fromgrid1_SOURCES = fromgrid1.cc
nnc_fromgrid1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_fromoctagonalshape1_SOURCES = fromoctagonalshape1.cc
nnc_fromoctagonalshape1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_generalizedaffineimage1_SOURCES = generalizedaffineimage1.cc
nnc_generalizedaffineimage1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_generalizedaffinepreimage1_SOURCES = generalizedaffinepreimage1.cc
nnc_generalizedaffinepreimage1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_generators1_SOURCES = generators1.cc
nnc_generators1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_geomcovers1_SOURCES = geomcovers1.cc
nnc_geomcovers1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_h79widening1_SOURCES = h79widening1.cc
nnc_h79widening1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_intersection1_SOURCES = intersection1.cc
nnc_intersection1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_simplifyusingcontext1_SOURCES = simplifyusingcontext1.cc
nnc_simplifyusingcontext1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_limitedbhrz03extrapolation1_SOURCES = limitedbhrz03extrapolation1.cc
nnc_limitedbhrz03extrapolation1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_limitedh79extrapolation1_SOURCES = limitedh79extrapolation1.cc
nnc_limitedh79extrapolation1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_linearpartition1_SOURCES = linearpartition1.cc
nnc_linearpartition1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_mapspacedims1_SOURCES = mapspacedims1.cc
nnc_mapspacedims1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_max_min1_SOURCES = max_min1.cc
nnc_max_min1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_mc91_SOURCES = mc91.cc
nnc_mc91_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_membytes1_SOURCES = membytes1.cc
nnc_membytes1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_minconstraints1_SOURCES = minconstraints1.cc
nnc_minconstraints1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_mingenerators1_SOURCES = mingenerators1.cc
nnc_mingenerators1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_onepoint_SOURCES = onepoint.cc
nnc_onepoint_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_permute_SOURCES = permute.cc
nnc_permute_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_polydifference1_SOURCES = polydifference1.cc
nnc_polydifference1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_polyhull1_SOURCES = polyhull1.cc
nnc_polyhull1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_polyhullifexact1_SOURCES = polyhullifexact1.cc
nnc_polyhullifexact1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_randphull1_SOURCES = randphull1.cc
nnc_randphull1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_relations1_SOURCES = relations1.cc
nnc_relations1_CXXFLAGS = $(DERIVED_CXXFLAGS)
nnc_relations2_SOURCES = relations2.cc
nnc_relations2_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_removespacedims1_SOURCES = removespacedims1.cc
nnc_removespacedims1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_smm1_SOURCES = smm1.cc
nnc_smm1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_timeelapse1_SOURCES = timeelapse1.cc
nnc_timeelapse1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_unconstrain1_SOURCES = unconstrain1.cc
nnc_unconstrain1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_universe1_SOURCES = universe1.cc
nnc_universe1_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_wrap1_SOURCES = wrap1.cc
nnc_wrap1_CXXFLAGS = $(DERIVED_CXXFLAGS)
nnc_wrap2_SOURCES = wrap2.cc
nnc_wrap2_CXXFLAGS = $(DERIVED_CXXFLAGS)

nnc_writepolyhedron1_SOURCES = writepolyhedron1.cc
nnc_writepolyhedron1_CXXFLAGS = $(DERIVED_CXXFLAGS)

TESTS = \
$(ORIGINAL_TESTS) \
$(DERIVED_TESTS)

XFAIL_TESTS =

check_PROGRAMS = $(TESTS) $(BUGS)

BUGS =

MOSTLYCLEANFILES = \
ascii_dump_load1.dat \
ascii_dump_load2.dat \
ascii_dump_load3.dat \
nnc_ascii_dump_load1.dat \
nnc_ascii_dump_load2.dat \
writegensys1.dat \
writepolyhedron1.dat \
writepolyhedron2.dat

$(top_builddir)/utils/libppl_utils.a:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/utils libppl_utils.a

$(top_builddir)/tests/libppl_tests.a:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/tests libppl_tests.a

$(top_builddir)/src/libppl.la:
	$(AM_V_at)$(MAKE) $(AM_MAKEFLAGS) -C $(top_builddir)/src libppl.la

ORIGINAL_TESTS += extrapolationdimension1
extrapolationdimension1_SOURCES = extrapolationdimension1.cc

ORIGINAL_TESTS += boundedaffineimageempty1
boundedaffineimageempty1_SOURCES = boundedaffineimageempty1.cc

ORIGINAL_TESTS += affinepreimagepending1
affinepreimagepending1_SOURCES = affinepreimagepending1.cc

ORIGINAL_TESTS += loadstatus1
loadstatus1_SOURCES = loadstatus1.cc

ORIGINAL_TESTS += recycledsystems1
recycledsystems1_SOURCES = recycledsystems1.cc

ORIGINAL_TESTS += facetcontacthulls1
facetcontacthulls1_SOURCES = facetcontacthulls1.cc

ORIGINAL_TESTS += querydimensioncontracts1
querydimensioncontracts1_SOURCES = querydimensioncontracts1.cc

ORIGINAL_TESTS += systemidentity1
systemidentity1_SOURCES = systemidentity1.cc

ORIGINAL_TESTS += rowdiagnostics1
rowdiagnostics1_SOURCES = rowdiagnostics1.cc

ORIGINAL_TESTS += recycledrejections1
recycledrejections1_SOURCES = recycledrejections1.cc

ORIGINAL_TESTS += pendinggeneratorpreimages1
pendinggeneratorpreimages1_SOURCES = pendinggeneratorpreimages1.cc

ORIGINAL_TESTS += zerodimensionprojection1
zerodimensionprojection1_SOURCES = zerodimensionprojection1.cc

ORIGINAL_TESTS += limitedwideningfunctors1
limitedwideningfunctors1_SOURCES = limitedwideningfunctors1.cc

ORIGINAL_TESTS += pendingpositiveflow1
pendingpositiveflow1_SOURCES = pendingpositiveflow1.cc

if ENABLE_STATIC
ORIGINAL_TESTS += cacheordering1
cacheordering1_SOURCES = cacheordering1.cc ../polyhedroncachefixture.hh \
  ../boxallocationfixture.hh
cacheordering1_LDFLAGS = -static
endif ENABLE_STATIC

TESTS += rankingpairs1
rankingpairs1_SOURCES = rankingpairs1.cc

ORIGINAL_TESTS += saturationreuse1
saturationreuse1_SOURCES = saturationreuse1.cc

ORIGINAL_TESTS += saturationgroups1
saturationgroups1_SOURCES = saturationgroups1.cc

if ENABLE_STATIC
ORIGINAL_TESTS += saturationgroupsfailure1
saturationgroupsfailure1_SOURCES = saturationgroupsfailure1.cc ../throw_on_allocation.hh
saturationgroupsfailure1_LDFLAGS = -static
endif ENABLE_STATIC

ORIGINAL_TESTS += timeelapsegenerators1
timeelapsegenerators1_SOURCES = timeelapsegenerators1.cc

ORIGINAL_TESTS += minkowskisum1
minkowskisum1_SOURCES = minkowskisum1.cc

ORIGINAL_TESTS += hpw01extrapolation1
hpw01extrapolation1_SOURCES = hpw01extrapolation1.cc

ORIGINAL_TESTS += chvatalcuts1
chvatalcuts1_SOURCES = chvatalcuts1.cc

ORIGINAL_TESTS += hh95extrapolation1
hh95extrapolation1_SOURCES = hh95extrapolation1.cc

ORIGINAL_TESTS += selectedinteger1
selectedinteger1_SOURCES = selectedinteger1.cc

TESTS += polyhedralenvelope1 joinsupport1
polyhedralenvelope1_SOURCES = polyhedralenvelope1.cc joins_test.hh
joinsupport1_SOURCES = joinsupport1.cc joinsupport1_impl.cc joinsupport1_test.hh

TESTS += polyhedralweakjoin1
polyhedralweakjoin1_SOURCES = polyhedralweakjoin1.cc joins_test.hh

if ENABLE_STATIC
TESTS += joinfailure1
joinfailure1_SOURCES = joinfailure1.cc joins_test.hh ../throw_on_allocation.hh
joinfailure1_LDFLAGS = -static
endif ENABLE_STATIC

TESTS += constraintprojection1 constraintprojectionpolicy1
constraintprojection1_SOURCES = constraintprojection1.cc projection_test.hh
constraintprojectionpolicy1_SOURCES = constraintprojectionpolicy1.cc projection_test.hh
if ENABLE_STATIC
TESTS += constraintprojectionfailure1
constraintprojectionfailure1_SOURCES = constraintprojectionfailure1.cc projection_test.hh ../throw_on_allocation.hh
constraintprojectionfailure1_LDFLAGS = -static
endif ENABLE_STATIC

TESTS += coupledprojection1 coupledprojectionpolicy1
coupledprojection1_SOURCES = coupledprojection1.cc coupledprojection_test.hh projection_test.hh
coupledprojectionpolicy1_SOURCES = coupledprojectionpolicy1.cc coupledprojection_test.hh projection_test.hh
if ENABLE_STATIC
TESTS += coupledprojectionfailure1
coupledprojectionfailure1_SOURCES = coupledprojectionfailure1.cc coupledprojection_test.hh projection_test.hh ../throw_on_allocation.hh
coupledprojectionfailure1_LDFLAGS = -static
endif ENABLE_STATIC

TESTS += advancedprojection1 advancedprojectionpolicy1
advancedprojection1_SOURCES = advancedprojection1.cc advancedprojection_test.hh projection_test.hh
advancedprojectionpolicy1_SOURCES = advancedprojectionpolicy1.cc advancedprojection_test.hh projection_test.hh
if ENABLE_STATIC
TESTS += advancedprojectionfailure1
advancedprojectionfailure1_SOURCES = advancedprojectionfailure1.cc advancedprojection_test.hh projection_test.hh ../throw_on_allocation.hh
advancedprojectionfailure1_LDFLAGS = -static
endif ENABLE_STATIC

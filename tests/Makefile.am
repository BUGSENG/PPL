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

AUTOMAKE_OPTIONS = subdir-objects

SUBDIRS = \
. \
Concrete_Expression \
CO_Tree \
PIP_Problem \
Powerset \
Partially_Reduced_Product \
Box \
MIP_Problem \
Octagonal_Shape \
BD_Shape \
Polyhedron \
Grid \
Watchdog

AM_CPPFLAGS = -I$(top_builddir)/src -I$(top_srcdir)/src @extra_includes@

include $(top_srcdir)/tests/test_driver.am


TESTS = fpu1 fpu_c_main float1 coefficient1 coefficient2 coefficient4 \
  cstreambuf1 longdouble1 \
  initialization1 initialization2 expressiontype1 version1 pendinglist1 \
  variable1 variable2 variablesset1 variablesset2 \
  ocaml_integer_conversion1 ocaml_integer_conversion32 \
  bitrowprefix1 bitmatrixmemory1 dbmatrixgrowth1 partialfunction1 partialfunction2 \
  floatingarithmetic1 mixedboundary1 \
  linearexpressionalias1 linearformstorage1 linearexpression1 \
  linearexpressionspec1 linearexpressionbranches1 \
  checkedint1 numberinput1 rationalnumerics1 \
  denserow1 sparserow1 matrix1 linearsystem1 \
  constraintspec1 congruencespec1 generatorspec1 generatorbranches1 \
  gridgeneratorspec1 numericprotocols1 integerconversionspec1 \
  floatingconversionspec1 floatingtointegerspec1 \
  unboundedintegerconversionspec1 rowstoragespec1 \
  floatingclassificationspec1 floatingunaryspec1 matrixspec1 rowstoragebranches1 \
  nativefloatingconversionspec1 linearsystemspec1 bitrowspec1 gridgeneratorbranches1 \
  floatingarithmeticspec1 linearsystemalgorithmsspec1 linearsystembranches1 \
  squarerootspec1 floatingdyadicspec1 \
  bitmatrixspec1 relationvaluesspec1 \
  floatingresiduesspec1 swappingsortspec1 scalarproductsspec1 \
  swappingvectorspec1 unboundedintegerarithmeticspec1 unboundedintegerfunctionspec1 floatingaccumulationspec1 \
  intervalinfospec1 \
  numerictextspec1 iteratoradaptersspec1 \
  embeddedlistsspec1 embeddedlistlegacy1 dbrowspec1 dbrowlegacy1 boxstatusspec1 intervalcutoffspec1 \
  numericpoliciesspec1 checkedscalarsspec1 \
  dbmatrixspec1 ormatrixspec1 dbrowswaplegacy1 scalarasciispec1 scalarorderingspec1 intervalconversionspec1 \
  numericlimitsspec1 ormatrixoperationsspec1 pendinglistspec1 handlerspec1 timespec1 timedeathlegacy1 intervalvaluesspec1 intervalintegerspec1 nativeintegerarithmeticspec1 nativeintegerunaryspec1 \
  intervalsetsspec1 intervalrefinementspec1 nativeintegerdyadicspec1 nativeintegerfunctionspec1 thresholdwatcherspec1 thresholdwatcherlegacy1 weightwatchspec1 weightwatchlegacy1 \
  atomicwatchdogspec1 \
  swi_coefficient_conversion1 \
  swi_coefficient_conversion_legacy check_noisy_driver.sh
check_PROGRAMS = fpu1 fpu_c_main float1 coefficient1 coefficient2 coefficient4 \
  cstreambuf1 longdouble1 \
  initialization1 initialization2 expressiontype1 version1 pendinglist1 \
  variable1 variable2 variablesset1 variablesset2 \
  ocaml_integer_conversion1 ocaml_integer_conversion32 \
  bitrowprefix1 bitmatrixmemory1 dbmatrixgrowth1 partialfunction1 partialfunction2 \
  floatingarithmetic1 mixedboundary1 \
  linearexpressionalias1 linearformstorage1 linearexpression1 \
  linearexpressionspec1 linearexpressionbranches1 \
  checkedint1 numberinput1 rationalnumerics1 \
  denserow1 sparserow1 matrix1 linearsystem1 \
  constraintspec1 congruencespec1 generatorspec1 generatorbranches1 \
  gridgeneratorspec1 numericprotocols1 integerconversionspec1 \
  floatingconversionspec1 floatingtointegerspec1 \
  unboundedintegerconversionspec1 rowstoragespec1 \
  floatingclassificationspec1 floatingunaryspec1 matrixspec1 rowstoragebranches1 \
  nativefloatingconversionspec1 linearsystemspec1 bitrowspec1 gridgeneratorbranches1 \
  floatingarithmeticspec1 linearsystemalgorithmsspec1 linearsystembranches1 \
  squarerootspec1 floatingdyadicspec1 \
  bitmatrixspec1 relationvaluesspec1 \
  floatingresiduesspec1 swappingsortspec1 scalarproductsspec1 \
  swappingvectorspec1 unboundedintegerarithmeticspec1 unboundedintegerfunctionspec1 floatingaccumulationspec1 \
  intervalinfospec1 \
  numerictextspec1 iteratoradaptersspec1 \
  embeddedlistsspec1 embeddedlistlegacy1 dbrowspec1 dbrowlegacy1 boxstatusspec1 intervalcutoffspec1 \
  numericpoliciesspec1 checkedscalarsspec1 \
  dbmatrixspec1 ormatrixspec1 dbrowswaplegacy1 scalarasciispec1 scalarorderingspec1 intervalconversionspec1 \
  numericlimitsspec1 ormatrixoperationsspec1 pendinglistspec1 handlerspec1 timespec1 timedeathlegacy1 intervalvaluesspec1 intervalintegerspec1 nativeintegerarithmeticspec1 nativeintegerunaryspec1 \
  intervalsetsspec1 intervalrefinementspec1 nativeintegerdyadicspec1 nativeintegerfunctionspec1 thresholdwatcherspec1 thresholdwatcherlegacy1 weightwatchspec1 weightwatchlegacy1 \
  atomicwatchdogspec1 \
  swi_coefficient_conversion1 \
  swi_coefficient_conversion_legacy
TEST_EXTENSIONS = .pl .cc .py .sh
SH_LOG_COMPILER = $(SHELL)
SH_LOG_DRIVER = $(LOG_DRIVER)
if HAVE_PYTHON3
TESTS += nodiscard1.cc check_test_capabilities.py
PY_LOG_COMPILER = $(PYTHON3)
PY_LOG_DRIVER = $(LOG_DRIVER)
CC_LOG_COMPILER = $(PYTHON3) $(srcdir)/check_nodiscard.py
AM_CC_LOG_FLAGS = --cxx="$(CXX)" \
  --cppflags="-I$(top_builddir)/src $(CPPFLAGS) @extra_includes@" \
  --cxxflags="$(AM_CXXFLAGS) $(CXXFLAGS)"
CC_LOG_DRIVER = $(LOG_DRIVER)
endif HAVE_PYTHON3
EXTRA_DIST = nodiscard1.cc check_nodiscard.py checked_test_conversions.hh
EXTRA_DIST += test_sanitizers.hh
# Client view of the generated header: warnings and language-mode checks.
TESTS += check_client_header_diagnostics.sh
EXTRA_DIST += check_client_header_diagnostics.sh
AM_TESTS_ENVIRONMENT += PPL_CLIENT_CXX='$(CXX)' \
  PPL_CLIENT_CPPFLAGS='-I$(top_builddir)/src $(CPPFLAGS) @extra_includes@'; \
  export PPL_CLIENT_CXX PPL_CLIENT_CPPFLAGS;
if HAVE_PERL
TESTS += git2cl1.pl
PL_LOG_COMPILER = $(PERL)
PL_LOG_DRIVER = $(LOG_DRIVER)
endif
TESTS += commonhelpersspec1 portablebitsspec1 checkedsumsspec1 rawnumericspec1
check_PROGRAMS += commonhelpersspec1 portablebitsspec1 checkedsumsspec1 rawnumericspec1
commonhelpersspec1_SOURCES = commonhelpersspec1.cc
commonhelpersspec1_LDADD = $(float1_LDADD)
portablebitsspec1_SOURCES = portablebitsspec1.cc
portablebitsspec1_LDADD = $(fpu1_LDADD)
checkedsumsspec1_SOURCES = checkedsumsspec1.cc
checkedsumsspec1_LDADD = $(float1_LDADD)
rawnumericspec1_SOURCES = rawnumericspec1.cc
rawnumericspec1_LDADD = $(float1_LDADD)

TESTS += floatinghelpersspec1 fpunonespec1
check_PROGRAMS += floatinghelpersspec1 fpunonespec1
floatinghelpersspec1_SOURCES = floatinghelpersspec1.cc
floatinghelpersspec1_LDADD = $(float1_LDADD)
fpunonespec1_SOURCES = fpunonespec1.cc
fpunonespec1_LDADD = $(fpu1_LDADD)

fpu1_SOURCES = fpu1.cc
fpu1_LDADD = $(top_builddir)/src/libppl.la @extra_libraries@

# Manual-lifetime tests must not link a helper with automatic initialization.
initialization1_SOURCES = initialization1.cc
initialization1_LDADD = $(fpu1_LDADD)
initialization2_SOURCES = initialization2.cc initialization2_aux.cc initialization2_aux.hh
initialization2_LDADD = $(fpu1_LDADD)

# Complete replacement-new/delete observations require static library binding.
if ENABLE_STATIC
TESTS += initialization3 initialization4 linearexpressionfailure1
check_PROGRAMS += initialization3 initialization4 linearexpressionfailure1
initialization3_SOURCES = initialization3.cc
initialization3_LDADD = $(fpu1_LDADD)
initialization3_LDFLAGS = -static
initialization4_SOURCES = initialization3.cc initialization4.cc \
  initialization_rounding_failure.hh
initialization4_CPPFLAGS = $(AM_CPPFLAGS) -DPPL_TEST_ROUNDING_FAILURE
initialization4_LDADD = $(fpu1_LDADD)
initialization4_LDFLAGS = -static
linearexpressionfailure1_SOURCES = linearexpressionfailure1.cc
linearexpressionfailure1_LDADD = $(fpu1_LDADD)
linearexpressionfailure1_LDFLAGS = -static
endif ENABLE_STATIC

expressiontype1_SOURCES = expressiontype1.cc
expressiontype1_LDADD = $(fpu1_LDADD)

pendinglist1_SOURCES = pendinglist1.cc
pendinglist1_LDADD = $(fpu1_LDADD)

fpu_c_main_SOURCES = fpu_c_main.c fpu_c_helper.cc
# Keep library initialization from changing the startup floating-point flags.
fpu_c_main_LDADD =

float1_SOURCES = float1.cc
float1_LDADD = libppl_tests.a $(top_builddir)/src/libppl.la @extra_libraries@

coefficient1_SOURCES = coefficient1.cc
coefficient1_LDADD = libppl_tests.a $(top_builddir)/src/libppl.la @extra_libraries@
coefficient2_SOURCES = coefficient2.cc
coefficient2_LDADD = $(fpu1_LDADD)
coefficient4_SOURCES = coefficient4.cc
coefficient4_LDADD = $(fpu1_LDADD)
rationalnumerics1_SOURCES = rationalnumerics1.cc
rationalnumerics1_LDADD = $(fpu1_LDADD)
numericprotocols1_SOURCES = numericprotocols1.cc
numericprotocols1_LDADD = $(fpu1_LDADD)
integerconversionspec1_SOURCES = integerconversionspec1.cc
integerconversionspec1_LDADD = $(fpu1_LDADD)
floatingconversionspec1_SOURCES = floatingconversionspec1.cc
floatingconversionspec1_LDADD = $(fpu1_LDADD)
floatingtointegerspec1_SOURCES = floatingtointegerspec1.cc
floatingtointegerspec1_LDADD = $(fpu1_LDADD)
unboundedintegerconversionspec1_SOURCES = unboundedintegerconversionspec1.cc
unboundedintegerconversionspec1_LDADD = $(fpu1_LDADD)
rowstoragespec1_SOURCES = rowstoragespec1.cc
rowstoragespec1_LDADD = $(float1_LDADD)
floatingclassificationspec1_SOURCES = floatingclassificationspec1.cc
floatingclassificationspec1_LDADD = $(fpu1_LDADD)
floatingunaryspec1_SOURCES = floatingunaryspec1.cc
floatingunaryspec1_LDADD = $(fpu1_LDADD)
rowstoragebranches1_SOURCES = rowstoragebranches1.cc
rowstoragebranches1_LDADD = $(float1_LDADD)
nativefloatingconversionspec1_SOURCES = nativefloatingconversionspec1.cc
nativefloatingconversionspec1_LDADD = $(fpu1_LDADD)
floatingarithmeticspec1_SOURCES = floatingarithmeticspec1.cc
floatingarithmeticspec1_LDADD = $(fpu1_LDADD)
squarerootspec1_SOURCES = squarerootspec1.cc
squarerootspec1_LDADD = $(fpu1_LDADD)
floatingdyadicspec1_SOURCES = floatingdyadicspec1.cc
floatingdyadicspec1_LDADD = $(fpu1_LDADD)
linearsystemspec1_SOURCES = linearsystemspec1.cc
linearsystemspec1_LDADD = $(float1_LDADD)
linearsystemalgorithmsspec1_SOURCES = linearsystemalgorithmsspec1.cc
linearsystemalgorithmsspec1_LDADD = $(float1_LDADD)
linearsystembranches1_SOURCES = linearsystembranches1.cc
linearsystembranches1_LDADD = $(float1_LDADD)
bitmatrixspec1_SOURCES = bitmatrixspec1.cc
bitmatrixspec1_LDADD = $(fpu1_LDADD)
relationvaluesspec1_SOURCES = relationvaluesspec1.cc
relationvaluesspec1_LDADD = $(fpu1_LDADD)
floatingresiduesspec1_SOURCES = floatingresiduesspec1.cc
floatingresiduesspec1_LDADD = $(fpu1_LDADD)
swappingsortspec1_SOURCES = swappingsortspec1.cc
swappingsortspec1_LDADD = $(fpu1_LDADD)
scalarproductsspec1_SOURCES = scalarproductsspec1.cc
scalarproductsspec1_LDADD = $(float1_LDADD)
swappingvectorspec1_SOURCES = swappingvectorspec1.cc
swappingvectorspec1_LDADD = $(fpu1_LDADD)
unboundedintegerarithmeticspec1_SOURCES = unboundedintegerarithmeticspec1.cc
unboundedintegerarithmeticspec1_LDADD = $(fpu1_LDADD)
unboundedintegerfunctionspec1_SOURCES = unboundedintegerfunctionspec1.cc
unboundedintegerfunctionspec1_LDADD = $(fpu1_LDADD)
floatingaccumulationspec1_SOURCES = floatingaccumulationspec1.cc
floatingaccumulationspec1_LDADD = $(fpu1_LDADD)
intervalinfospec1_SOURCES = intervalinfospec1.cc
intervalinfospec1_LDADD = $(fpu1_LDADD)
numerictextspec1_SOURCES = numerictextspec1.cc
numerictextspec1_LDADD = $(fpu1_LDADD)
iteratoradaptersspec1_SOURCES = iteratoradaptersspec1.cc
iteratoradaptersspec1_LDADD = $(fpu1_LDADD)
embeddedlistsspec1_SOURCES = embeddedlistsspec1.cc
embeddedlistsspec1_LDADD = $(fpu1_LDADD)
embeddedlistlegacy1_SOURCES = embeddedlistlegacy1.cc
embeddedlistlegacy1_LDADD = $(fpu1_LDADD)
dbrowspec1_SOURCES = dbrowspec1.cc
dbrowspec1_LDADD = $(float1_LDADD)
dbrowlegacy1_SOURCES = dbrowlegacy1.cc
dbrowlegacy1_LDADD = $(float1_LDADD)
boxstatusspec1_SOURCES = boxstatusspec1.cc
boxstatusspec1_LDADD = $(fpu1_LDADD)
intervalcutoffspec1_SOURCES = intervalcutoffspec1.cc
intervalcutoffspec1_LDADD = $(fpu1_LDADD)
numericpoliciesspec1_SOURCES = numericpoliciesspec1.cc
numericpoliciesspec1_LDADD = $(fpu1_LDADD)
checkedscalarsspec1_SOURCES = checkedscalarsspec1.cc
checkedscalarsspec1_LDADD = $(fpu1_LDADD)
dbmatrixspec1_SOURCES = dbmatrixspec1.cc
dbmatrixspec1_LDADD = $(float1_LDADD)
ormatrixspec1_SOURCES = ormatrixspec1.cc
ormatrixspec1_LDADD = $(float1_LDADD)
dbrowswaplegacy1_SOURCES = dbrowswaplegacy1.cc dbrow_throwing_number.hh
dbrowswaplegacy1_LDADD = $(float1_LDADD)
scalarasciispec1_SOURCES = scalarasciispec1.cc
scalarasciispec1_LDADD = $(fpu1_LDADD)
scalarorderingspec1_SOURCES = scalarorderingspec1.cc
scalarorderingspec1_LDADD = $(fpu1_LDADD)
intervalconversionspec1_SOURCES = intervalconversionspec1.cc
intervalconversionspec1_LDADD = $(fpu1_LDADD)
numericlimitsspec1_SOURCES = numericlimitsspec1.cc
numericlimitsspec1_LDADD = $(fpu1_LDADD)
ormatrixoperationsspec1_SOURCES = ormatrixoperationsspec1.cc
ormatrixoperationsspec1_LDADD = $(float1_LDADD)
pendinglistspec1_SOURCES = pendinglistspec1.cc
pendinglistspec1_LDADD = $(fpu1_LDADD)
handlerspec1_SOURCES = handlerspec1.cc
handlerspec1_LDADD = $(fpu1_LDADD)
timespec1_SOURCES = timespec1.cc
timespec1_LDADD = $(fpu1_LDADD)
timedeathlegacy1_SOURCES = timedeathlegacy1.cc timedeathlegacy1_time.cc
timedeathlegacy1_LDADD = $(fpu1_LDADD)
intervalvaluesspec1_SOURCES = intervalvaluesspec1.cc
intervalvaluesspec1_LDADD = $(fpu1_LDADD)
intervalintegerspec1_SOURCES = intervalintegerspec1.cc
intervalintegerspec1_LDADD = $(fpu1_LDADD)
nativeintegerarithmeticspec1_SOURCES = nativeintegerarithmeticspec1.cc
nativeintegerarithmeticspec1_LDADD = $(fpu1_LDADD)
nativeintegerunaryspec1_SOURCES = nativeintegerunaryspec1.cc
nativeintegerunaryspec1_LDADD = $(fpu1_LDADD)
intervalsetsspec1_SOURCES = intervalsetsspec1.cc
intervalsetsspec1_LDADD = $(fpu1_LDADD)
intervalrefinementspec1_SOURCES = intervalrefinementspec1.cc
intervalrefinementspec1_LDADD = $(fpu1_LDADD)
nativeintegerdyadicspec1_SOURCES = nativeintegerdyadicspec1.cc
nativeintegerdyadicspec1_LDADD = $(fpu1_LDADD)
nativeintegerfunctionspec1_SOURCES = nativeintegerfunctionspec1.cc
nativeintegerfunctionspec1_LDADD = $(fpu1_LDADD)
thresholdwatcherspec1_SOURCES = thresholdwatcherspec1.cc thresholdwatcherlegacy1_handler.cc
thresholdwatcherspec1_LDADD = $(float1_LDADD)
thresholdwatcherlegacy1_SOURCES = thresholdwatcherlegacy1.cc thresholdwatcherlegacy1_handler.cc
thresholdwatcherlegacy1_LDADD = $(float1_LDADD)
weightwatchspec1_SOURCES = weightwatchspec1.cc
weightwatchspec1_LDADD = $(float1_LDADD)
weightwatchlegacy1_SOURCES = weightwatchlegacy1.cc
weightwatchlegacy1_LDADD = $(float1_LDADD)
atomicwatchdogspec1_SOURCES = atomicwatchdogspec1.cc
atomicwatchdogspec1_LDADD = $(float1_LDADD)
bitrowspec1_SOURCES = bitrowspec1.cc
bitrowspec1_LDADD = $(fpu1_LDADD)
gridgeneratorbranches1_SOURCES = gridgeneratorbranches1.cc
gridgeneratorbranches1_LDADD = $(float1_LDADD)
matrixspec1_SOURCES = matrixspec1.cc
matrixspec1_LDADD = $(float1_LDADD)

version1_SOURCES = version1.cc
version1_LDADD = $(float1_LDADD)

cstreambuf1_SOURCES = cstreambuf1.cc
cstreambuf1_LDADD = $(float1_LDADD)

longdouble1_SOURCES = longdouble1.cc
longdouble1_LDADD = libppl_tests.a $(top_builddir)/src/libppl.la @extra_libraries@

ocaml_integer_conversion1_SOURCES = ocaml_integer_conversion1.cc
ocaml_integer_conversion1_LDADD = \
  libppl_tests.a $(top_builddir)/src/libppl.la @extra_libraries@

ocaml_integer_conversion32_SOURCES = ocaml_integer_conversion1.cc
ocaml_integer_conversion32_CPPFLAGS = $(AM_CPPFLAGS) -DPPL_OCAML_TEST_BITS=32
ocaml_integer_conversion32_LDADD = \
  libppl_tests.a $(top_builddir)/src/libppl.la @extra_libraries@

bitrowprefix1_SOURCES = bitrowprefix1.cc
bitrowprefix1_LDADD = $(float1_LDADD)
bitmatrixmemory1_SOURCES = bitmatrixmemory1.cc bitmatrixmemory1_impl.cc
bitmatrixmemory1_LDADD = $(float1_LDADD)
dbmatrixgrowth1_SOURCES = dbmatrixgrowth1.cc dbrow_throwing_number.hh
dbmatrixgrowth1_LDADD = $(float1_LDADD)
partialfunction1_SOURCES = partialfunction1.cc
partialfunction1_LDADD = $(float1_LDADD)
partialfunction2_SOURCES = partialfunction2.cc
partialfunction2_LDADD = $(float1_LDADD)
variable1_SOURCES = variable1.cc
variable1_LDADD = $(float1_LDADD)
variable2_SOURCES = variable2.cc
variable2_LDADD = $(float1_LDADD)
variablesset1_SOURCES = variablesset1.cc
variablesset1_LDADD = $(float1_LDADD)
variablesset2_SOURCES = variablesset2.cc
variablesset2_LDADD = $(float1_LDADD)
floatingarithmetic1_SOURCES = floatingarithmetic1.cc
floatingarithmetic1_LDADD = $(float1_LDADD)
mixedboundary1_SOURCES = mixedboundary1.cc
mixedboundary1_LDADD = $(float1_LDADD)
# Keep replacement-new allocation sites bound inside each executable.
denserow1_SOURCES = denserow1.cc denserow1_dense_row.cc
denserow1_CPPFLAGS = $(AM_CPPFLAGS)
denserow1_LDADD = $(float1_LDADD)
sparserow1_SOURCES = sparserow1.cc
sparserow1_LDADD = $(float1_LDADD)
matrix1_SOURCES = matrix1.cc denserow1_dense_row.cc
matrix1_CPPFLAGS = $(AM_CPPFLAGS)
matrix1_LDADD = $(float1_LDADD)
linearsystem1_SOURCES = linearsystem1.cc
linearsystem1_LDADD = $(float1_LDADD)

linearexpression1_SOURCES = linearexpression1.cc
linearexpression1_LDADD = $(float1_LDADD)
linearexpressionspec1_SOURCES = linearexpressionspec1.cc
linearexpressionspec1_LDADD = $(float1_LDADD)
linearexpressionbranches1_SOURCES = linearexpressionbranches1.cc
linearexpressionbranches1_LDADD = $(float1_LDADD)
constraintspec1_SOURCES = constraintspec1.cc
constraintspec1_LDADD = $(float1_LDADD)
congruencespec1_SOURCES = congruencespec1.cc
congruencespec1_LDADD = $(float1_LDADD)
generatorspec1_SOURCES = generatorspec1.cc
generatorspec1_LDADD = $(float1_LDADD)
generatorbranches1_SOURCES = generatorbranches1.cc
generatorbranches1_LDADD = $(float1_LDADD)
gridgeneratorspec1_SOURCES = gridgeneratorspec1.cc
gridgeneratorspec1_LDADD = $(float1_LDADD)
checkedint1_SOURCES = checkedint1.cc
checkedint1_LDADD = $(float1_LDADD)
numberinput1_SOURCES = numberinput1.cc
numberinput1_LDADD = $(float1_LDADD)
linearexpressionalias1_SOURCES = linearexpressionalias1.cc
linearexpressionalias1_LDADD = $(float1_LDADD)
linearformstorage1_SOURCES = linearformstorage1.cc inactiveboundcodec.hh
linearformstorage1_LDADD = $(float1_LDADD)
swi_coefficient_conversion1_SOURCES = swi_coefficient_conversion1.cc
swi_coefficient_conversion1_LDADD = $(float1_LDADD)
swi_coefficient_conversion_legacy_SOURCES = swi_coefficient_conversion1.cc
swi_coefficient_conversion_legacy_CPPFLAGS = $(AM_CPPFLAGS) -DPLVERSION=50799
swi_coefficient_conversion_legacy_LDADD = $(float1_LDADD)

# Compile the optional startup verifier without changing runtime test setup.
check_LIBRARIES = libppl_tests.a libppl_arm_startup_lookup.a

libppl_arm_startup_lookup_a_SOURCES = armstartuplookup1.cc

libppl_tests_a_SOURCES = \
files.hh \
files.cc \
ppl_test.cc

LDADD = \
libppl_tests.a \
$(top_builddir)/src/libppl.la \
@extra_libraries@

noinst_HEADERS = \
compoundaffinefixture.hh \
fpu_gradual_underflow.hh \
floatingtestoracle.hh \
ppl_test.hh \
throw_on_allocation.hh \
Random_Number_Generator_defs.hh \
Random_Number_Generator_inlines.hh \
Random_Number_Generator_types.hh

EXTRA_DIST += rationalreference.hh generatorconstructionfixture.hh coordinatemappingfixture.hh valgrind_suppressions check_noisy_driver.sh ppl_test_driver.sh git2cl1.pl \
  $(top_srcdir)/test-driver partialfunction3.cc coordinates1.cc coefficient3.cc \
  linearexpressionpublic1.cc constraintpublic1.cc congruencepublic1.cc \
  generatorpublic1.cc gridgeneratorpublic1.cc numericpublic1.cc thresholdwatcherpublic1.cc watchdogpublic1.cc \
  linearformpublic1.cc boxpublic1.cc expressionpublic1.cc ownedexpressionpublic1.cc boxaffinepublic1.cc boxqueriespublic1.cc \
  boxconvergencepublic1.cc boxnormalizationpublic1.cc \
  wrappingpublic1.cc boxconversionspublic1.cc boxdistancespublic1.cc \
  bdshapevaluespublic1.cc bdshapeconversionspublic1.cc \
  bdshapeoperationspublic1.cc bdshapecoordinatespublic1.cc \
  bdshapeaffinepublic1.cc bdshapeconvergencepublic1.cc \
  bdshapeevolutionpublic1.cc bdshapefiltertextpublic1.cc \
  bdshapedistancepublic1.cc octagonalshapevaluespublic1.cc \
  octagonalshapeconversionspublic1.cc octagonalshapeoperationspublic1.cc

if BUILD_CXX_INTERFACE

if THREAD_SAFE
thread_safe_installed_clients = threadsafe
else
thread_safe_installed_clients =
endif

installcheck-local:
	$(AM_V_at)test -f "$(DESTDIR)$(includedir)/ppl.hh"
	$(AM_V_at)ppl_found=no; for ppl_suffix in a so dylib sl dll.a lib; do \
	  test ! -f "$(DESTDIR)$(libdir)/libppl.$$ppl_suffix" || ppl_found=yes; \
	done; test "$$ppl_found" = yes || { \
	  echo "Missing installed libppl in $(DESTDIR)$(libdir)" >&2; exit 1; }
	$(AM_V_at)for ppl_client in partialfunction coordinates coordinates-manual coefficient \
	    linearexpression linearexpression-manual constraint constraint-manual \
	    congruence congruence-manual generator generator-manual \
	    gridgenerator gridgenerator-manual numeric numeric-manual \
	    thresholdwatcher thresholdwatcher-manual watchdog watchdog-manual \
	    linearform linearform-manual box box-manual expression expression-manual \
	    ownedexpression ownedexpression-manual \
	    boxaffine boxaffine-manual boxqueries boxqueries-manual \
	    boxconvergence boxconvergence-manual \
	    boxnormalization boxnormalization-manual \
	    boxstate \
	    wrapping wrapping-manual boxconversions boxconversions-manual \
	    boxdistances boxdistances-manual \
	    bdshapevalues bdshapevalues-manual \
	    bdshapeconversions bdshapeconversions-manual \
	    bdshapeoperations bdshapeoperations-manual \
	    bdshapecoordinates bdshapecoordinates-manual \
	    bdshapeaffine bdshapeaffine-manual \
	    bdshapeconvergence bdshapeconvergence-manual \
	    bdshapeevolution bdshapeevolution-manual \
	    octagonalshapecoordinates octagonalshapecoordinates-manual \
	    octagonalshapeaffine octagonalshapeaffine-manual \
	    octagonalshapeconvergence octagonalshapeconvergence-manual \
	    octagonalshapeevolution octagonalshapeevolution-manual \
	    octagonalshapedistance octagonalshapedistance-manual \
	    octagonalshapetextmemory octagonalshapetextmemory-manual \
	    octagonalshapeintervalexport octagonalshapeintervalexport-manual \
	    octagonalshapeintervalform octagonalshapeintervalform-manual \
	    bdshapefiltertext bdshapefiltertext-manual \
	    bdshapedistance bdshapedistance-manual \
	    octagonalshapevalues octagonalshapevalues-manual \
	    octagonalshapeconversions octagonalshapeconversions-manual \
	    octagonalshapeoperations octagonalshapeoperations-manual \
	    $(thread_safe_installed_clients); do \
	  ppl_client_cppflags=; \
	  case $$ppl_client in \
	    threadsafe) ppl_client_source=threadsafepublic1.cc ;; \
	    partialfunction) ppl_client_source=partialfunction3.cc ;; \
	    coefficient) ppl_client_source=coefficient3.cc ;; \
	    linearexpression) ppl_client_source=linearexpressionpublic1.cc ;; \
	    linearexpression-manual) ppl_client_source=linearexpressionpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    constraint) ppl_client_source=constraintpublic1.cc ;; \
	    constraint-manual) ppl_client_source=constraintpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    congruence) ppl_client_source=congruencepublic1.cc ;; \
	    congruence-manual) ppl_client_source=congruencepublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    generator) ppl_client_source=generatorpublic1.cc ;; \
	    generator-manual) ppl_client_source=generatorpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    gridgenerator) ppl_client_source=gridgeneratorpublic1.cc ;; \
	    gridgenerator-manual) ppl_client_source=gridgeneratorpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    numeric) ppl_client_source=numericpublic1.cc ;; \
	    numeric-manual) ppl_client_source=numericpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    thresholdwatcher) ppl_client_source=thresholdwatcherpublic1.cc ;; \
	    thresholdwatcher-manual) ppl_client_source=thresholdwatcherpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    watchdog) ppl_client_source=watchdogpublic1.cc ;; \
	    watchdog-manual) ppl_client_source=watchdogpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    linearform) ppl_client_source=linearformpublic1.cc ;; \
	    linearform-manual) ppl_client_source=linearformpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    box) ppl_client_source=boxpublic1.cc ;; \
	    box-manual) ppl_client_source=boxpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    expression) ppl_client_source=expressionpublic1.cc ;; \
	    expression-manual) ppl_client_source=expressionpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    ownedexpression) ppl_client_source=ownedexpressionpublic1.cc ;; \
	    ownedexpression-manual) ppl_client_source=ownedexpressionpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    boxaffine) ppl_client_source=boxaffinepublic1.cc ;; \
	    boxaffine-manual) ppl_client_source=boxaffinepublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    boxqueries) ppl_client_source=boxqueriespublic1.cc ;; \
	    boxqueries-manual) ppl_client_source=boxqueriespublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    boxconvergence) ppl_client_source=boxconvergencepublic1.cc ;; \
	    boxconvergence-manual) ppl_client_source=boxconvergencepublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    boxnormalization) ppl_client_source=boxnormalizationpublic1.cc ;; \
	    boxnormalization-manual) ppl_client_source=boxnormalizationpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    boxstate) ppl_client_source=boxstatepublic1.cc ;; \
	    wrapping) ppl_client_source=wrappingpublic1.cc ;; \
	    wrapping-manual) ppl_client_source=wrappingpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    boxconversions) ppl_client_source=boxconversionspublic1.cc ;; \
	    boxconversions-manual) ppl_client_source=boxconversionspublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    boxdistances) ppl_client_source=boxdistancespublic1.cc ;; \
	    boxdistances-manual) ppl_client_source=boxdistancespublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    bdshapevalues) ppl_client_source=bdshapevaluespublic1.cc ;; \
	    bdshapevalues-manual) ppl_client_source=bdshapevaluespublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    bdshapeconversions) ppl_client_source=bdshapeconversionspublic1.cc ;; \
	    bdshapeconversions-manual) ppl_client_source=bdshapeconversionspublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    bdshapeoperations) ppl_client_source=bdshapeoperationspublic1.cc ;; \
	    bdshapeoperations-manual) ppl_client_source=bdshapeoperationspublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    bdshapecoordinates) ppl_client_source=bdshapecoordinatespublic1.cc ;; \
	    bdshapecoordinates-manual) ppl_client_source=bdshapecoordinatespublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    bdshapeaffine) ppl_client_source=bdshapeaffinepublic1.cc ;; \
	    bdshapeaffine-manual) ppl_client_source=bdshapeaffinepublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    bdshapeconvergence) ppl_client_source=bdshapeconvergencepublic1.cc ;; \
	    bdshapeconvergence-manual) ppl_client_source=bdshapeconvergencepublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    bdshapeevolution) ppl_client_source=bdshapeevolutionpublic1.cc ;; \
	    bdshapeevolution-manual) ppl_client_source=bdshapeevolutionpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    octagonalshapecoordinates) ppl_client_source=octagonalshapecoordinatespublic1.cc ;; \
	    octagonalshapecoordinates-manual) ppl_client_source=octagonalshapecoordinatespublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    octagonalshapeaffine) ppl_client_source=octagonalshapeaffinepublic1.cc ;; \
	    octagonalshapeaffine-manual) ppl_client_source=octagonalshapeaffinepublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    octagonalshapeconvergence) ppl_client_source=octagonalshapeconvergencepublic1.cc ;; \
	    octagonalshapeconvergence-manual) ppl_client_source=octagonalshapeconvergencepublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    octagonalshapeevolution) ppl_client_source=octagonalshapeevolutionpublic1.cc ;; \
	    octagonalshapeevolution-manual) ppl_client_source=octagonalshapeevolutionpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    octagonalshapedistance) ppl_client_source=octagonalshapedistancepublic1.cc ;; \
	    octagonalshapedistance-manual) ppl_client_source=octagonalshapedistancepublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    octagonalshapetextmemory) ppl_client_source=octagonalshapetextmemorypublic1.cc ;; \
	    octagonalshapetextmemory-manual) ppl_client_source=octagonalshapetextmemorypublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    octagonalshapeintervalexport) ppl_client_source=octagonalshapeintervalexportpublic1.cc ;; \
	    octagonalshapeintervalexport-manual) ppl_client_source=octagonalshapeintervalexportpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    octagonalshapeintervalform) ppl_client_source=octagonalshapeintervalformpublic1.cc ;; \
	    octagonalshapeintervalform-manual) ppl_client_source=octagonalshapeintervalformpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    bdshapefiltertext) ppl_client_source=bdshapefiltertextpublic1.cc ;; \
	    bdshapefiltertext-manual) ppl_client_source=bdshapefiltertextpublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    bdshapedistance) ppl_client_source=bdshapedistancepublic1.cc ;; \
	    bdshapedistance-manual) ppl_client_source=bdshapedistancepublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    octagonalshapevalues) ppl_client_source=octagonalshapevaluespublic1.cc ;; \
	    octagonalshapevalues-manual) ppl_client_source=octagonalshapevaluespublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    octagonalshapeconversions) ppl_client_source=octagonalshapeconversionspublic1.cc ;; \
	    octagonalshapeconversions-manual) ppl_client_source=octagonalshapeconversionspublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    octagonalshapeoperations) ppl_client_source=octagonalshapeoperationspublic1.cc ;; \
	    octagonalshapeoperations-manual) ppl_client_source=octagonalshapeoperationspublic1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	    coordinates) ppl_client_source=coordinates1.cc ;; \
	    coordinates-manual) ppl_client_source=coordinates1.cc; \
	      ppl_client_cppflags=-DPPL_NO_AUTOMATIC_INITIALIZATION ;; \
	  esac; \
	  $(CXX) -I"$(DESTDIR)$(includedir)" $(CPPFLAGS) @extra_includes@ \
	    $(CXXFLAGS) $$ppl_client_cppflags -L"$(DESTDIR)$(libdir)" $(LDFLAGS) \
	    "$(srcdir)/$$ppl_client_source" -lppl @extra_libraries@ \
	    -o $$ppl_client-installed$(EXEEXT) || exit 1; \
	  LD_LIBRARY_PATH="$(DESTDIR)$(libdir)$${LD_LIBRARY_PATH:+:$$LD_LIBRARY_PATH}" \
	  DYLD_LIBRARY_PATH="$(DESTDIR)$(libdir)$${DYLD_LIBRARY_PATH:+:$$DYLD_LIBRARY_PATH}" \
	  LIBPATH="$(DESTDIR)$(libdir)$${LIBPATH:+:$$LIBPATH}" \
	  SHLIB_PATH="$(DESTDIR)$(libdir)$${SHLIB_PATH:+:$$SHLIB_PATH}" \
	  PATH="$(DESTDIR)$(bindir):$(DESTDIR)$(libdir):$$PATH" \
	    ./$$ppl_client-installed$(EXEEXT) || exit 1; \
	done

endif BUILD_CXX_INTERFACE

# Bad template arguments must be rejected even in release builds.  Build
# the valid harness first so an unrelated setup error cannot pass this check.
.PHONY: check-ocaml-unsigned-types
check-local: check-ocaml-unsigned-types
check-ocaml-unsigned-types: ocaml_integer_conversion1
	$(AM_V_at)for mode in SIGNED FLOAT; do \
	  if $(CXX) $(DEFS) $(DEFAULT_INCLUDES) $(AM_CPPFLAGS) $(CPPFLAGS) \
	      $(AM_CXXFLAGS) $(CXXFLAGS) -DNDEBUG \
	      -DPPL_OCAML_TEST_INVALID_$$mode \
	      -c $(srcdir)/ocaml_integer_conversion1.cc \
	      -o ocaml-invalid-$$mode.o > ocaml-invalid-$$mode.log 2>&1; then \
	    cat ocaml-invalid-$$mode.log; \
	    rm -f ocaml-invalid-$$mode.o; \
	    exit 1; \
	  fi; \
	  if ! $(GREP) -q 'value_to_unsigned requires an unsigned integer type' \
	      ocaml-invalid-$$mode.log; then \
	    cat ocaml-invalid-$$mode.log; \
	    exit 1; \
	  fi; \
	done

CLEANFILES = ocaml-invalid-SIGNED.o ocaml-invalid-FLOAT.o \
  ocaml-invalid-SIGNED.log ocaml-invalid-FLOAT.log \
  partialfunction-installed$(EXEEXT) coordinates-installed$(EXEEXT) \
  coordinates-manual-installed$(EXEEXT) coefficient-installed$(EXEEXT) \
  linearexpression-installed$(EXEEXT) linearexpression-manual-installed$(EXEEXT) \
  constraint-installed$(EXEEXT) constraint-manual-installed$(EXEEXT) \
  congruence-installed$(EXEEXT) congruence-manual-installed$(EXEEXT) \
  generator-installed$(EXEEXT) generator-manual-installed$(EXEEXT) \
  gridgenerator-installed$(EXEEXT) gridgenerator-manual-installed$(EXEEXT) \
  numeric-installed$(EXEEXT) numeric-manual-installed$(EXEEXT) \
  thresholdwatcher-installed$(EXEEXT) thresholdwatcher-manual-installed$(EXEEXT) \
  watchdog-installed$(EXEEXT) watchdog-manual-installed$(EXEEXT) \
  linearform-installed$(EXEEXT) linearform-manual-installed$(EXEEXT) \
  box-installed$(EXEEXT) box-manual-installed$(EXEEXT) \
  expression-installed$(EXEEXT) expression-manual-installed$(EXEEXT) \
  boxstate-installed$(EXEEXT) \
  octagonalshapecoordinates-installed$(EXEEXT) \
  octagonalshapecoordinates-manual-installed$(EXEEXT) \
  octagonalshapeaffine-installed$(EXEEXT) \
  octagonalshapeaffine-manual-installed$(EXEEXT) \
  octagonalshapeconvergence-installed$(EXEEXT) \
  octagonalshapeconvergence-manual-installed$(EXEEXT)

MOSTLYCLEANFILES = variable2.dat densematrix1.dat linearsystem1.dat

clean-local:
	$(AM_V_at)rm -f *-installed$(EXEEXT)
	$(AM_V_at)rm -rf *-installed$(EXEEXT).dSYM

TESTS += constraintcrop1
check_PROGRAMS += constraintcrop1
constraintcrop1_SOURCES = constraintcrop1.cc
constraintcrop1_LDADD = $(float1_LDADD)

TESTS += castexpressionswap1
check_PROGRAMS += castexpressionswap1
castexpressionswap1_SOURCES = castexpressionswap1.cc
castexpressionswap1_LDADD = $(float1_LDADD)

TESTS += expressionhidelast1
check_PROGRAMS += expressionhidelast1
expressionhidelast1_SOURCES = expressionhidelast1.cc
expressionhidelast1_LDADD = $(float1_LDADD)

TESTS += expressionhideinhomo1
check_PROGRAMS += expressionhideinhomo1
expressionhideinhomo1_SOURCES = expressionhideinhomo1.cc
expressionhideinhomo1_LDADD = $(float1_LDADD)

TESTS += linearformscalar1
check_PROGRAMS += linearformscalar1
linearformscalar1_SOURCES = linearformscalar1.cc
linearformscalar1_LDADD = $(float1_LDADD)

TESTS += linearformvariables1
check_PROGRAMS += linearformvariables1
linearformvariables1_SOURCES = linearformvariables1.cc
linearformvariables1_LDADD = $(float1_LDADD)

TESTS += dbrowallocation1
check_PROGRAMS += dbrowallocation1
dbrowallocation1_SOURCES = dbrowallocation1.cc
dbrowallocation1_LDADD = $(float1_LDADD)

TESTS += shapemetricboundaries1
check_PROGRAMS += shapemetricboundaries1
shapemetricboundaries1_SOURCES = shapemetricboundaries1.cc
shapemetricboundaries1_LDADD = $(float1_LDADD)

TESTS += arithmeticboundaries1
check_PROGRAMS += arithmeticboundaries1
arithmeticboundaries1_SOURCES = arithmeticboundaries1.cc
arithmeticboundaries1_LDADD = $(float1_LDADD)

# Native-format conversion tests need at least one supported floating type.
if SUPPORTED_SOME_FLOATING_POINT_TYPE
TESTS += nativefloatrelations1
check_PROGRAMS += nativefloatrelations1
nativefloatrelations1_SOURCES = nativefloatrelations1.cc
nativefloatrelations1_LDADD = $(float1_LDADD)
endif SUPPORTED_SOME_FLOATING_POINT_TYPE

TESTS += integerboxhulls1
check_PROGRAMS += integerboxhulls1
integerboxhulls1_SOURCES = integerboxhulls1.cc
integerboxhulls1_LDADD = $(float1_LDADD)

TESTS += contextupdatecontracts1
check_PROGRAMS += contextupdatecontracts1
contextupdatecontracts1_SOURCES = contextupdatecontracts1.cc
contextupdatecontracts1_LDADD = $(float1_LDADD)

TESTS += intervalinfinityarithmetic1
check_PROGRAMS += intervalinfinityarithmetic1
intervalinfinityarithmetic1_SOURCES = intervalinfinityarithmetic1.cc
intervalinfinityarithmetic1_LDADD = $(float1_LDADD)

TESTS += intervaltextlimits1
check_PROGRAMS += intervaltextlimits1
intervaltextlimits1_SOURCES = intervaltextlimits1.cc
intervaltextlimits1_LDADD = $(float1_LDADD)

TESTS += checkedstatementpaths1
check_PROGRAMS += checkedstatementpaths1
checkedstatementpaths1_SOURCES = checkedstatementpaths1.cc
checkedstatementpaths1_LDADD = $(float1_LDADD)

TESTS += twooutputconversion1
check_PROGRAMS += twooutputconversion1
twooutputconversion1_SOURCES = twooutputconversion1.cc
twooutputconversion1_LDADD = $(float1_LDADD)

TESTS += resultexceptions1
check_PROGRAMS += resultexceptions1
resultexceptions1_SOURCES = resultexceptions1.cc
resultexceptions1_LDADD = $(float1_LDADD)

TESTS += singleoutputconversion1
check_PROGRAMS += singleoutputconversion1
singleoutputconversion1_SOURCES = singleoutputconversion1.cc
singleoutputconversion1_LDADD = $(float1_LDADD)

TESTS += linearformoutput1
check_PROGRAMS += linearformoutput1
linearformoutput1_SOURCES = linearformoutput1.cc
linearformoutput1_LDADD = $(float1_LDADD)

TESTS += integerfloatviews1
check_PROGRAMS += integerfloatviews1
integerfloatviews1_SOURCES = integerfloatviews1.cc
integerfloatviews1_LDADD = $(float1_LDADD)

TESTS += checkedcontractedges1
check_PROGRAMS += checkedcontractedges1
checkedcontractedges1_SOURCES = checkedcontractedges1.cc
checkedcontractedges1_LDADD = $(float1_LDADD)

TESTS += dbmatrixconstrows1
check_PROGRAMS += dbmatrixconstrows1
dbmatrixconstrows1_SOURCES = dbmatrixconstrows1.cc
dbmatrixconstrows1_LDADD = $(float1_LDADD)

TESTS += dbrowiteratorlaws1
check_PROGRAMS += dbrowiteratorlaws1
dbrowiteratorlaws1_SOURCES = dbrowiteratorlaws1.cc
dbrowiteratorlaws1_LDADD = $(float1_LDADD)

TESTS += bdintervalexport1
check_PROGRAMS += bdintervalexport1
bdintervalexport1_SOURCES = bdintervalexport1.cc
bdintervalexport1_LDADD = $(float1_LDADD)

# ADL swaps retain domain values and independent ownership histories.
TESTS += domainadlswap1
check_PROGRAMS += domainadlswap1
domainadlswap1_SOURCES = domainadlswap1.cc
domainadlswap1_LDADD = $(float1_LDADD)

TESTS += gridwrapcylinders1
check_PROGRAMS += gridwrapcylinders1
gridwrapcylinders1_SOURCES = gridwrapcylinders1.cc
gridwrapcylinders1_LDADD = $(float1_LDADD)

# Copy-on-write domain and primary powerset histories.
TESTS += determinatehistories1
check_PROGRAMS += determinatehistories1
determinatehistories1_SOURCES = determinatehistories1.cc
determinatehistories1_LDADD = $(float1_LDADD)

TESTS += coreutilityqueries1
check_PROGRAMS += coreutilityqueries1
coreutilityqueries1_SOURCES = coreutilityqueries1.cc
coreutilityqueries1_LDADD = $(float1_LDADD)

# Powerset construction from products with supported box destinations.
TESTS += productpowersetboxes1
check_PROGRAMS += productpowersetboxes1
productpowersetboxes1_SOURCES = productpowersetboxes1.cc
productpowersetboxes1_LDADD = $(float1_LDADD)

TESTS += swappingvectorstorage1
check_PROGRAMS += swappingvectorstorage1
swappingvectorstorage1_SOURCES = swappingvectorstorage1.cc
swappingvectorstorage1_LDADD = $(float1_LDADD)

# Generalized native interval-linear-form relation filters.
TESTS += bdgeneralizedfilters1
check_PROGRAMS += bdgeneralizedfilters1
bdgeneralizedfilters1_SOURCES = bdgeneralizedfilters1.cc
bdgeneralizedfilters1_LDADD = $(float1_LDADD)

TESTS += certificatelifecycles1
check_PROGRAMS += certificatelifecycles1
certificatelifecycles1_SOURCES = certificatelifecycles1.cc
certificatelifecycles1_LDADD = $(float1_LDADD)

TESTS += cc76certificatespec1
check_PROGRAMS += cc76certificatespec1
cc76certificatespec1_SOURCES = cc76certificatespec1.cc
cc76certificatespec1_LDADD = $(float1_LDADD)

TESTS += matrixpublicqueries1
check_PROGRAMS += matrixpublicqueries1
matrixpublicqueries1_SOURCES = matrixpublicqueries1.cc
matrixpublicqueries1_LDADD = $(float1_LDADD)

TESTS += boxpowersetcontainment1
check_PROGRAMS += boxpowersetcontainment1
boxpowersetcontainment1_SOURCES = boxpowersetcontainment1.cc
boxpowersetcontainment1_LDADD = $(float1_LDADD)

TESTS += ormatrixiteratorhistories1
check_PROGRAMS += ormatrixiteratorhistories1
ormatrixiteratorhistories1_SOURCES = ormatrixiteratorhistories1.cc
ormatrixiteratorhistories1_LDADD = $(float1_LDADD)

TESTS += powersetiteratorhistories1
check_PROGRAMS += powersetiteratorhistories1
powersetiteratorhistories1_SOURCES = powersetiteratorhistories1.cc
powersetiteratorhistories1_LDADD = $(float1_LDADD)

TESTS += expressionimplcopies1
check_PROGRAMS += expressionimplcopies1
expressionimplcopies1_SOURCES = expressionimplcopies1.cc
expressionimplcopies1_LDADD = $(float1_LDADD)

# Reject malformed required status words through public domain codecs.
TESTS += publicstatuscodec1
check_PROGRAMS += publicstatuscodec1
publicstatuscodec1_SOURCES = publicstatuscodec1.cc
publicstatuscodec1_LDADD = $(float1_LDADD)

TESTS += shapenativeconversions1
check_PROGRAMS += shapenativeconversions1
shapenativeconversions1_SOURCES = shapenativeconversions1.cc
shapenativeconversions1_LDADD = $(float1_LDADD)

TESTS += mixedexpressionarithmetic1
check_PROGRAMS += mixedexpressionarithmetic1
mixedexpressionarithmetic1_SOURCES = mixedexpressionarithmetic1.cc
mixedexpressionarithmetic1_LDADD = $(float1_LDADD)

TESTS += linearsystemcoordinates1
check_PROGRAMS += linearsystemcoordinates1
linearsystemcoordinates1_SOURCES = linearsystemcoordinates1.cc
linearsystemcoordinates1_LDADD = $(float1_LDADD)

TESTS += integerboxhistories1
check_PROGRAMS += integerboxhistories1
integerboxhistories1_SOURCES = integerboxhistories1.cc
integerboxhistories1_LDADD = $(float1_LDADD)

TESTS += dbrowownedhistories1
check_PROGRAMS += dbrowownedhistories1
dbrowownedhistories1_SOURCES = dbrowownedhistories1.cc
dbrowownedhistories1_LDADD = $(float1_LDADD)

TESTS += shapecontextedges1
check_PROGRAMS += shapecontextedges1
shapecontextedges1_SOURCES = shapecontextedges1.cc
shapecontextedges1_LDADD = $(float1_LDADD)

# Finite checked arithmetic and exact rational interval histories.
TESTS += finitecheckedinterval1
check_PROGRAMS += finitecheckedinterval1
finitecheckedinterval1_SOURCES = finitecheckedinterval1.cc
finitecheckedinterval1_LDADD = $(float1_LDADD)

# Grid lattice hulls and independent powerset ownership histories.
TESTS += powersetlatticehistories1
check_PROGRAMS += powersetlatticehistories1
powersetlatticehistories1_SOURCES = powersetlatticehistories1.cc
powersetlatticehistories1_LDADD = $(float1_LDADD)

# Exact rational-box bulk additions and independent swap histories.
TESTS += rationalboxbulkhistories1
check_PROGRAMS += rationalboxbulkhistories1
rationalboxbulkhistories1_SOURCES = rationalboxbulkhistories1.cc
rationalboxbulkhistories1_LDADD = $(float1_LDADD)

# Wrapped octagonal hulls across supported coefficient types.
TESTS += octagonalwrappedhulls1
check_PROGRAMS += octagonalwrappedhulls1
octagonalwrappedhulls1_SOURCES = octagonalwrappedhulls1.cc
octagonalwrappedhulls1_LDADD = $(float1_LDADD)

# Check missing input after recognized public status flag prefixes.
TESTS += statusprefixrejections1
check_PROGRAMS += statusprefixrejections1
statusprefixrejections1_SOURCES = statusprefixrejections1.cc
statusprefixrejections1_LDADD = $(float1_LDADD)

TESTS += gmpnativebridges1
check_PROGRAMS += gmpnativebridges1
gmpnativebridges1_SOURCES = gmpnativebridges1.cc
gmpnativebridges1_LDADD = $(float1_LDADD)

# Cover finite bounded-affine box preimages with exact rational oracles.
TESTS += boxfinitepreimagehistories1
check_PROGRAMS += boxfinitepreimagehistories1
boxfinitepreimagehistories1_SOURCES = boxfinitepreimagehistories1.cc
boxfinitepreimagehistories1_LDADD = $(float1_LDADD)

# Cover empty-box context search for supported closed real intervals.
TESTS += boxclosedrealcontext1
check_PROGRAMS += boxclosedrealcontext1
boxclosedrealcontext1_SOURCES = boxclosedrealcontext1.cc
boxclosedrealcontext1_LDADD = $(float1_LDADD)

TESTS += congruencegmppowers1
check_PROGRAMS += congruencegmppowers1
congruencegmppowers1_SOURCES = congruencegmppowers1.cc
congruencegmppowers1_LDADD = $(float1_LDADD)

TESTS += finitepublicsignorder1
check_PROGRAMS += finitepublicsignorder1
finitepublicsignorder1_SOURCES = finitepublicsignorder1.cc
finitepublicsignorder1_LDADD = $(float1_LDADD)

# Endpoint metrics with caller-owned exact rational workspaces.
TESTS += boxrationalmetrictemporaries1
check_PROGRAMS += boxrationalmetrictemporaries1
boxrationalmetrictemporaries1_SOURCES = boxrationalmetrictemporaries1.cc
boxrationalmetrictemporaries1_LDADD = $(float1_LDADD)

# Scalar text constructors with actual included infinity points.
TESTS += intervalinfinityscalartext1
check_PROGRAMS += intervalinfinityscalartext1
intervalinfinityscalartext1_SOURCES = intervalinfinityscalartext1.cc
intervalinfinityscalartext1_LDADD = $(float1_LDADD)

TESTS += linearsystemlifecycles1
check_PROGRAMS += linearsystemlifecycles1
linearsystemlifecycles1_SOURCES = linearsystemlifecycles1.cc
linearsystemlifecycles1_LDADD = $(float1_LDADD)

TESTS += coefficientiteratorconversion1
check_PROGRAMS += coefficientiteratorconversion1
coefficientiteratorconversion1_SOURCES = coefficientiteratorconversion1.cc
coefficientiteratorconversion1_LDADD = $(float1_LDADD)

# Check resized Constraint copies against literal coefficient-prefix models.
TESTS += constraintresizedcopies1
check_PROGRAMS += constraintresizedcopies1
constraintresizedcopies1_SOURCES = constraintresizedcopies1.cc
constraintresizedcopies1_LDADD = $(float1_LDADD)

# Check resized Generator copies against literal coefficient-prefix models.
TESTS += generatorresizedcopies1
check_PROGRAMS += generatorresizedcopies1
generatorresizedcopies1_SOURCES = generatorresizedcopies1.cc
generatorresizedcopies1_LDADD = $(float1_LDADD)

# Check resized Grid_Generator copies against literal coefficient-prefix models.
TESTS += gridgeneratorresizedcopies1
check_PROGRAMS += gridgeneratorresizedcopies1
gridgeneratorresizedcopies1_SOURCES = gridgeneratorresizedcopies1.cc
gridgeneratorresizedcopies1_LDADD = $(float1_LDADD)

TESTS += swappingvectorerase1
check_PROGRAMS += swappingvectorerase1
swappingvectorerase1_SOURCES = swappingvectorerase1.cc
swappingvectorerase1_LDADD = $(float1_LDADD)

TESTS += h79copyassignment1
check_PROGRAMS += h79copyassignment1
h79copyassignment1_SOURCES = h79copyassignment1.cc
h79copyassignment1_LDADD = $(float1_LDADD)

TESTS += linearsystemremovalhistories1
check_PROGRAMS += linearsystemremovalhistories1
linearsystemremovalhistories1_SOURCES = linearsystemremovalhistories1.cc
linearsystemremovalhistories1_LDADD = $(float1_LDADD)

TESTS += rawmatrixmetricshistories1
check_PROGRAMS += rawmatrixmetricshistories1
rawmatrixmetricshistories1_SOURCES = rawmatrixmetricshistories1.cc
rawmatrixmetricshistories1_LDADD = $(float1_LDADD)
TESTS += mixedrowdeletionhistories1
check_PROGRAMS += mixedrowdeletionhistories1
mixedrowdeletionhistories1_SOURCES = mixedrowdeletionhistories1.cc
mixedrowdeletionhistories1_LDADD = $(float1_LDADD)
TESTS += matrixdecisions1
check_PROGRAMS += matrixdecisions1
matrixdecisions1_SOURCES = matrixdecisions1.cc
matrixdecisions1_LDADD = $(float1_LDADD)
TESTS += productandguarddecisions1
check_PROGRAMS += productandguarddecisions1
productandguarddecisions1_SOURCES = productandguarddecisions1.cc
productandguarddecisions1_LDADD = $(float1_LDADD)
TESTS += emptyboundnativeignore1
check_PROGRAMS += emptyboundnativeignore1
emptyboundnativeignore1_SOURCES = emptyboundnativeignore1.cc
emptyboundnativeignore1_LDADD = $(float1_LDADD)

TESTS += sparsestoragecoupling1
check_PROGRAMS += sparsestoragecoupling1
sparsestoragecoupling1_SOURCES = sparsestoragecoupling1.cc
sparsestoragecoupling1_LDADD = $(float1_LDADD)
TESTS += boxfiniteproductguards1
check_PROGRAMS += boxfiniteproductguards1
boxfiniteproductguards1_SOURCES = boxfiniteproductguards1.cc
boxfiniteproductguards1_LDADD = $(float1_LDADD)
TESTS += boundedrationalexponents1
check_PROGRAMS += boundedrationalexponents1
boundedrationalexponents1_SOURCES = boundedrationalexponents1.cc
boundedrationalexponents1_LDADD = $(float1_LDADD)

TESTS += powersetcontextfailure1
check_PROGRAMS += powersetcontextfailure1
powersetcontextfailure1_SOURCES = powersetcontextfailure1.cc boxallocationfixture.hh
powersetcontextfailure1_LDADD = $(float1_LDADD)

TESTS += powersetinterruptedproducts1
check_PROGRAMS += powersetinterruptedproducts1
powersetinterruptedproducts1_SOURCES = powersetinterruptedproducts1.cc
powersetinterruptedproducts1_LDADD = $(float1_LDADD)
TESTS += linearsystemsortedqueries1
check_PROGRAMS += linearsystemsortedqueries1
linearsystemsortedqueries1_SOURCES = linearsystemsortedqueries1.cc
linearsystemsortedqueries1_LDADD = $(float1_LDADD)

TESTS += boxasymmetriclonglong1
check_PROGRAMS += boxasymmetriclonglong1
boxasymmetriclonglong1_SOURCES = boxasymmetriclonglong1.cc
boxasymmetriclonglong1_LDADD = $(float1_LDADD)
TESTS += polyhedronpendinguniverse1
check_PROGRAMS += polyhedronpendinguniverse1
polyhedronpendinguniverse1_SOURCES = polyhedronpendinguniverse1.cc
polyhedronpendinguniverse1_LDADD = $(float1_LDADD)

TESTS += intervalconstructionspec1 nativeintegeraccumulationspec1 nativeintegerbezoutspec1 scalarspecialmarkersspec1 scalarclassificationspec1 checkedspecialwrappersspec1 nativespecialconstructionspec1 checkedspecialcopyspec1 tempcachespec1
check_PROGRAMS += intervalconstructionspec1 nativeintegeraccumulationspec1 nativeintegerbezoutspec1 scalarspecialmarkersspec1 scalarclassificationspec1 checkedspecialwrappersspec1 nativespecialconstructionspec1 checkedspecialcopyspec1 tempcachespec1
intervalconstructionspec1_SOURCES = intervalconstructionspec1.cc
intervalconstructionspec1_LDADD = $(fpu1_LDADD)
nativeintegeraccumulationspec1_SOURCES = nativeintegeraccumulationspec1.cc
nativeintegeraccumulationspec1_LDADD = $(fpu1_LDADD)
nativeintegerbezoutspec1_SOURCES = nativeintegerbezoutspec1.cc
nativeintegerbezoutspec1_LDADD = $(fpu1_LDADD)
scalarspecialmarkersspec1_SOURCES = scalarspecialmarkersspec1.cc
scalarspecialmarkersspec1_LDADD = $(fpu1_LDADD)
scalarclassificationspec1_SOURCES = scalarclassificationspec1.cc
scalarclassificationspec1_LDADD = $(fpu1_LDADD)
checkedspecialwrappersspec1_SOURCES = checkedspecialwrappersspec1.cc
checkedspecialwrappersspec1_LDADD = $(fpu1_LDADD)
nativespecialconstructionspec1_SOURCES = nativespecialconstructionspec1.cc
nativespecialconstructionspec1_LDADD = $(fpu1_LDADD)
checkedspecialcopyspec1_SOURCES = checkedspecialcopyspec1.cc
checkedspecialcopyspec1_LDADD = $(fpu1_LDADD)
tempcachespec1_SOURCES = tempcachespec1.cc tempcacheallocation.hh
tempcachespec1_LDADD =

TESTS += intervalcontextspec1 intervaltextspec1 intervalarithmeticspec1
check_PROGRAMS += intervalcontextspec1 intervaltextspec1 intervalarithmeticspec1
intervalcontextspec1_SOURCES = intervalcontextspec1.cc
intervalcontextspec1_LDADD = $(fpu1_LDADD)
intervaltextspec1_SOURCES = intervaltextspec1.cc
intervaltextspec1_LDADD = $(fpu1_LDADD)
intervalarithmeticspec1_SOURCES = intervalarithmeticspec1.cc
intervalarithmeticspec1_LDADD = $(fpu1_LDADD)

TESTS += checkedarithmeticoperatorsspec1 linearformspec1 linearformlegacy1 \
  intervalcodecspec1 boxvaluesspec1
check_PROGRAMS += checkedarithmeticoperatorsspec1 linearformspec1 linearformlegacy1 \
  intervalcodecspec1 boxvaluesspec1
checkedarithmeticoperatorsspec1_SOURCES = checkedarithmeticoperatorsspec1.cc
checkedarithmeticoperatorsspec1_LDADD = $(fpu1_LDADD)
linearformspec1_SOURCES = linearformspec1.cc throw_on_allocation.hh
linearformspec1_LDADD = $(float1_LDADD)
linearformlegacy1_SOURCES = linearformlegacy1.cc \
  Concrete_Expression/C_Expr_defs.hh Concrete_Expression/C_Expr_inlines.hh
linearformlegacy1_LDADD = $(float1_LDADD)
intervalcodecspec1_SOURCES = intervalcodecspec1.cc inactiveboundcodec.hh
intervalcodecspec1_LDADD = $(float1_LDADD)
boxvaluesspec1_SOURCES = boxvaluesspec1.cc
boxvaluesspec1_LDADD = $(fpu1_LDADD)

TESTS += checkednamedfunctionsspec1 scalarutilitiesspec1 boxcoordinatesspec1
check_PROGRAMS += checkednamedfunctionsspec1 scalarutilitiesspec1 boxcoordinatesspec1
checkednamedfunctionsspec1_SOURCES = checkednamedfunctionsspec1.cc
checkednamedfunctionsspec1_LDADD = $(fpu1_LDADD)
scalarutilitiesspec1_SOURCES = scalarutilitiesspec1.cc
scalarutilitiesspec1_LDADD = $(fpu1_LDADD)
boxcoordinatesspec1_SOURCES = boxcoordinatesspec1.cc
boxcoordinatesspec1_LDADD = $(float1_LDADD)

TESTS += expressionprotocolsspec1 expressionstoresspec1
check_PROGRAMS += expressionprotocolsspec1 expressionstoresspec1
expressionprotocolsspec1_SOURCES = expressionprotocolsspec1.cc expressionprotocolfixture.hh
expressionprotocolsspec1_LDADD = $(fpu1_LDADD)
expressionstoresspec1_SOURCES = expressionstoresspec1.cc
expressionstoresspec1_LDADD = $(fpu1_LDADD)

TESTS += checkedspecialfactoriesspec1 numericinexactselectionspec1
check_PROGRAMS += checkedspecialfactoriesspec1 numericinexactselectionspec1
checkedspecialfactoriesspec1_SOURCES = checkedspecialfactoriesspec1.cc
checkedspecialfactoriesspec1_LDADD = $(fpu1_LDADD)
numericinexactselectionspec1_SOURCES = numericinexactselectionspec1.cc
numericinexactselectionspec1_LDADD = $(fpu1_LDADD)

TESTS += boxtextspec1
check_PROGRAMS += boxtextspec1
boxtextspec1_SOURCES = boxtextspec1.cc boxallocationfixture.hh
boxtextspec1_LDADD = $(fpu1_LDADD)

TESTS += expressionlinearizationspec1 coefficientquotientspec1
check_PROGRAMS += expressionlinearizationspec1 coefficientquotientspec1
expressionlinearizationspec1_SOURCES = expressionlinearizationspec1.cc
expressionlinearizationspec1_LDADD = $(fpu1_LDADD)
coefficientquotientspec1_SOURCES = coefficientquotientspec1.cc
coefficientquotientspec1_LDADD = $(fpu1_LDADD)

TESTS += scalarcomponentsspec1 extendedorderingspec1
check_PROGRAMS += scalarcomponentsspec1 extendedorderingspec1
scalarcomponentsspec1_SOURCES = scalarcomponentsspec1.cc
scalarcomponentsspec1_LDADD = $(fpu1_LDADD)
extendedorderingspec1_SOURCES = extendedorderingspec1.cc
extendedorderingspec1_LDADD = $(fpu1_LDADD)

TESTS += boxsetoperationsspec1
check_PROGRAMS += boxsetoperationsspec1
boxsetoperationsspec1_SOURCES = boxsetoperationsspec1.cc boxsetoracle.hh
boxsetoperationsspec1_LDADD = $(fpu1_LDADD)

TESTS += boxrefinementspec1
check_PROGRAMS += boxrefinementspec1
boxrefinementspec1_SOURCES = boxrefinementspec1.cc boxrefinementoracle.hh \
  boxallocationfixture.hh
boxrefinementspec1_LDADD = $(float1_LDADD)

TESTS += constantaddresses1
check_PROGRAMS += constantaddresses1
constantaddresses1_SOURCES = constantaddresses1.cc constantaddresses_aux.cc \
  constantaddresses.hh
constantaddresses1_LDADD = $(fpu1_LDADD)

TESTS += ownedexpressionspec1 floatingformatsspec1 ownedexpressionthreads1
check_PROGRAMS += ownedexpressionspec1 floatingformatsspec1 ownedexpressionthreads1
ownedexpressionspec1_SOURCES = ownedexpressionspec1.cc
ownedexpressionspec1_LDADD = $(fpu1_LDADD)
floatingformatsspec1_SOURCES = floatingformatsspec1.cc
floatingformatsspec1_LDADD = $(fpu1_LDADD)
ownedexpressionthreads1_SOURCES = ownedexpressionthreads1.cc
ownedexpressionthreads1_LDADD = $(fpu1_LDADD)

TESTS += boxaffinetransfersspec1 boxqueriesspec1
check_PROGRAMS += boxaffinetransfersspec1 boxqueriesspec1
boxaffinetransfersspec1_SOURCES = boxaffinetransfersspec1.cc \
  boxaffinetransferoracle.hh boxrefinementoracle.hh
boxaffinetransfersspec1_LDADD = $(float1_LDADD)
boxqueriesspec1_SOURCES = boxqueriesspec1.cc boxqueryoracle.hh \
  boxrefinementoracle.hh boxallocationfixture.hh
boxqueriesspec1_LDADD = $(float1_LDADD)

TESTS += boxconvergencespec1 boxnormalizationandtimespec1
check_PROGRAMS += boxconvergencespec1 boxnormalizationandtimespec1
boxconvergencespec1_SOURCES = boxconvergencespec1.cc boxconvergenceoracle.hh \
  boxsetoracle.hh
boxconvergencespec1_LDADD = $(float1_LDADD)
boxnormalizationandtimespec1_SOURCES = boxnormalizationandtimespec1.cc \
  boxnormalizationoracle.hh boxqueryoracle.hh boxrefinementoracle.hh
boxnormalizationandtimespec1_LDADD = $(float1_LDADD)

TESTS += wrappingspec1 boxconversionsspec1
check_PROGRAMS += wrappingspec1 boxconversionsspec1
wrappingspec1_SOURCES = wrappingspec1.cc wrappingoracle.hh \
  boxqueryoracle.hh boxrefinementoracle.hh
wrappingspec1_LDADD = $(float1_LDADD)
boxconversionsspec1_SOURCES = boxconversionsspec1.cc boxconversionoracle.hh \
  boxrefinementoracle.hh boxallocationfixture.hh polyhedroncachefixture.hh
boxconversionsspec1_LDADD = $(float1_LDADD)

TESTS += boxdistancesspec1
check_PROGRAMS += boxdistancesspec1
boxdistancesspec1_SOURCES = boxdistancesspec1.cc boxdistanceoracle.hh \
  boxqueryoracle.hh boxrefinementoracle.hh
boxdistancesspec1_LDADD = $(float1_LDADD)
CLEANFILES += boxdistances-installed$(EXEEXT) \
  boxdistances-manual-installed$(EXEEXT)

TESTS += intervalboundariesspec1
check_PROGRAMS += intervalboundariesspec1
intervalboundariesspec1_SOURCES = intervalboundariesspec1.cc intervalboundaryoracle.hh
intervalboundariesspec1_LDADD = $(float1_LDADD)

TESTS += intervalboundaryupdatesspec1
check_PROGRAMS += intervalboundaryupdatesspec1
intervalboundaryupdatesspec1_SOURCES = intervalboundaryupdatesspec1.cc \
  intervalboundaryupdateoracle.hh intervalboundaryoracle.hh
intervalboundaryupdatesspec1_LDADD = $(float1_LDADD)

TESTS += bdshapevaluesspec1
check_PROGRAMS += bdshapevaluesspec1
bdshapevaluesspec1_SOURCES = bdshapevaluesspec1.cc bdshapevalueoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh boxallocationfixture.hh
bdshapevaluesspec1_LDADD = $(float1_LDADD)
CLEANFILES += bdshapevalues-installed$(EXEEXT) \
  bdshapevalues-manual-installed$(EXEEXT)

TESTS += bdshapeconversionsspec1 intervalboundaryarithmeticsspec1
check_PROGRAMS += bdshapeconversionsspec1 intervalboundaryarithmeticsspec1
bdshapeconversionsspec1_SOURCES = bdshapeconversionsspec1.cc \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh boxrefinementoracle.hh \
  boxsetoracle.hh boxallocationfixture.hh
bdshapeconversionsspec1_LDADD = $(float1_LDADD)
intervalboundaryarithmeticsspec1_SOURCES = intervalboundaryarithmeticsspec1.cc \
  intervalboundaryupdateoracle.hh intervalboundaryoracle.hh
intervalboundaryarithmeticsspec1_LDADD = $(float1_LDADD)
CLEANFILES += bdshapeconversions-installed$(EXEEXT) \
  bdshapeconversions-manual-installed$(EXEEXT)

TESTS += bdshapeoperationsspec1 bdshapecoordinatesspec1 \
  bdshapecoordinateallocationsspec1 bdshapeoperationsfailure1
check_PROGRAMS += bdshapeoperationsspec1 bdshapecoordinatesspec1 \
  bdshapecoordinateallocationsspec1 bdshapeoperationsfailure1
bdshapeoperationsspec1_SOURCES = bdshapeoperationsspec1.cc \
  bdshapeoperationoracle.hh bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh boxallocationfixture.hh
bdshapeoperationsspec1_LDADD = $(float1_LDADD)
bdshapeoperationsfailure1_SOURCES = bdshapeoperationsfailure1.cc \
  bdshapeoperationoracle.hh bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh boxallocationfixture.hh
bdshapeoperationsfailure1_LDADD = $(float1_LDADD)
bdshapecoordinatesspec1_SOURCES = bdshapecoordinatesspec1.cc \
  bdshapecoordinateoracle.hh bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh boxallocationfixture.hh
bdshapecoordinatesspec1_LDADD = $(float1_LDADD)
bdshapecoordinateallocationsspec1_SOURCES = bdshapecoordinateallocationsspec1.cc \
  bdshapecoordinateoracle.hh bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh boxallocationfixture.hh
bdshapecoordinateallocationsspec1_LDADD = $(float1_LDADD)
CLEANFILES += bdshapeoperations-installed$(EXEEXT) \
  bdshapeoperations-manual-installed$(EXEEXT) \
  bdshapecoordinates-installed$(EXEEXT) \
  bdshapecoordinates-manual-installed$(EXEEXT)

TESTS += bdshapeaffinespec1 bdshapeaffineallocationsspec1 \
  bdshapeconvergencespec1 bdshapeconvergencefailure1
check_PROGRAMS += bdshapeaffinespec1 bdshapeaffineallocationsspec1 \
  bdshapeconvergencespec1 bdshapeconvergencefailure1
bdshapeaffinespec1_SOURCES = \
  bdshapeaffinespec1.cc bdshapeaffineoracle.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh
bdshapeaffinespec1_LDADD = $(float1_LDADD)
bdshapeaffineallocationsspec1_SOURCES = \
  bdshapeaffineallocationsspec1.cc bdshapeaffineoracle.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh \
  boxallocationfixture.hh
bdshapeaffineallocationsspec1_LDADD = $(float1_LDADD)
bdshapeconvergencespec1_SOURCES = \
  bdshapeconvergencespec1.cc bdshapeconvergenceoracle.hh \
  bdshapeoperationoracle.hh bdshapeconversionoracle.hh \
  bdshapevalueoracle.hh boxrefinementoracle.hh \
  boxsetoracle.hh
bdshapeconvergencespec1_LDADD = $(float1_LDADD)
bdshapeconvergencefailure1_SOURCES = \
  bdshapeconvergencefailure1.cc bdshapeconvergenceoracle.hh \
  bdshapeoperationoracle.hh bdshapeconversionoracle.hh \
  bdshapevalueoracle.hh boxrefinementoracle.hh \
  boxsetoracle.hh boxallocationfixture.hh
bdshapeconvergencefailure1_LDADD = $(float1_LDADD)
CLEANFILES += bdshapeaffine-installed$(EXEEXT) \
  bdshapeaffine-manual-installed$(EXEEXT) \
  bdshapeconvergence-installed$(EXEEXT) \
  bdshapeconvergence-manual-installed$(EXEEXT)

CLEANFILES += bdshapeevolution-installed$(EXEEXT) \
  bdshapeevolution-manual-installed$(EXEEXT) \
  bdshapefiltertext-installed$(EXEEXT) \
  bdshapefiltertext-manual-installed$(EXEEXT)

TESTS += bdshapeevolutionspec1 bdshapeevolutionfailure1
check_PROGRAMS += bdshapeevolutionspec1 bdshapeevolutionfailure1
bdshapeevolutionspec1_SOURCES = \
  bdshapeevolutionspec1.cc bdshapeconvergenceoracle.hh \
  bdshapeconversionoracle.hh bdshapeevolutionoracle.hh \
  bdshapeoperationoracle.hh bdshapevalueoracle.hh \
  boxqueryoracle.hh boxrefinementoracle.hh \
  boxsetoracle.hh wrappingoracle.hh
bdshapeevolutionspec1_LDADD = $(float1_LDADD)
bdshapeevolutionfailure1_SOURCES = \
  bdshapeevolutionfailure1.cc bdshapeconvergenceoracle.hh \
  bdshapeconversionoracle.hh bdshapeevolutionoracle.hh \
  bdshapeoperationoracle.hh bdshapevalueoracle.hh \
  boxallocationfixture.hh boxqueryoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh \
  wrappingoracle.hh
bdshapeevolutionfailure1_LDADD = $(float1_LDADD)

TESTS += bdshapefiltersspec1 bdshapefiltersfailure1
check_PROGRAMS += bdshapefiltersspec1 bdshapefiltersfailure1
bdshapefiltersspec1_SOURCES = \
  bdshapefiltersspec1.cc bdshapeaffineoracle.hh \
  bdshapeconversionoracle.hh bdshapefiltersoracle.hh \
  bdshapevalueoracle.hh boxrefinementoracle.hh \
  boxsetoracle.hh
bdshapefiltersspec1_LDADD = $(float1_LDADD)
bdshapefiltersfailure1_SOURCES = \
  bdshapefiltersfailure1.cc bdshapeaffineoracle.hh \
  bdshapeconversionoracle.hh bdshapefiltersoracle.hh \
  bdshapevalueoracle.hh boxallocationfixture.hh \
  boxrefinementoracle.hh boxsetoracle.hh
bdshapefiltersfailure1_LDADD = $(float1_LDADD)

TESTS += bdshapetextspec1
check_PROGRAMS += bdshapetextspec1
bdshapetextspec1_SOURCES = \
  bdshapetextspec1.cc bdshapeaffineoracle.hh \
  bdshapeconversionoracle.hh bdshapefiltersoracle.hh \
  bdshapevalueoracle.hh boxallocationfixture.hh \
  boxrefinementoracle.hh boxsetoracle.hh
bdshapetextspec1_LDADD = $(float1_LDADD)

CLEANFILES += bdshapedistance-installed$(EXEEXT) \
  bdshapedistance-manual-installed$(EXEEXT)

TESTS += bdshapedistancespec1
check_PROGRAMS += bdshapedistancespec1
bdshapedistancespec1_SOURCES = \
  bdshapedistancespec1.cc bdshapedistanceoracle.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh
bdshapedistancespec1_LDADD = $(float1_LDADD)

if ENABLE_STATIC
TESTS += bdshapedistancefailure1
check_PROGRAMS += bdshapedistancefailure1
bdshapedistancefailure1_SOURCES = \
  bdshapedistancefailure1.cc bdshapedistanceoracle.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxallocationfixture.hh boxrefinementoracle.hh boxsetoracle.hh
bdshapedistancefailure1_LDADD = $(fpu1_LDADD)
bdshapedistancefailure1_LDFLAGS = -static
endif ENABLE_STATIC

CLEANFILES += octagonalshapevalues-installed$(EXEEXT) \
  octagonalshapevalues-manual-installed$(EXEEXT)

TESTS += octagonalshapevaluesspec1
check_PROGRAMS += octagonalshapevaluesspec1
octagonalshapevaluesspec1_SOURCES = \
  octagonalshapevaluesspec1.cc octagonalshapevalueoracle.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh boxallocationfixture.hh
octagonalshapevaluesspec1_LDADD = $(float1_LDADD)

if ENABLE_STATIC
TESTS += octagonalshapevaluesfailure1
check_PROGRAMS += octagonalshapevaluesfailure1
octagonalshapevaluesfailure1_SOURCES = \
  octagonalshapevaluesfailure1.cc octagonalshapevalueoracle.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxallocationfixture.hh boxrefinementoracle.hh boxsetoracle.hh
octagonalshapevaluesfailure1_LDADD = $(fpu1_LDADD)
octagonalshapevaluesfailure1_LDFLAGS = -static
endif ENABLE_STATIC

CLEANFILES += octagonalshapeconversions-installed$(EXEEXT) \
  octagonalshapeconversions-manual-installed$(EXEEXT)

TESTS += octagonalshapeconversionsspec1
check_PROGRAMS += octagonalshapeconversionsspec1
octagonalshapeconversionsspec1_SOURCES = \
  octagonalshapeconversionsspec1.cc octagonalshapeconversionoracle.hh \
  octagonalshapevalueoracle.hh bdshapeconversionoracle.hh \
  bdshapevalueoracle.hh boxrefinementoracle.hh boxsetoracle.hh
octagonalshapeconversionsspec1_LDADD = $(float1_LDADD)

if ENABLE_STATIC
TESTS += octagonalshapeconversionsfailure1
check_PROGRAMS += octagonalshapeconversionsfailure1
octagonalshapeconversionsfailure1_SOURCES = \
  octagonalshapeconversionsfailure1.cc octagonalshapeconversionoracle.hh \
  octagonalshapevalueoracle.hh bdshapeconversionoracle.hh \
  bdshapevalueoracle.hh boxrefinementoracle.hh boxsetoracle.hh \
  boxallocationfixture.hh
octagonalshapeconversionsfailure1_LDADD = $(fpu1_LDADD)
octagonalshapeconversionsfailure1_LDFLAGS = -static
endif ENABLE_STATIC

CLEANFILES += octagonalshapeoperations-installed$(EXEEXT) \
  octagonalshapeoperations-manual-installed$(EXEEXT)

TESTS += octagonalshapeoperationsspec1
check_PROGRAMS += octagonalshapeoperationsspec1
octagonalshapeoperationsspec1_SOURCES = \
  octagonalshapeoperationsspec1.cc octagonalshapeoperationoracle.hh \
  octagonalshapevalueoracle.hh bdshapeconversionoracle.hh \
  bdshapevalueoracle.hh boxrefinementoracle.hh boxsetoracle.hh
octagonalshapeoperationsspec1_LDADD = $(float1_LDADD)

if ENABLE_STATIC
TESTS += octagonalshapeoperationsfailure1
check_PROGRAMS += octagonalshapeoperationsfailure1
octagonalshapeoperationsfailure1_SOURCES = \
  octagonalshapeoperationsfailure1.cc octagonalshapeoperationoracle.hh \
  octagonalshapevalueoracle.hh bdshapeconversionoracle.hh \
  bdshapevalueoracle.hh boxrefinementoracle.hh boxsetoracle.hh \
  boxallocationfixture.hh
octagonalshapeoperationsfailure1_LDADD = $(fpu1_LDADD)
octagonalshapeoperationsfailure1_LDFLAGS = -static
endif ENABLE_STATIC

if ENABLE_STATIC
TESTS += bdshapedimensionlimits1 octagonalshapedimensionlimits1
check_PROGRAMS += bdshapedimensionlimits1 octagonalshapedimensionlimits1
bdshapedimensionlimits1_SOURCES = BD_Shape/dimensionlimits1.cc
bdshapedimensionlimits1_LDADD = $(fpu1_LDADD)
bdshapedimensionlimits1_LDFLAGS = -static
octagonalshapedimensionlimits1_SOURCES = Octagonal_Shape/dimensionlimits1.cc
octagonalshapedimensionlimits1_LDADD = $(fpu1_LDADD)
octagonalshapedimensionlimits1_LDFLAGS = -static
endif ENABLE_STATIC

if ENABLE_STATIC
TESTS += mipconstructorownership1
check_PROGRAMS += mipconstructorownership1
mipconstructorownership1_SOURCES = \
  MIP_Problem/constructorownership1.cc boxallocationfixture.hh
mipconstructorownership1_LDADD = $(fpu1_LDADD)
mipconstructorownership1_LDFLAGS = -static
endif ENABLE_STATIC

TESTS += bdshapesemanticqueries1 octagonalshapesemanticqueries1 \
  bdshapesupportconversion1 octagonalshapesupportconversion1 \
  bdshapeaffinecachereduction1 bdshapeaffineunboundedproducts1
check_PROGRAMS += bdshapesemanticqueries1 octagonalshapesemanticqueries1 \
  bdshapesupportconversion1 octagonalshapesupportconversion1 \
  bdshapeaffinecachereduction1 bdshapeaffineunboundedproducts1

bdshapesemanticqueries1_SOURCES = BD_Shape/semanticqueries1.cc
bdshapesemanticqueries1_CPPFLAGS = $(AM_CPPFLAGS) -I$(srcdir) -I$(top_srcdir)/utils
bdshapesemanticqueries1_LDADD = $(float1_LDADD)
octagonalshapesemanticqueries1_SOURCES = Octagonal_Shape/semanticqueries1.cc
octagonalshapesemanticqueries1_CPPFLAGS = $(AM_CPPFLAGS) -I$(srcdir) -I$(top_srcdir)/utils
octagonalshapesemanticqueries1_LDADD = $(float1_LDADD)
bdshapesupportconversion1_SOURCES = BD_Shape/supportconversion1.cc
bdshapesupportconversion1_CPPFLAGS = $(AM_CPPFLAGS) -I$(srcdir) -I$(top_srcdir)/utils
bdshapesupportconversion1_LDADD = $(float1_LDADD)
octagonalshapesupportconversion1_SOURCES = Octagonal_Shape/supportconversion1.cc
octagonalshapesupportconversion1_CPPFLAGS = $(AM_CPPFLAGS) -I$(srcdir) -I$(top_srcdir)/utils
octagonalshapesupportconversion1_LDADD = $(float1_LDADD)
bdshapeaffinecachereduction1_SOURCES = BD_Shape/affinecachereduction1.cc
bdshapeaffinecachereduction1_CPPFLAGS = $(AM_CPPFLAGS) -I$(srcdir) -I$(top_srcdir)/utils
bdshapeaffinecachereduction1_LDADD = $(float1_LDADD)
bdshapeaffineunboundedproducts1_SOURCES = BD_Shape/affineunboundedproducts1.cc
bdshapeaffineunboundedproducts1_CPPFLAGS = $(AM_CPPFLAGS) -I$(srcdir) -I$(top_srcdir)/utils
bdshapeaffineunboundedproducts1_LDADD = $(float1_LDADD)

TESTS += numericexactnessnostatus1
check_PROGRAMS += numericexactnessnostatus1
numericexactnessnostatus1_SOURCES = numericexactnessnostatus1.cc
numericexactnessnostatus1_LDADD = $(fpu1_LDADD)

TESTS += intervalresultsspec1
check_PROGRAMS += intervalresultsspec1
intervalresultsspec1_SOURCES = intervalresultsspec1.cc
intervalresultsspec1_LDADD = $(float1_LDADD)

if ENABLE_STATIC
TESTS += polyhedronconstraintconversionfailure1
check_PROGRAMS += polyhedronconstraintconversionfailure1
polyhedronconstraintconversionfailure1_SOURCES = \
  polyhedronconstraintconversionfailure1.cc throw_on_allocation.hh
polyhedronconstraintconversionfailure1_LDADD = $(float1_LDADD)
polyhedronconstraintconversionfailure1_LDFLAGS = -static
endif ENABLE_STATIC

TESTS += requirementslinks1.sh
EXTRA_DIST += requirementslinks1.sh

TESTS += octagonalshapecoordinatesspec1
check_PROGRAMS += octagonalshapecoordinatesspec1
octagonalshapecoordinatesspec1_SOURCES = octagonalshapecoordinatesspec1.cc \
  octagonalshapecoordinateoracle.hh octagonalshapeoperationoracle.hh \
  octagonalshapevalueoracle.hh bdshapeconversionoracle.hh \
  bdshapevalueoracle.hh boxrefinementoracle.hh boxsetoracle.hh
octagonalshapecoordinatesspec1_LDADD = $(float1_LDADD)

if ENABLE_STATIC
TESTS += octagonalshapecoordinateallocationsspec1
check_PROGRAMS += octagonalshapecoordinateallocationsspec1
octagonalshapecoordinateallocationsspec1_SOURCES = \
  octagonalshapecoordinateallocationsspec1.cc octagonalshapecoordinateoracle.hh \
  octagonalshapeoperationoracle.hh octagonalshapevalueoracle.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh boxallocationfixture.hh
octagonalshapecoordinateallocationsspec1_LDADD = $(float1_LDADD)
octagonalshapecoordinateallocationsspec1_LDFLAGS = -static
endif ENABLE_STATIC

EXTRA_DIST += octagonalshapecoordinatespublic1.cc

TESTS += octagonalshapeaffinespec1
check_PROGRAMS += octagonalshapeaffinespec1
octagonalshapeaffinespec1_SOURCES = octagonalshapeaffinespec1.cc bdshapeaffineoracle.hh octagonalshapeconversionoracle.hh octagonalshapevalueoracle.hh bdshapeconversionoracle.hh bdshapevalueoracle.hh boxrefinementoracle.hh boxsetoracle.hh
octagonalshapeaffinespec1_LDADD = $(float1_LDADD)

TESTS += octagonalshapeconvergencespec1
check_PROGRAMS += octagonalshapeconvergencespec1
octagonalshapeconvergencespec1_SOURCES = octagonalshapeconvergencespec1.cc  octagonalshapevalueoracle.hh bdshapeconversionoracle.hh bdshapevalueoracle.hh boxrefinementoracle.hh boxsetoracle.hh
octagonalshapeconvergencespec1_LDADD = $(float1_LDADD)

TESTS += boxpublicstatespec1
check_PROGRAMS += boxpublicstatespec1
boxpublicstatespec1_SOURCES = boxpublicstatespec1.cc
boxpublicstatespec1_LDADD = $(fpu1_LDADD)

if ENABLE_STATIC
TESTS += octagonalshapeaffineallocationsspec1
check_PROGRAMS += octagonalshapeaffineallocationsspec1
octagonalshapeaffineallocationsspec1_SOURCES = octagonalshapeaffineallocationsspec1.cc bdshapeaffineoracle.hh octagonalshapeconversionoracle.hh octagonalshapevalueoracle.hh bdshapeconversionoracle.hh bdshapevalueoracle.hh boxrefinementoracle.hh boxsetoracle.hh boxallocationfixture.hh
octagonalshapeaffineallocationsspec1_LDADD = $(float1_LDADD)
octagonalshapeaffineallocationsspec1_LDFLAGS = -static
endif ENABLE_STATIC

if ENABLE_STATIC
TESTS += octagonalshapeconvergenceallocationsspec1
check_PROGRAMS += octagonalshapeconvergenceallocationsspec1
octagonalshapeconvergenceallocationsspec1_SOURCES = octagonalshapeconvergenceallocationsspec1.cc  octagonalshapevalueoracle.hh bdshapeconversionoracle.hh bdshapevalueoracle.hh boxrefinementoracle.hh boxsetoracle.hh boxallocationfixture.hh
octagonalshapeconvergenceallocationsspec1_LDADD = $(float1_LDADD)
octagonalshapeconvergenceallocationsspec1_LDFLAGS = -static
endif ENABLE_STATIC

EXTRA_DIST += boxstatepublic1.cc octagonalshapeaffinepublic1.cc \
  octagonalshapeconvergencepublic1.cc

TESTS += shapeunsignedaffinespec1
check_PROGRAMS += shapeunsignedaffinespec1
shapeunsignedaffinespec1_SOURCES = \
  shapeunsignedaffinespec1.cc bdshapeaffineoracle.hh \
  octagonalshapevalueoracle.hh bdshapeconversionoracle.hh \
  bdshapevalueoracle.hh boxrefinementoracle.hh boxsetoracle.hh
shapeunsignedaffinespec1_LDADD = $(float1_LDADD)

EXTRA_DIST += octagonalshapeevolutionpublic1.cc
CLEANFILES += octagonalshapeevolution-installed$(EXEEXT) \
  octagonalshapeevolution-manual-installed$(EXEEXT)

TESTS += octagonalshapeevolutionspec1
check_PROGRAMS += octagonalshapeevolutionspec1
octagonalshapeevolutionspec1_SOURCES = \
  octagonalshapeevolutionspec1.cc octagonalshapeevolutionoracle.hh \
  octagonalshapevalueoracle.hh bdshapeevolutionoracle.hh \
  bdshapeconvergenceoracle.hh bdshapeoperationoracle.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxqueryoracle.hh boxrefinementoracle.hh \
  boxsetoracle.hh wrappingoracle.hh
octagonalshapeevolutionspec1_LDADD = $(float1_LDADD)

if ENABLE_STATIC
TESTS += octagonalshapeevolutionfailure1
check_PROGRAMS += octagonalshapeevolutionfailure1
octagonalshapeevolutionfailure1_SOURCES = \
  octagonalshapeevolutionfailure1.cc octagonalshapeevolutionoracle.hh \
  octagonalshapevalueoracle.hh bdshapeevolutionoracle.hh \
  bdshapeconvergenceoracle.hh bdshapeoperationoracle.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxqueryoracle.hh boxrefinementoracle.hh \
  boxsetoracle.hh wrappingoracle.hh \
  boxallocationfixture.hh
octagonalshapeevolutionfailure1_LDADD = $(float1_LDADD)
octagonalshapeevolutionfailure1_LDFLAGS = -static
endif ENABLE_STATIC

EXTRA_DIST += octagonalshapedistancepublic1.cc octagonalshapetextmemorypublic1.cc
CLEANFILES += octagonalshapedistance-installed$(EXEEXT) \
  octagonalshapedistance-manual-installed$(EXEEXT) \
  octagonalshapetextmemory-installed$(EXEEXT) \
  octagonalshapetextmemory-manual-installed$(EXEEXT)

TESTS += octagonalshapedistancespec1
check_PROGRAMS += octagonalshapedistancespec1
octagonalshapedistancespec1_SOURCES = \
  octagonalshapedistancespec1.cc octagonalshapedistanceoracle.hh \
  octagonalshapevalueoracle.hh bdshapedistanceoracle.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh
octagonalshapedistancespec1_LDADD = $(float1_LDADD)

if ENABLE_STATIC
TESTS += octagonalshapedistancefailure1 octagonalshapetextmemoryspec1
check_PROGRAMS += octagonalshapedistancefailure1 octagonalshapetextmemoryspec1
octagonalshapedistancefailure1_SOURCES = \
  octagonalshapedistancefailure1.cc octagonalshapedistanceoracle.hh \
  octagonalshapevalueoracle.hh bdshapedistanceoracle.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxallocationfixture.hh boxrefinementoracle.hh boxsetoracle.hh
octagonalshapedistancefailure1_LDADD = $(float1_LDADD)
octagonalshapedistancefailure1_LDFLAGS = -static
octagonalshapetextmemoryspec1_SOURCES = \
  octagonalshapetextmemoryspec1.cc boxallocationfixture.hh
octagonalshapetextmemoryspec1_LDADD = $(float1_LDADD)
octagonalshapetextmemoryspec1_LDFLAGS = -static
endif ENABLE_STATIC

EXTRA_DIST += octagonalshapeintervalexportpublic1.cc
CLEANFILES += octagonalshapeintervalexport-installed$(EXEEXT) \
  octagonalshapeintervalexport-manual-installed$(EXEEXT)

TESTS += octagonalshapesaturationspec1 octagonalshapeintervalexportspec1
check_PROGRAMS += octagonalshapesaturationspec1 octagonalshapeintervalexportspec1
octagonalshapesaturationspec1_SOURCES = \
  octagonalshapesaturationspec1.cc octagonalshapevalueoracle.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  boxrefinementoracle.hh boxsetoracle.hh
octagonalshapesaturationspec1_LDADD = $(float1_LDADD)
octagonalshapeintervalexportspec1_SOURCES = octagonalshapeintervalexportspec1.cc
octagonalshapeintervalexportspec1_LDADD = $(float1_LDADD)

EXTRA_DIST += octagonalshapeintervalformpublic1.cc
CLEANFILES += octagonalshapeintervalform-installed$(EXEEXT) \
  octagonalshapeintervalform-manual-installed$(EXEEXT)

TESTS += octagonalshapeintervalformspec1
check_PROGRAMS += octagonalshapeintervalformspec1
octagonalshapeintervalformspec1_SOURCES = \
  octagonalshapeintervalformspec1.cc bdshapefiltersoracle.hh \
  bdshapeaffineoracle.hh bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  octagonalshapevalueoracle.hh boxrefinementoracle.hh boxsetoracle.hh
octagonalshapeintervalformspec1_LDADD = $(float1_LDADD)

if ENABLE_STATIC
TESTS += octagonalshapeintervalformfailure1
check_PROGRAMS += octagonalshapeintervalformfailure1
octagonalshapeintervalformfailure1_SOURCES = \
  octagonalshapeintervalformfailure1.cc bdshapefiltersoracle.hh \
  bdshapeaffineoracle.hh bdshapeconversionoracle.hh bdshapevalueoracle.hh \
  octagonalshapevalueoracle.hh boxrefinementoracle.hh boxsetoracle.hh \
  boxallocationfixture.hh
octagonalshapeintervalformfailure1_LDADD = $(float1_LDADD)
octagonalshapeintervalformfailure1_LDFLAGS = -static
endif ENABLE_STATIC

TESTS += gridvaluesspec1 gridvaluespublic1
check_PROGRAMS += gridvaluesspec1 gridvaluespublic1
gridvaluesspec1_SOURCES = gridvaluesspec1.cc gridvalueoracle.hh
gridvaluesspec1_LDADD = $(float1_LDADD)
gridvaluespublic1_SOURCES = gridvaluespublic1.cc
gridvaluespublic1_LDADD = $(fpu1_LDADD)

if ENABLE_STATIC
TESTS += gridvaluesfailure1
check_PROGRAMS += gridvaluesfailure1
gridvaluesfailure1_SOURCES = gridvaluesfailure1.cc gridvalueoracle.hh boxallocationfixture.hh
gridvaluesfailure1_LDADD = $(float1_LDADD)
gridvaluesfailure1_LDFLAGS = -static
endif ENABLE_STATIC

CLEANFILES += gridvalues-installed$(EXEEXT) gridvalues-manual-installed$(EXEEXT)

TESTS += gridrelationsspec1 gridrelationspublic1 gridrelationsportable1
check_PROGRAMS += gridrelationsspec1 gridrelationspublic1 gridrelationsportable1
gridrelationsspec1_SOURCES = gridrelationsspec1.cc gridrelationoracle.hh gridvalueoracle.hh
gridrelationsspec1_LDADD = $(float1_LDADD)
gridrelationspublic1_SOURCES = gridrelationspublic1.cc
gridrelationspublic1_LDADD = $(fpu1_LDADD)
# Compile the self-contained public header with overflow built-ins disabled.
gridrelationsportable1_SOURCES = gridrelationspublic1.cc
gridrelationsportable1_CPPFLAGS = $(AM_CPPFLAGS) \
  -DPPL_DISABLE_INTEGER_OVERFLOW_BUILTINS
gridrelationsportable1_LDADD = $(fpu1_LDADD)
if ENABLE_STATIC
TESTS += gridrelationsfailure1
check_PROGRAMS += gridrelationsfailure1
gridrelationsfailure1_SOURCES = gridrelationsfailure1.cc gridvalueoracle.hh boxallocationfixture.hh
gridrelationsfailure1_LDADD = $(float1_LDADD)
gridrelationsfailure1_LDFLAGS = -static
endif

TESTS += gridpersistencespec1 gridpersistencepublic1
check_PROGRAMS += gridpersistencespec1 gridpersistencepublic1
gridpersistencespec1_SOURCES = gridpersistencespec1.cc gridpersistenceoracle.hh gridvalueoracle.hh boxallocationfixture.hh
gridpersistencespec1_LDADD = $(float1_LDADD)
gridpersistencepublic1_SOURCES = gridpersistencepublic1.cc
gridpersistencepublic1_LDADD = $(fpu1_LDADD)
if ENABLE_STATIC
TESTS += gridpersistencefailure1
check_PROGRAMS += gridpersistencefailure1
gridpersistencefailure1_SOURCES = gridpersistencefailure1.cc gridpersistenceoracle.hh gridvalueoracle.hh boxallocationfixture.hh
gridpersistencefailure1_LDADD = $(float1_LDADD)
gridpersistencefailure1_LDFLAGS = -static
endif

TESTS += gridscalarqueryspec1 gridscalarquerypublic1
check_PROGRAMS += gridscalarqueryspec1 gridscalarquerypublic1
gridscalarqueryspec1_SOURCES = gridscalarqueryspec1.cc gridscalarqueryoracle.hh gridvalueoracle.hh
gridscalarqueryspec1_LDADD = $(float1_LDADD)
gridscalarquerypublic1_SOURCES = gridscalarquerypublic1.cc
gridscalarquerypublic1_LDADD = $(fpu1_LDADD)
if ENABLE_STATIC
TESTS += gridscalarqueryfailure1
check_PROGRAMS += gridscalarqueryfailure1
gridscalarqueryfailure1_SOURCES = gridscalarqueryfailure1.cc gridvalueoracle.hh boxallocationfixture.hh
gridscalarqueryfailure1_LDADD = $(float1_LDADD)
gridscalarqueryfailure1_LDFLAGS = -static
endif

TESTS += gridinsertionspec1 gridinsertionpublic1
check_PROGRAMS += gridinsertionspec1 gridinsertionpublic1
gridinsertionspec1_SOURCES = gridinsertionspec1.cc gridinsertionoracle.hh gridrelationoracle.hh gridvalueoracle.hh
gridinsertionspec1_LDADD = $(float1_LDADD)
gridinsertionpublic1_SOURCES = gridinsertionpublic1.cc
gridinsertionpublic1_LDADD = $(fpu1_LDADD)
if ENABLE_STATIC
TESTS += gridinsertionfailure1
check_PROGRAMS += gridinsertionfailure1
gridinsertionfailure1_SOURCES = gridinsertionfailure1.cc gridvalueoracle.hh boxallocationfixture.hh
gridinsertionfailure1_LDADD = $(float1_LDADD)
gridinsertionfailure1_LDFLAGS = -static
endif

TESTS += gridsingleinsertionspec1
check_PROGRAMS += gridsingleinsertionspec1
gridsingleinsertionspec1_SOURCES = gridsingleinsertionspec1.cc gridinsertionoracle.hh gridrelationoracle.hh gridvalueoracle.hh
gridsingleinsertionspec1_LDADD = $(float1_LDADD)

TESTS += gridoperationsspec1 gridrefinementspec1 gridconvergencespec1 gridaffineborrow1
check_PROGRAMS += gridoperationsspec1 gridrefinementspec1 gridconvergencespec1 gridaffineborrow1
gridoperationsspec1_SOURCES = gridoperationsspec1.cc gridinsertionoracle.hh gridrelationoracle.hh gridvalueoracle.hh
gridoperationsspec1_LDADD = $(float1_LDADD)
gridrefinementspec1_SOURCES = gridrefinementspec1.cc
gridrefinementspec1_LDADD = $(float1_LDADD)
gridconvergencespec1_SOURCES = gridconvergencespec1.cc gridinsertionoracle.hh gridrelationoracle.hh gridvalueoracle.hh
gridconvergencespec1_LDADD = $(float1_LDADD)
gridaffineborrow1_SOURCES = gridaffineborrow1.cc
gridaffineborrow1_LDADD = $(float1_LDADD)

if ENABLE_STATIC
TESTS += gridoperationsfailure1
check_PROGRAMS += gridoperationsfailure1
gridoperationsfailure1_SOURCES = gridoperationsfailure1.cc gridvalueoracle.hh boxallocationfixture.hh
gridoperationsfailure1_LDADD = $(float1_LDADD)
gridoperationsfailure1_LDFLAGS = -static
endif

TESTS += gridedgespec1
check_PROGRAMS += gridedgespec1
gridedgespec1_SOURCES = gridedgespec1.cc
gridedgespec1_LDADD = $(float1_LDADD)

TESTS += \
polyhedralaffineborrow1 polyhedronvaluesspec1 \
polyhedronaffinespec1 polyhedronintervalformspec1
check_PROGRAMS += \
polyhedralaffineborrow1 polyhedronvaluesspec1 \
polyhedronaffinespec1 polyhedronintervalformspec1
polyhedralaffineborrow1_SOURCES = polyhedralaffineborrow1.cc
polyhedralaffineborrow1_LDADD = $(float1_LDADD)
polyhedronvaluesspec1_SOURCES = polyhedronvaluesspec1.cc
polyhedronvaluesspec1_LDADD = $(float1_LDADD)
polyhedronaffinespec1_SOURCES = \
polyhedronaffinespec1.cc polyhedronaffineoracle.hh \
boxaffinetransferoracle.hh boxrefinementoracle.hh \
bdshapeconversionoracle.hh bdshapevalueoracle.hh
polyhedronaffinespec1_LDADD = $(float1_LDADD)
polyhedronintervalformspec1_SOURCES = polyhedronintervalformspec1.cc
polyhedronintervalformspec1_LDADD = $(float1_LDADD)

TESTS += polyhedronpersistencespec1
check_PROGRAMS += polyhedronpersistencespec1
polyhedronpersistencespec1_SOURCES = polyhedronpersistencespec1.cc
polyhedronpersistencespec1_LDADD = $(float1_LDADD)

# Borrowed expression views, widening dispatch and text-output utilities.
TESTS += expressionadaptersspec1 wideningfunctionspec1 wrapstringspec1
check_PROGRAMS += expressionadaptersspec1 wideningfunctionspec1 wrapstringspec1
expressionadaptersspec1_SOURCES = expressionadaptersspec1.cc
expressionadaptersspec1_LDADD = $(float1_LDADD)
wideningfunctionspec1_SOURCES = wideningfunctionspec1.cc
wideningfunctionspec1_LDADD = $(float1_LDADD)
wrapstringspec1_SOURCES = wrapstringspec1.cc
wrapstringspec1_LDADD = $(float1_LDADD)

TESTS += shapeconstantqueryspec1
check_PROGRAMS += shapeconstantqueryspec1
shapeconstantqueryspec1_SOURCES = shapeconstantqueryspec1.cc
shapeconstantqueryspec1_LDADD = $(float1_LDADD)

TESTS += generatormetricsspec1
check_PROGRAMS += generatormetricsspec1
generatormetricsspec1_SOURCES = generatormetricsspec1.cc
generatormetricsspec1_LDADD = $(float1_LDADD)

TESTS += floatrepresentationsspec1 assertionsspec1 assertionsreleasespec1
check_PROGRAMS += floatrepresentationsspec1 assertionsspec1 assertionsreleasespec1
floatrepresentationsspec1_SOURCES = floatrepresentationsspec1.cc
floatrepresentationsspec1_LDADD = $(float1_LDADD)
assertionsspec1_SOURCES = assertionsspec1.cc
assertionsspec1_LDADD = $(float1_LDADD)
assertionsreleasespec1_SOURCES = assertionsspec1.cc
assertionsreleasespec1_CPPFLAGS = $(AM_CPPFLAGS) -DNDEBUG
assertionsreleasespec1_LDADD = $(float1_LDADD)

TESTS += assertionmacroexpressionspec1 assertionmacroexpressionreleasespec1
check_PROGRAMS += assertionmacroexpressionspec1 assertionmacroexpressionreleasespec1
assertionmacroexpressionspec1_SOURCES = assertionmacroexpressionspec1.cc
assertionmacroexpressionspec1_LDADD = $(float1_LDADD)
assertionmacroexpressionreleasespec1_SOURCES = assertionmacroexpressionspec1.cc
assertionmacroexpressionreleasespec1_CPPFLAGS = $(AM_CPPFLAGS) -DNDEBUG
assertionmacroexpressionreleasespec1_LDADD = $(float1_LDADD)

TESTS += readonlyiteratorsspec1
check_PROGRAMS += readonlyiteratorsspec1
readonlyiteratorsspec1_SOURCES = readonlyiteratorsspec1.cc
readonlyiteratorsspec1_LDADD = $(float1_LDADD)

# Standalone variants isolate optional profiling and replace only its clock.
TESTS += weightprofilerspec1 weightprofilerdebugspec1 weightprofilerordinaryspec1
check_PROGRAMS += weightprofilerspec1 weightprofilerdebugspec1 weightprofilerordinaryspec1
weightprofilerspec1_SOURCES = weightprofilerspec1.cc weightprofilerimpl1.cc weightprofilertestclock.hh
weightprofilerspec1_CPPFLAGS = $(AM_CPPFLAGS) -DNDEBUG -DPPL_PROFILE_ADD_WEIGHT=1 -DPPL_TEST_WEIGHT_PROFILE=1
weightprofilerdebugspec1_SOURCES = $(weightprofilerspec1_SOURCES)
weightprofilerdebugspec1_CPPFLAGS = $(AM_CPPFLAGS) -UNDEBUG -DPPL_TEST_WEIGHT_ASSERTIONS=1 -DPPL_PROFILE_ADD_WEIGHT=1 -DPPL_TEST_WEIGHT_PROFILE=0
weightprofilerordinaryspec1_SOURCES = $(weightprofilerspec1_SOURCES)
weightprofilerordinaryspec1_CPPFLAGS = $(AM_CPPFLAGS) -DNDEBUG -DPPL_PROFILE_ADD_WEIGHT=0 -DPPL_TEST_WEIGHT_PROFILE=0
weightprofilerspec1_LDADD =
weightprofilerdebugspec1_LDADD =
weightprofilerordinaryspec1_LDADD =

TESTS += statushelpersspec1 statusloadpublic1
check_PROGRAMS += statushelpersspec1 statusloadpublic1
statushelpersspec1_SOURCES = statushelpersspec1.cc
statushelpersspec1_LDADD = $(fpu1_LDADD)
statusloadpublic1_SOURCES = statusloadpublic1.cc
statusloadpublic1_LDADD = $(float1_LDADD)

TESTS += expressionbackendspec1
check_PROGRAMS += expressionbackendspec1
expressionbackendspec1_SOURCES = expressionbackendspec1.cc
expressionbackendspec1_LDADD = $(float1_LDADD)

TESTS += checkedmovespec1 coefficientrelocationspec1 scalaradaptersspec1
check_PROGRAMS += checkedmovespec1 coefficientrelocationspec1 scalaradaptersspec1
checkedmovespec1_SOURCES = checkedmovespec1.cc
checkedmovespec1_LDADD = $(float1_LDADD)
coefficientrelocationspec1_SOURCES = coefficientrelocationspec1.cc
coefficientrelocationspec1_LDADD = $(float1_LDADD)
scalaradaptersspec1_SOURCES = scalaradaptersspec1.cc
scalaradaptersspec1_LDADD = $(float1_LDADD)

TESTS += scalaradapterspreinit1
check_PROGRAMS += scalaradapterspreinit1
scalaradapterspreinit1_SOURCES = scalaradapterspreinit1.cc
scalaradapterspreinit1_LDADD = $(fpu1_LDADD)

TESTS += descriptorequalityspec1 pipcolumnsspec1
check_PROGRAMS += descriptorequalityspec1 pipcolumnsspec1
descriptorequalityspec1_SOURCES = descriptorequalityspec1.cc
descriptorequalityspec1_LDADD = $(float1_LDADD)
pipcolumnsspec1_SOURCES = pipcolumnsspec1.cc
pipcolumnsspec1_LDADD = $(float1_LDADD)

# Shared clone allocation interception is a separate capability-gated scope.
TESTS += pipcloneallocationsspec1
check_PROGRAMS += pipcloneallocationsspec1
pipcloneallocationsspec1_SOURCES = pipcloneallocationsspec1.cc
pipcloneallocationsspec1_LDADD = $(float1_LDADD)

TESTS += shapequerycertificatespec1
check_PROGRAMS += shapequerycertificatespec1
shapequerycertificatespec1_SOURCES = shapequerycertificatespec1.cc
shapequerycertificatespec1_LDADD = $(float1_LDADD)

# Independent regression controls for native storage and value contracts.
TESTS += dbrowobjectlimits1
check_PROGRAMS += dbrowobjectlimits1
dbrowobjectlimits1_SOURCES = dbrowobjectlimits1.cc
dbrowobjectlimits1_LDADD = $(fpu1_LDADD)
TESTS += intervalinactivearithmetic1
check_PROGRAMS += intervalinactivearithmetic1
intervalinactivearithmetic1_SOURCES = intervalinactivearithmetic1.cc
intervalinactivearithmetic1_LDADD = $(fpu1_LDADD)
TESTS += gridcertificateassignment1
check_PROGRAMS += gridcertificateassignment1
gridcertificateassignment1_SOURCES = gridcertificateassignment1.cc
gridcertificateassignment1_LDADD = $(fpu1_LDADD)

TESTS += pplconfigflagsspec1
check_PROGRAMS += pplconfigflagsspec1
pplconfigflagsspec1_SOURCES = pplconfigflagsspec1.cc
pplconfigflagsspec1_LDADD =

TESTS += intervalnativecomplementspec1
check_PROGRAMS += intervalnativecomplementspec1
intervalnativecomplementspec1_SOURCES = intervalnativecomplementspec1.cc
intervalnativecomplementspec1_LDADD = $(float1_LDADD)

# Exercise numeric exponent failure propagation with short bounded tokens.
TESTS += numericexponentstatus1
check_PROGRAMS += numericexponentstatus1
numericexponentstatus1_SOURCES = numericexponentstatus1.cc
numericexponentstatus1_LDADD = $(float1_LDADD)

# Reject exponent expansions beyond the documented input limit.
TESTS += numericexponentlimit1
check_PROGRAMS += numericexponentlimit1
numericexponentlimit1_SOURCES = numericexponentlimit1.cc
numericexponentlimit1_LDADD = $(float1_LDADD)

TESTS += generalizedaffineboundsspec1
check_PROGRAMS += generalizedaffineboundsspec1
generalizedaffineboundsspec1_SOURCES = generalizedaffineboundsspec1.cc
generalizedaffineboundsspec1_LDADD = $(float1_LDADD)

TESTS += generalizedaffineguardsspec1
check_PROGRAMS += generalizedaffineguardsspec1
generalizedaffineguardsspec1_SOURCES = generalizedaffineguardsspec1.cc
generalizedaffineguardsspec1_LDADD = $(float1_LDADD)

TESTS += nnccertificatecompatibility1
check_PROGRAMS += nnccertificatecompatibility1
nnccertificatecompatibility1_SOURCES = nnccertificatecompatibility1.cc
nnccertificatecompatibility1_LDADD = $(float1_LDADD)

TESTS += boxpolyhedronpropagation1
check_PROGRAMS += boxpolyhedronpropagation1
boxpolyhedronpropagation1_SOURCES = boxpolyhedronpropagation1.cc
boxpolyhedronpropagation1_LDADD = $(float1_LDADD)

TESTS += bitrowreuse1
check_PROGRAMS += bitrowreuse1
bitrowreuse1_SOURCES = bitrowreuse1.cc
bitrowreuse1_LDADD = $(fpu1_LDADD)

TESTS += generatorsparsedistances1
check_PROGRAMS += generatorsparsedistances1
generatorsparsedistances1_SOURCES = generatorsparsedistances1.cc
generatorsparsedistances1_LDADD = $(float1_LDADD)

TESTS += gridconstcaches1
check_PROGRAMS += gridconstcaches1
gridconstcaches1_SOURCES = gridconstcaches1.cc
gridconstcaches1_LDADD = $(float1_LDADD)

TESTS += pipconstcaches1
check_PROGRAMS += pipconstcaches1
pipconstcaches1_SOURCES = pipconstcaches1.cc
pipconstcaches1_LDADD = $(float1_LDADD)

TESTS += bitrowunioncount1
check_PROGRAMS += bitrowunioncount1
bitrowunioncount1_SOURCES = bitrowunioncount1.cc
bitrowunioncount1_LDADD = $(fpu1_LDADD)

if ENABLE_STATIC
TESTS += generatorconstructionallocationsspec1
check_PROGRAMS += generatorconstructionallocationsspec1
generatorconstructionallocationsspec1_SOURCES = \
  generatorconstructionallocationsspec1.cc generatorconstructionfixture.hh \
  bdshapeconversionoracle.hh bdshapevalueoracle.hh boxrefinementoracle.hh \
  boxsetoracle.hh boxallocationfixture.hh
generatorconstructionallocationsspec1_LDADD = $(float1_LDADD)
generatorconstructionallocationsspec1_LDFLAGS = -static
endif ENABLE_STATIC

EXTRA_DIST += README.md

TESTS += floatingbezout1
check_PROGRAMS += floatingbezout1
floatingbezout1_SOURCES = floatingbezout1.cc
floatingbezout1_LDADD = $(float1_LDADD)

TESTS += extendeddivisorcontract1
check_PROGRAMS += extendeddivisorcontract1
extendeddivisorcontract1_SOURCES = extendeddivisorcontract1.cc
extendeddivisorcontract1_LDADD = $(float1_LDADD)

TESTS += smallconstantassign1
check_PROGRAMS += smallconstantassign1
smallconstantassign1_SOURCES = smallconstantassign1.cc
smallconstantassign1_LDADD = $(float1_LDADD)

TESTS += affinecontractmatrix1
check_PROGRAMS += affinecontractmatrix1
affinecontractmatrix1_SOURCES = affinecontractmatrix1.cc
affinecontractmatrix1_LDADD = $(float1_LDADD)

# Public-header worker example; ordinary builds report an explicit skip.
TESTS += threadsafepublic1
check_PROGRAMS += threadsafepublic1
threadsafepublic1_SOURCES = threadsafepublic1.cc
threadsafepublic1_LDADD = $(fpu1_LDADD)

TESTS += interfacedboxpolicies1
check_PROGRAMS += interfacedboxpolicies1
interfacedboxpolicies1_SOURCES = interfacedboxpolicies1.cc
interfacedboxpolicies1_CPPFLAGS = $(AM_CPPFLAGS) -I$(top_srcdir)/interfaces
interfacedboxpolicies1_LDADD = $(float1_LDADD)

# Exercise the raw primitive contract independently of checked policy dispatch.
TESTS += integeroverflowspec1 integeroverflowportable1
check_PROGRAMS += integeroverflowspec1 integeroverflowportable1
integeroverflowspec1_SOURCES = integeroverflowspec1.cc
integeroverflowspec1_LDADD = @extra_libraries@
integeroverflowportable1_SOURCES = integeroverflowspec1.cc
integeroverflowportable1_CPPFLAGS = $(AM_CPPFLAGS) -DPPL_DISABLE_INTEGER_OVERFLOW_BUILTINS
integeroverflowportable1_LDADD = @extra_libraries@

EXTRA_DIST += ppl_test_capabilities.sh test_capabilities.am \
  ppl_capability_driver.sh ppl_serial_capabilities.sh test-capabilities.tsv \
  check_test_capabilities.py

TESTS += rationalreference1
check_PROGRAMS += rationalreference1
rationalreference1_SOURCES = rationalreference1.cc rationalreference.hh
rationalreference1_LDADD = $(float1_LDADD)

TESTS += exactboundedworking1
check_PROGRAMS += exactboundedworking1
exactboundedworking1_SOURCES = exactboundedworking1.cc

# Constraint-readable C++20 inputs, single-pass ownership and sentinel coverage.
TESTS += constraintinput1
check_PROGRAMS += constraintinput1
constraintinput1_SOURCES = constraintinput1.cc throw_on_allocation.hh
constraintinput1_LDADD = $(fpu1_LDADD)

# Nonthrowing row-owner transfers and cached-end/view lifetime contracts.
TESTS += rowmovespec1
check_PROGRAMS += rowmovespec1
rowmovespec1_SOURCES = rowmovespec1.cc throw_on_allocation.hh
rowmovespec1_LDADD = $(float1_LDADD)

# Consuming system constructors and source-preserving const-rvalue copies.
TESTS += recyclingconstructors1
check_PROGRAMS += recyclingconstructors1
recyclingconstructors1_SOURCES = recyclingconstructors1.cc
recyclingconstructors1_LDADD = $(float1_LDADD)

# Consuming row and whole-system insertion interfaces.
TESTS += consuminginsertions1
check_PROGRAMS += consuminginsertions1
consuminginsertions1_SOURCES = consuminginsertions1.cc
consuminginsertions1_LDADD = $(float1_LDADD)

TESTS += rowtransferspec1
check_PROGRAMS += rowtransferspec1
rowtransferspec1_SOURCES = rowtransferspec1.cc
rowtransferspec1_LDADD = $(float1_LDADD)

TESTS += systemconversionspec1
check_PROGRAMS += systemconversionspec1
systemconversionspec1_SOURCES = systemconversionspec1.cc
systemconversionspec1_LDADD = $(float1_LDADD)

TESTS += systembulktransferspec1
check_PROGRAMS += systembulktransferspec1
systembulktransferspec1_SOURCES = systembulktransferspec1.cc
systembulktransferspec1_LDADD = $(float1_LDADD)

TESTS += gridconsuminginsertions1
check_PROGRAMS += gridconsuminginsertions1
gridconsuminginsertions1_SOURCES = gridconsuminginsertions1.cc
gridconsuminginsertions1_LDADD = $(float1_LDADD)

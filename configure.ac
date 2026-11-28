#/** @file
# @satisfies PPL-SPEC-001701 Selects language modes and checks required native prerequisites.
# @satisfies PPL-SPEC-001702 Selects optional components and reports unavailable prerequisites.
# */
# Autoconf source file for the Parma Polyhedra Library.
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

# Process this file with Autoconf to produce a configure script.

# Every other copy of the package version number gets its value from here.
AC_INIT([the Parma Polyhedra Library],[2.0pre1],[https://github.com/BUGSENG/PPL/issues],[ppl])

# Minimum Autoconf version required.
AC_PREREQ([2.69])

# Make sure the sources are there.
AC_CONFIG_SRCDIR(src/Polyhedron_public.cc)

# Specify the location of additional local Autoconf macros.
AC_CONFIG_MACRO_DIR([m4])

# Determine the system type and set output variables to the names of
# the canonical system types.
AC_CANONICAL_HOST

# The tests use the parallel harness enabled by default in Automake 1.13.
AM_INIT_AUTOMAKE([foreign no-define dist-bzip2 dist-zip dist-xz tar-ustar silent-rules 1.13])

AC_SUBST(VERSION)

# Version number machinery.
changequote(<<, >>)dnl
if test -n "`expr $VERSION : '\([0-9]*\)\.[0-9]*\.[0-9]*'`"
then
  PPL_VERSION_MAJOR=`expr $VERSION : '\([0-9]*\)\.[0-9]*\.[0-9]*'`
  PPL_VERSION_MINOR=`expr $VERSION : '[0-9]*\.\([0-9]*\)\.[0-9]*'`
  PPL_VERSION_REVISION=`expr $VERSION : '[0-9]*\.[0-9]*\.\([0-9]*\)'`
  PPL_VERSION_BETA=`expr $VERSION : '[0-9]*\.[0-9]*\.[0-9]*pre\([0-9]*\)'`
else
  PPL_VERSION_MAJOR=`expr $VERSION : '\([0-9]*\)\.[0-9]*'`
  PPL_VERSION_MINOR=`expr $VERSION : '[0-9]*\.\([0-9]*\)'`
  PPL_VERSION_REVISION=0
  PPL_VERSION_BETA=`expr $VERSION : '[0-9]*\.[0-9]*pre\([0-9]*\)'`
fi
if test -z "$PPL_VERSION_BETA"
then
  PPL_VERSION_BETA=0
fi
changequote([, ])dnl
AC_SUBST(PPL_VERSION_MAJOR)
AC_SUBST(PPL_VERSION_MINOR)
AC_SUBST(PPL_VERSION_REVISION)
AC_SUBST(PPL_VERSION_BETA)

# Generate a configuration header file.
AC_CONFIG_HEADERS([config.h])

AH_TOP([
/* BEGIN ppl-config.h */

#ifndef PPL_ppl_config_h
#define PPL_ppl_config_h 1

/* Unique (nonzero) code for the IEEE 754 Half Precision
   floating point format.  */
#define PPL_FLOAT_IEEE754_HALF 1

/* Unique (nonzero) code for the IEEE 754 Single Precision
   floating point format.  */
#define PPL_FLOAT_IEEE754_SINGLE 2

/* Unique (nonzero) code for the IEEE 754 Double Precision
   floating point format.  */
#define PPL_FLOAT_IEEE754_DOUBLE 3

/* Unique (nonzero) code for the IEEE 754 Quad Precision
   floating point format.  */
#define PPL_FLOAT_IEEE754_QUAD 4

/* Unique (nonzero) code for the Intel Double-Extended
   floating point format.  */
#define PPL_FLOAT_INTEL_DOUBLE_EXTENDED 5
])

AH_BOTTOM([
#if defined(PPL_NDEBUG) && !defined(NDEBUG)
# define NDEBUG PPL_NDEBUG
#endif

#ifdef PPL_HAVE_STDINT_H
# include <stdint.h>
#endif

#ifdef PPL_HAVE_INTTYPES_H
# include <inttypes.h>
#endif

#define PPL_U(x) x

#endif /* !defined(PPL_ppl_config_h) */

/* END ppl-config.h */
])


# C compiler.

AC_ARG_WITH(cc,
  AS_HELP_STRING([--with-cc=XXX], [use XXX as the C compiler]),
  CC=$with_cc)

# C++ compiler.

AC_ARG_WITH(cxx,
  AS_HELP_STRING([--with-cxx=XXX], [use XXX as the C++ compiler]),
  CXX=$with_cxx)

# Read additional flags before compiler capability checks, so the checks
# use the same options as the build.
AC_ARG_WITH(cflags,
  AS_HELP_STRING([--with-cflags=XXX],
                 [add XXX to the options for the C compiler]),
  CFLAGS="$CFLAGS $with_cflags")

AC_ARG_WITH(cxxflags,
  AS_HELP_STRING([--with-cxxflags=XXX],
                 [add XXX to the options for the C++ compiler]),
  CXXFLAGS="$CXXFLAGS $with_cxxflags")

PPL_SAVE_DISTCHECK_FLAGS

# Checks for programs.

# Note that AC_PROG_CC must precede the first use of $GCC and AC_PROG_CXX
# must precede the first use of $GXX.  Note also that we do not allow
# AC_PROG_CC and AC_PROG_CXX to affect CFLAGS and CXXFLAGS.
save_CFLAGS="$CFLAGS"
AC_PROG_CC
CFLAGS="$save_CFLAGS"

# Select the C18 baseline independently of the compiler default and caller flags.
PPL_REQUIRE_C18

AM_CONDITIONAL(GCC, test x"$GCC" = xyes)

# Intel LLVM uses Clang's GNU-compatible interface.  Its optimized C main
# also needs to preserve subnormal values when calling the C++ library.
if test x"$GCC" = xyes
then
  AC_MSG_CHECKING([whether the C compiler is Intel LLVM])
  AC_LANG_PUSH(C)
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#ifndef __INTEL_LLVM_COMPILER
# error This is not the Intel LLVM compiler.
#endif
]])],
    [ICX=yes], [ICX=no])
  AC_MSG_RESULT([$ICX])
  AC_LANG_POP(C)
fi

# The clang compiler masquerades as gcc, but we want to know.
if test x"$GCC" = xyes
then
  AC_MSG_CHECKING([whether we are actually using clang])
  AC_LANG_PUSH(C)
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#ifndef __clang__
choke me
#endif
]])],
  AC_MSG_RESULT(yes)
  CLANG=yes,
  AC_MSG_RESULT(no)
  CLANG=no,
  AC_MSG_RESULT(no)
  CLANG=no)
  AC_LANG_POP(C)
fi

# The llvm-gcc compiler masquerades as gcc, but we want to know.
if test x"$GCC" = xyes
then
  AC_MSG_CHECKING([whether we are actually using llvm-gcc])
  AC_LANG_PUSH(C)
  save_CFLAGS="$CFLAGS"
  CFLAGS="$ppl_c18_flag -fplugin-arg-dragonegg-emit-ir -S"
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
int main() {
  return 0;
}
]])],
  AC_MSG_RESULT(yes)
  LLVM_GCC=yes,
  AC_MSG_RESULT(no)
  LLVM_GCC=no,
  AC_MSG_RESULT(no)
  LLVM_GCC=no)
  CFLAGS="$save_CFLAGS"
  AC_LANG_POP(C)
fi

save_CXXFLAGS="$CXXFLAGS"
AC_PROG_CXX
CXXFLAGS="$save_CXXFLAGS"

# Select C++20 explicitly, including when the compiler defaults to a newer
# standard or user-supplied flags select a different one.
PPL_REQUIRE_CXX20

# The clang++ compiler masquerades as g++, but we want to know.
if test x"$GXX" = xyes
then
  AC_MSG_CHECKING([whether we are actually using clang++])
  AC_LANG_PUSH(C++)
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#ifndef __clang__
choke me
#endif
]])],
  AC_MSG_RESULT(yes)
  CLANGXX=yes,
  AC_MSG_RESULT(no)
  CLANGXX=no,
  AC_MSG_RESULT(no)
  CLANGXX=no)
  AC_LANG_POP(C++)
fi

PPL_CONFIGURE_INTEL_RUNTIME

# The llvm-++ compiler masquerades as g++, but we want to know.
if test x"$GXX" = xyes
then
  AC_MSG_CHECKING([whether we are actually using llvm-g++])
  AC_LANG_PUSH(C++)
  save_CXXFLAGS="$CXXFLAGS"
  CXXFLAGS="$ppl_cxx20_flag -fplugin-arg-dragonegg-emit-ir -S"
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
int main() {
  return 0;
}
]])],
  AC_MSG_RESULT(yes)
  LLVM_GXX=yes,
  AC_MSG_RESULT(no)
  LLVM_GXX=no,
  AC_MSG_RESULT(no)
  LLVM_GXX=no)
  CXXFLAGS="$save_CXXFLAGS"
  AC_LANG_POP(C++)
fi

AC_PROG_GREP
AC_PROG_FGREP
AC_PROG_EGREP
AC_PROG_SED
AC_PROG_CXXCPP
# Autoconf's preprocessor checks do not use CXXFLAGS.
CXXCPP="$CXXCPP $ppl_cxx20_flag"
AC_LANG_PUSH(C++)
AC_PREPROC_IFELSE([AC_LANG_SOURCE([[
#if __cplusplus != 202002L
#error C++20 language mode is required
#endif
]])], [], [AC_MSG_ERROR([the C++ preprocessor must support C++20 (see config.log)])])
AC_LANG_POP(C++)
AC_PROG_MAKE_SET
AC_PROG_INSTALL

AC_DEFINE_UNQUOTED(PPL_CONFIGURE_OPTIONS, "`echo $ac_configure_args | $SED -e 's/\\\\/\\\\\\\\/g'`", [This contains the options with which `configure' was invoked.])


# Compilation flags.

COMP_FLAGS=""
PPL_PC_CXX_FLAGS=
PPL_PC_C_FLAGS=
PPL_PC_PRIVATE_LIBS=
OPT_FLAGS=""

enableval=yes
AC_MSG_CHECKING([whether to compile with debug info])
AC_ARG_ENABLE(debugging,
  AS_HELP_STRING([--enable-debugging], [compile with debugging information]))
case "${enableval}" in
yes)
  AC_MSG_RESULT(yes)
  OPT_FLAGS="-g"
  ;;
no)
  AC_MSG_RESULT(no)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-debugging, needs yes or no])
  ;;
esac
AM_CONDITIONAL(DEBUGGING_ENABLED, test x"$enableval" = xyes)

enableval=no
AC_MSG_CHECKING([whether to compile for profiling])
AC_ARG_ENABLE(profiling,
  AS_HELP_STRING([--enable-profiling], [compile for profiling]))
case "${enableval}" in
yes)
  AC_MSG_RESULT(yes)
  OPT_FLAGS="-g"
  COMP_FLAGS="$COMP_FLAGS -pg -DPPL_PROFILING=1"
  ;;
no)
  AC_MSG_RESULT(no)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-profiling, needs yes or no])
  ;;
esac

enableval=no
AC_MSG_CHECKING([whether to compile for test coverage])
AC_ARG_ENABLE(coverage,
  AS_HELP_STRING([--enable-coverage], [compile for test coverage]))
case "${enableval}" in
yes)
  AC_MSG_RESULT(yes)
  OPT_FLAGS="-g"
  COMP_FLAGS="$COMP_FLAGS -fprofile-arcs -ftest-coverage"
  extra_libraries="${extra_libraries} -lgcov"
  PPL_PC_PRIVATE_LIBS="$PPL_PC_PRIVATE_LIBS -lgcov"
  ;;
no)
  AC_MSG_RESULT(no)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-coverage, needs yes or no])
  ;;
esac

AC_ARG_ENABLE(mcdc-coverage,
  AS_HELP_STRING([--enable-mcdc-coverage],
                 [compile for LLVM branch and MC/DC test coverage]),
  [], [enable_mcdc_coverage=no])
case "$enable_mcdc_coverage" in
yes)
  if test x"$enable_coverage" = xyes \
      || test x"$enable_profiling" = xyes \
      || test x"$enable_valgrind_tests" = xyes
  then
    AC_MSG_ERROR([--enable-mcdc-coverage cannot be combined with --enable-coverage, --enable-profiling, or --enable-valgrind-tests])
  fi
  if test x"$cross_compiling" != xno
  then
    AC_MSG_ERROR([--enable-mcdc-coverage requires a native build to verify profile generation and reporting])
  fi
  ;;
no)
  ;;
*)
  AC_MSG_ERROR([bad value $enable_mcdc_coverage for --enable-mcdc-coverage, needs yes or no])
  ;;
esac
AM_CONDITIONAL(MCDC_COVERAGE_ENABLED,
               test x"$enable_mcdc_coverage" = xyes)

enableval=no
AC_MSG_CHECKING([whether to enable checking of run-time assertions])
AC_ARG_ENABLE(assertions,
  AS_HELP_STRING([--enable-assertions], [check run-time assertions]))
case "${enableval}" in
yes)
  AC_MSG_RESULT(yes)
  ;;
no)
  AC_MSG_RESULT(no)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-assertions, needs yes or no])
  ;;
esac
enable_assertions=${enableval}

enableval=no
AC_MSG_CHECKING([whether to enable even more run-time assertions])
AC_ARG_ENABLE(more-assertions,
  AS_HELP_STRING([--enable-more-assertions],
                 [break the ABI to check even more run-time assertions]))
case "${enableval}" in
yes)
  AC_MSG_RESULT(yes)
  ;;
no)
  AC_MSG_RESULT(no)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-more-assertions, needs yes or no])
  ;;
esac
enable_more_assertions=${enableval}

if test x"$enable_more_assertions" = xyes
then
  enable_assertions=yes
  AC_DEFINE(PPL_ABI_BREAKING_EXTRA_DEBUG, 1, [ABI-breaking extra assertions are enabled when this is defined.])
  AC_DEFINE(_GLIBCXX_DEBUG, 1, [When defined and libstdc++ is used, it is used in debug mode.])
  AC_DEFINE(_GLIBCXX_DEBUG_PEDANTIC, 1, [When defined and libstdc++ is used, it is used in pedantic debug mode.])
fi

if test x"$enable_assertions" = xno
then
  AC_DEFINE(PPL_NDEBUG, 1, [Assertions are disabled when this is defined.])
  debug_flag="-DNDEBUG=1"
fi

AM_CONDITIONAL(ASSERTIONS_ENABLED, test x"$enable_assertions" = xyes)


arch=no
enableval=standard
AC_MSG_CHECKING([whether to enable optimizations])
AC_ARG_ENABLE(optimization,
  AS_HELP_STRING([--enable-optimization@<:@=LEVEL@:>@],
                 [enable compiler optimizations]))
case "${enableval}" in
sspeed)
  AC_MSG_RESULT(sspeed)
  OPT_FLAGS="$OPT_FLAGS -O3 -fomit-frame-pointer"
  arch=yes
  ;;
speed)
  AC_MSG_RESULT(speed)
  OPT_FLAGS="$OPT_FLAGS -O3"
  arch=yes
  ;;
size)
  AC_MSG_RESULT(size)
  OPT_FLAGS="$OPT_FLAGS -Os"
  arch=yes
  ;;
standard | yes)
  AC_MSG_RESULT(standard)
  OPT_FLAGS="$OPT_FLAGS -O2"
  ;;
mild)
  AC_MSG_RESULT(mild)
  OPT_FLAGS="$OPT_FLAGS -O1"
  ;;
zero)
  AC_MSG_RESULT(zero)
  OPT_FLAGS="$OPT_FLAGS -O0"
  ;;
no)
  AC_MSG_RESULT(no)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-optimization, needs sspeed, speed, size, standard, mild, zero, yes or no])
  ;;
esac

enableval=$arch
AC_MSG_CHECKING([for which architecture to optimize])
AC_ARG_ENABLE(arch,
  AS_HELP_STRING([--enable-arch@<:@=ARCH@:>@],
                 [optimize for architecture ARCH]))
case "${enableval}" in
yes)
  m=`uname -m`
  case $m in
  i?86 | k6 | athlon)
    AC_MSG_RESULT($m)
    OPT_FLAGS="$OPT_FLAGS -march=$m"
    ;;
  *)
    AC_MSG_RESULT(default)
    ;;
  esac
  ;;
no)
  AC_MSG_RESULT(default)
  ;;
*)
  AC_MSG_RESULT($enableval)
  OPT_FLAGS="$OPT_FLAGS -march=$enableval"
  ;;
esac

enableval=default
use_fpmath=yes
fpmath_may_use_387=yes
fpmath_may_use_sse=yes
fpmath_flags=
AC_MSG_CHECKING([whether to use (a specific) floating point arithmetic])
AC_ARG_ENABLE(fpmath,
  AS_HELP_STRING([--enable-fpmath=INSTRUCTION_SET],
                 [select floating point arithmetic]))
case "${enableval}" in
sse)
  AC_MSG_RESULT(sse)
  fpmath_flags="-msse -mfpmath=sse"
  # The SSE instruction set only supports single precision arithmetic:
  # double and extended precision arithmetic is still done using 387.
  ;;
sse2)
  AC_MSG_RESULT(sse2)
  fpmath_flags="-msse2 -mfpmath=sse"
  # SSE2 still does not support extended precision arithmetic.
  ;;
387)
  AC_MSG_RESULT(387)
  fpmath_flags="-mno-sse -mno-sse2 -mfpmath=387"
  # Note that the -mno-sse* and -mfpmath options are only guaranteed
  # to work with GCC.
  if test x"$GCC" = xyes
  then
    fpmath_may_use_sse=no
  fi
  ;;
sse+387)
  AC_MSG_RESULT(sse+387)
  fpmath_flags="-msse -mfpmath=sse,387"
  ;;
sse2+387)
  AC_MSG_RESULT(sse2+387)
  fpmath_flags="-msse2 -mfpmath=sse,387"
  ;;
default)
  AC_MSG_RESULT(default)
  ;;
no)
  AC_MSG_RESULT(no)
  use_fpmath=no
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-fpmath, needs sse, sse2, 387, sse+387, sse2+387, default or no])
  ;;
esac
if test -n "$fpmath_flags"; then
  OPT_FLAGS="$OPT_FLAGS $fpmath_flags"
fi

if test x"$fpmath_may_use_387" = xyes
then
  AC_DEFINE(PPL_FPMATH_MAY_USE_387, 1, [Defined if floating point arithmetic may use the 387 unit.])
fi

if test x"$fpmath_may_use_sse" = xyes
then
  AC_DEFINE(PPL_FPMATH_MAY_USE_SSE, 1, [Defined if floating point arithmetic may use the SSE instruction set.])
fi

# Disable all transformations and optimizations that assume default
# floating point rounding behavior.
if test x"$GXX" = xyes
then
  if test x"$CLANGXX" = xyes || test x"$LLVM_GXX" = xyes
  then
    if test x"$use_fpmath" = xyes
    then
      # Honor both directed rounding and floating-point exception flags.
      # This also selects the required semantics with Intel's Clang frontend.
      # Older LLVM compilers and some targets do not support strict mode.
      AC_LANG_PUSH(C++)
      AC_MSG_CHECKING([whether the C++ compiler supports strict floating-point semantics])
      save_CXXFLAGS="$CXXFLAGS"
      CXXFLAGS="$COMP_FLAGS $OPT_FLAGS -ffp-model=strict $save_CXXFLAGS -Werror"
      AC_COMPILE_IFELSE([AC_LANG_PROGRAM([], [[
        volatile double numerator = 1.0;
        volatile double denominator = 3.0;
        return numerator / denominator < 0.0;
      ]])],
        [AC_MSG_RESULT(yes)
         CXXFLAGS="-ffp-model=strict $save_CXXFLAGS"
         PPL_PC_CXX_FLAGS="-ffp-model=strict"],
        [AC_MSG_RESULT(no)
         CXXFLAGS="$save_CXXFLAGS"
         AC_MSG_WARN([CANNOT RELY ON DIRECTED ROUNDING:
*** DISABLED ALL ABSTRACTIONS BASED ON MACHINE FLOATING-POINT NUMBERS.
*** The C++ compiler does not support strict floating-point semantics
*** for the selected target and compilation options.
*** Hence, we cannot rely on floating-point computations to happen
*** in agreement with the rounding direction(s) used by the PPL.])
         use_fpmath=no])
      AC_LANG_POP(C++)
    fi
  else
    OPT_FLAGS="$OPT_FLAGS -frounding-math"
    PPL_PC_CXX_FLAGS="-frounding-math"
  fi
fi

# Public C++ inline arithmetic needs the same explicit instruction selection
# as the configured FPU control code.
if test -n "$fpmath_flags"; then
  PPL_PC_CXX_FLAGS="$PPL_PC_CXX_FLAGS $fpmath_flags"
fi

# Intel's default optimized C main enables flush-to-zero for the whole
# process, including strict C++ code called through the C interface.
# Keep C arithmetic optimizations, but prevent this startup mode change.
if test x"$ICX" = xyes && test x"$use_fpmath" = xyes
then
  AC_LANG_PUSH(C)
  AC_MSG_CHECKING([whether Intel LLVM C supports preserving subnormal values])
  save_CFLAGS="$CFLAGS"
  CFLAGS="$COMP_FLAGS $OPT_FLAGS -no-ftz $save_CFLAGS -Werror"
  AC_COMPILE_IFELSE([AC_LANG_PROGRAM([], [])],
    [AC_MSG_RESULT(yes)],
    [AC_MSG_RESULT(no)
     AC_MSG_ERROR([Intel LLVM C must support -no-ftz for machine floating-point abstractions])])
  AC_MSG_CHECKING([whether Intel LLVM C preserves gradual underflow])
  AC_RUN_IFELSE([AC_LANG_PROGRAM([[#include <float.h>]], [[
    volatile float f = FLT_MIN, f_two = 2.0F;
    volatile double d = DBL_MIN, d_two = 2.0;
    volatile long double l = LDBL_MIN, l_two = 2.0L;
    volatile float f_half = f / f_two;
    volatile double d_half = d / d_two;
    volatile long double l_half = l / l_two;
    return f_half == 0.0F || d_half == 0.0 || l_half == 0.0L;
  ]])],
    [AC_MSG_RESULT(yes)],
    [AC_MSG_RESULT(no)
     AC_MSG_ERROR([Intel LLVM C options enable flush-to-zero; remove options overriding -no-ftz])],
    [AC_MSG_RESULT([assuming yes for cross compilation])])
  CFLAGS="-no-ftz $save_CFLAGS"
  PPL_PC_C_FLAGS="-no-ftz"
  AC_LANG_POP(C)
fi

enableval=no
AC_MSG_CHECKING([whether to use precompiled headers])
AC_ARG_ENABLE(pch,
  AS_HELP_STRING([--enable-pch],
                 [use precompiled headers, if available]))
case "${enableval}" in
yes)
  AC_MSG_RESULT(yes)
  COMP_FLAGS="$COMP_FLAGS -Winvalid-pch"
  ;;
no)
  AC_MSG_RESULT(no)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-pch, needs yes or no])
  ;;
esac
AM_CONDITIONAL(USE_PRECOMPILED_HEADERS, test x"$enableval" = xyes)

CFLAGS="$COMP_FLAGS $OPT_FLAGS $CFLAGS"
CXXFLAGS="$COMP_FLAGS $OPT_FLAGS $CXXFLAGS"

enableval=no
AC_MSG_CHECKING([whether to compile for thread safety])
AC_ARG_ENABLE(thread-safe,
  AS_HELP_STRING([--enable-thread-safe], [compile for thread safety]))
case "${enableval}" in
yes)
  AC_MSG_RESULT(yes)
  ;;
no)
  AC_MSG_RESULT(no)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-thread-safe, needs yes or no])
  ;;
esac

AM_CONDITIONAL(THREAD_SAFE, test x"$enable_thread_safe" = xyes)

if test x"$enable_thread_safe" = xyes
then
  AC_DEFINE(PPL_THREAD_SAFE, 1, [The library is (conditionally) thread safe when this is defined.])
  CFLAGS="$CFLAGS -pthread"
  CXXFLAGS="$CXXFLAGS -pthread"
  extra_libraries="${extra_libraries} -pthread"
  PPL_PC_PRIVATE_LIBS="$PPL_PC_PRIVATE_LIBS -pthread"
  PPL_PC_CXX_FLAGS="$PPL_PC_CXX_FLAGS -pthread"
fi

# System-dependent adjustments.
cygwin=no
mingw=no
darwin=no
solaris=no
x86_64=no
no_undefined=no

case "${host_cpu}" in
x86_64*)
  x86_64=yes
  ;;
*)
  ;;
esac

case "${host_os}" in
cygwin*)
  cygwin=yes
  no_undefined=yes
  shared_library_path_env_var=PATH
  ;;
darwin*)
  darwin=yes
  shared_library_path_env_var=DYLD_LIBRARY_PATH
  ;;
hpux*)
  hpux=yes
  shared_library_path_env_var=SHLIB_PATH
  ;;
mingw*)
  mingw=yes
  no_undefined=yes
  shared_library_path_env_var=PATH
  ;;
solaris*)
  solaris=yes
  shared_library_path_env_var=LD_LIBRARY_PATH
  ;;
*)
  shared_library_path_env_var=LD_LIBRARY_PATH
  ;;
esac

AM_CONDITIONAL(HOST_OS_CYGWIN, test x$cygwin = xyes)
AM_CONDITIONAL(HOST_OS_DARWIN, test x$darwin = xyes)
AM_CONDITIONAL(HOST_OS_HPUX, test x$hpux = xyes)
AM_CONDITIONAL(HOST_OS_MINGW, test x$mingw = xyes)
AM_CONDITIONAL(HOST_OS_SOLARIS, test x$solaris = xyes)

AM_CONDITIONAL(HOST_CPU_X86_64, test x$x86_64 = xyes)

AM_CONDITIONAL(NO_UNDEFINED, test x$no_undefined = xyes)


enableval=mpz
AC_MSG_CHECKING([the type of integral values to use as coefficients])
AC_ARG_ENABLE(coefficients,
  AS_HELP_STRING([--enable-coefficients=TYPE],
                 [select the type of the coefficients]))
case "${enableval}" in
native-int8)
  AC_MSG_RESULT([native 8 bits integers])
  coefficient_kind=native
  coefficient_bits=8
  coefficient_mnemonic=nint8
  ;;
native-int16)
  AC_MSG_RESULT([native 16 bits integers])
  coefficient_kind=native
  coefficient_bits=16
  coefficient_mnemonic=nint16
  ;;
native-int32)
  AC_MSG_RESULT([native 32 bits integers])
  coefficient_kind=native
  coefficient_bits=32
  coefficient_mnemonic=nint32
  ;;
native-int64)
  AC_MSG_RESULT([native 64 bits integers])
  coefficient_kind=native
  coefficient_bits=64
  coefficient_mnemonic=nint64
  ;;
checked-int8)
  AC_MSG_RESULT([checked 8 bits integers])
  coefficient_kind=checked
  coefficient_bits=8
  coefficient_mnemonic=int8
  ;;
checked-int16)
  AC_MSG_RESULT([checked 16 bits integers])
  coefficient_kind=checked
  coefficient_bits=16
  coefficient_mnemonic=int16
  ;;
checked-int32)
  AC_MSG_RESULT([checked 32 bits integers])
  coefficient_kind=checked
  coefficient_bits=32
  coefficient_mnemonic=int32
  ;;
checked-int64)
  AC_MSG_RESULT([checked 64 bits integers])
  coefficient_kind=checked
  coefficient_bits=64
  coefficient_mnemonic=int64
  ;;
mpz)
  AC_MSG_RESULT([GMP mpz])
  coefficient_kind=unbounded
  coefficient_bits=0
  coefficient_mnemonic=mpz
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-coefficients, checked-int32, checked-int64, checked-int16, checked-int8, mpz, native-int32, native-int64, native-int16 or native-int8])
  ;;
esac

AM_CONDITIONAL(USE_NATIVE_INTEGERS, test x"$coefficient_kind" = xnative)
AM_CONDITIONAL(USE_CHECKED_INTEGERS, test x"$coefficient_kind" = xchecked)
AM_CONDITIONAL(USE_GMP_INTEGERS, test x"$coefficient_kind" = xunbounded)
AM_CONDITIONAL(USE_INT8, test x"$coefficient_bits" = x8)
AM_CONDITIONAL(USE_INT16, test x"$coefficient_bits" = x16)
AM_CONDITIONAL(USE_INT32, test x"$coefficient_bits" = x32)
AM_CONDITIONAL(USE_INT64, test x"$coefficient_bits" = x64)


if test x"$coefficient_kind" = xnative
then
  coefficient_type="Parma_Polyhedra_Library::Checked_Number<int${coefficient_bits}_t, Checked_Number_Transparent_Policy<int${coefficient_bits}_t> >"
  AC_DEFINE_UNQUOTED(PPL_COEFFICIENT_TYPE, $coefficient_type, [The integral type used to represent coefficients.])
  AC_DEFINE_UNQUOTED(PPL_COEFFICIENT_BITS, $coefficient_bits, [The number of bits of coefficients; 0 if unbounded.])
  AC_DEFINE(PPL_NATIVE_INTEGERS, 1, [Defined if the integral type to be used for coefficients is a native one.])
elif test x"$coefficient_kind" = xchecked
then
  coefficient_type="Parma_Polyhedra_Library::Checked_Number<int${coefficient_bits}_t, Bounded_Integer_Coefficient_Policy>"
  AC_DEFINE_UNQUOTED(PPL_COEFFICIENT_TYPE, $coefficient_type)
  AC_DEFINE_UNQUOTED(PPL_COEFFICIENT_BITS, $coefficient_bits)
  AC_DEFINE(PPL_CHECKED_INTEGERS, 1, [Defined if the integral type to be used for coefficients is a checked one.])
elif test x"$coefficient_kind" = xunbounded
then
  AC_DEFINE(PPL_COEFFICIENT_TYPE, mpz_class)
  AC_DEFINE(PPL_COEFFICIENT_BITS, 0)
  AC_DEFINE(PPL_GMP_INTEGERS, 1, [Defined if the integral type to be used for coefficients is GMP's one.])
fi

# Checks for C typedefs, structures, compiler and architecture characteristics.
AC_LANG(C)
AC_C_CONST
AC_C_INLINE
AC_C_BIGENDIAN
AC_C_TYPEOF

# Checks for C type sizes.
AC_CHECK_SIZEOF(char)
AC_CHECK_SIZEOF(short)
AC_CHECK_SIZEOF(int)
AC_CHECK_SIZEOF(long)
AC_CHECK_SIZEOF(long long)
AC_CHECK_SIZEOF(size_t)
AC_CHECK_SIZEOF(float)
AC_CHECK_SIZEOF(double)
AC_CHECK_SIZEOF(long double)
# Check the pointer sizes used by the GNU Prolog header compatibility declarations.
AC_CHECK_SIZEOF([int*])
AC_CHECK_SIZEOF([fp], [], [typedef int *(*fp)();])

# Optional tools used by installed-metadata and documentation checks.
AC_ARG_VAR([PKG_CONFIG], [pkg-config executable for optional dependencies and consumer checks])
AC_PATH_PROG([PKG_CONFIG], [pkg-config], [no])
AC_ARG_VAR([PYTHON3], [Python 3 executable for maintenance checks])
AC_PATH_PROG([PYTHON3], [python3], [no])
AM_CONDITIONAL([HAVE_PYTHON3], [test x"$PYTHON3" != xno])

# Check for Perl.
AC_PATH_PROG([PERL], perl, no)
AC_SUBST([PERL])
AM_CONDITIONAL(HAVE_PERL, test x"$PERL" != xno)

# Documentation archives need deterministic member order and metadata.
# This is optional for library builds; make_archive.sh diagnoses its absence
# if a documentation archive is explicitly requested.
AC_ARG_VAR([DOC_TAR], [GNU-compatible tar for reproducible documentation archives])
AC_CACHE_CHECK([for tar with reproducible archive support], [ac_cv_path_DOC_TAR], [
AC_PATH_PROGS_FEATURE_CHECK([DOC_TAR], [gtar tar],
  [AS_IF(["$ac_path_DOC_TAR" --sort=name --format=posix \
      --pax-option=exthdr.name=%d/PaxHeaders/%f,delete=atime,delete=ctime \
      --mtime=@0 --owner=0 --group=0 --numeric-owner \
      --mode=u=rw,go=r,a+X --version >/dev/null 2>&1],
    [ac_cv_path_DOC_TAR=$ac_path_DOC_TAR ac_path_DOC_TAR_found=:])],
  [ac_cv_path_DOC_TAR=no])])
DOC_TAR=$ac_cv_path_DOC_TAR

# Use C++ for the remaining checks.
AC_LANG(C++)

# The PPL uses <cmath> for sqrt and other functions in several places.
AC_SEARCH_LIBS([sqrt], [m])

if test x"$use_fpmath" = xyes
then
  # Check for the possibility to control the FPU.
  AC_CHECK_FPU_CONTROL
else
  ac_cv_can_control_fpu=0
  ac_cv_float_can_control_fpu=0
  ac_cv_double_can_control_fpu=0
  ac_cv_long_double_can_control_fpu=0
fi
AM_CONDITIONAL(CAN_CONTROL_FPU, test $ac_cv_can_control_fpu = 1)
AC_DEFINE_UNQUOTED(PPL_CAN_CONTROL_FPU, $ac_cv_can_control_fpu,
    [Not zero if the FPU can be controlled.])

# Check whether for the C++ compiler the plain char type is signed.
AC_CXX_PLAIN_CHAR_IS_SIGNED

# Check whether the C++ compiler provides proper long doubles.
AC_CXX_PROVIDES_PROPER_LONG_DOUBLE

# Detect the binary format used by C++ floats.
AC_CXX_FLOAT_BINARY_FORMAT

# Detect the binary format used by C++ doubles.
AC_CXX_DOUBLE_BINARY_FORMAT

# Detect the binary format used by C++ long doubles.
AC_CXX_LONG_DOUBLE_BINARY_FORMAT

# Test if some floating-point type is supported.
if test $ac_supported_float = 1 \
|| test $ac_supported_double = 1 \
|| test $ac_supported_long_double = 1
then
  supported_some_floating_point_type=yes
fi
AM_CONDITIONAL(SUPPORTED_SOME_FLOATING_POINT_TYPE,
               test x$supported_some_floating_point_type = xyes)

# Check whether the C++ compiler supports zero-length arrays.
AC_CXX_SUPPORTS_ZERO_LENGTH_ARRAYS

# Check whether the IEEE inexact flag is supported in C++.
AC_CXX_SUPPORTS_IEEE_INEXACT_FLAG

# Check whether the C++ compiler supports __attribute__ ((weak)).
AC_CXX_SUPPORTS_ATTRIBUTE_WEAK

# Checks for header files.
AC_CHECK_HEADERS([fenv.h ieeefp.h getopt.h signal.h string.h strings.h sys/resource.h sys/time.h sys/types.h unistd.h])

# Checks for the availability of C library functions in C++.
AC_CHECK_DECLS([ffs],
               ,
               ,
               [
#if defined(HAVE_STRINGS_H)
# include <strings.h>
#elif defined(HAVE_STRING_H)
# include <string.h>
#endif
               ])
AC_CHECK_DECLS([getenv,strtof,strtod,strtold,strtoll,strtoull], , , [#include <cstdlib>])
AC_CHECK_DECLS([fmaf,fmal,rintf,rintl], , , [#include <cmath>])
# Select the double overload: C++ math headers can expose an overload set.
AC_CACHE_CHECK([whether double fma is declared], [ppl_cv_have_decl_fma],
  [AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#include <cmath>]], [[
     double (*ppl_fma)(double, double, double) = &::fma;
     (void) ppl_fma;
   ]])],
   [ppl_cv_have_decl_fma=yes], [ppl_cv_have_decl_fma=no])])
AS_IF([test x$ppl_cv_have_decl_fma = xyes],
  [AC_DEFINE([HAVE_DECL_FMA], [1],
             [Define to 1 if double fma is declared, and to 0 otherwise.])],
  [AC_DEFINE([HAVE_DECL_FMA], [0])])

# Checks for the availability of "fast" integral types.
AC_CHECK_TYPES([int_fast16_t,int_fast32_t,int_fast64_t,uint_fast16_t,uint_fast32_t,uint_fast64_t])

# Make sure uintptr_t is defined to an unsigned integer type wide enough
# to hold a pointer, if such a type exists.
AC_TYPE_UINTPTR_T


# Enable coverage before Libtool discovers the C++ runtime dependencies.
# The profiling runtime must precede the standard libraries when linking.
PPL_CHECK_MCDC_COVERAGE


# LT_INIT uses the Libtool 2.2 macro interface.
LT_PREREQ([2.2])
LT_INIT([dlopen,win32-dll])
AM_CONDITIONAL(ENABLE_SHARED, test x"$enable_shared" = xyes)
AM_CONDITIONAL(ENABLE_STATIC, test x"$enable_static" = xyes)


# Make sure libtool is used for linking.
AC_USE_LIBTOOL


# Checks on the GMP library.

AC_CHECK_GMP
PPL_CONFIGURE_DISTCHECK
if test x"$have_gmp" = xno
then
  case "$ppl_gmp_failure" in
  runtime)
    AC_MSG_ERROR([A test program linked with the selected GMP and GMP C++ libraries
failed at run time (exit status $ppl_gmp_run_status); see config.log.
The selected libgmpxx was probably built for a different C++ runtime,
for example the libstdc++ of another GCC version. Rebuild GMP with
--enable-cxx using the selected C++ compiler, or select a matching GMP.])
    ;;
  mismatch)
    AC_MSG_ERROR([The selected GMP headers and libraries do not match (version or
bits per limb); see config.log for the values found.])
    ;;
  esac
  if test -n "$with_gmp$with_gmp_include$with_gmp_lib"; then
    ppl_gmp_location_hint="Check the directories given with --with-gmp, --with-gmp-include and --with-gmp-lib."
  else
    ppl_gmp_location_hint="For a non-default GMP installation, specify --with-gmp=DIR."
  fi
  AC_MSG_ERROR([The GMP 6.3.0-or-later compatibility check failed.
See config.log for the compiler, linker or runtime diagnostic.
$ppl_gmp_location_hint
GMP must be built with --enable-cxx and use a compatible C++ ABI and runtime.
See https://gmplib.org/ for more information.])
fi

# Probe the GMP headers selected above, including nonstandard installations.
ppl_gmp_members_save_CPPFLAGS="$CPPFLAGS"
CPPFLAGS="$CPPFLAGS $gmp_include_options"
gmp_has_changed=no
AC_CHECK_MEMBERS([__mpz_struct._mp_alloc,
                  __mpz_struct._mp_size,
                  __mpz_struct._mp_d],
                 ,
                 gmp_has_changed=yes,
                 [#include <gmp.h>])
CPPFLAGS="$ppl_gmp_members_save_CPPFLAGS"

if test x"$gmp_has_changed" = xyes
then
  AC_MSG_ERROR([The GMP headers are missing fields of __mpz_struct required by PPL.
See config.log for the checks of _mp_alloc, _mp_size and _mp_d.
Please report this at https://github.com/BUGSENG/PPL/issues.])
fi

extra_includes="${extra_includes}${extra_includes:+ }${gmp_include_options}"
extra_libraries="${extra_libraries}${extra_libraries:+ }${gmp_library_options}"

enableval=yes
AC_MSG_CHECKING([whether to build the ppl_lcdd program])
AC_ARG_ENABLE(ppl_lcdd,
  AS_HELP_STRING([--enable-ppl_lcdd], [build the ppl_lcdd program]))
case "${enableval}" in
yes)
  AC_MSG_RESULT(yes)
  ;;
no)
  AC_MSG_RESULT(no)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-ppl_lcdd, needs yes or no])
  ;;
esac
build_ppl_lcdd=$enableval
AM_CONDITIONAL(BUILD_PPL_LCDD, test x"$build_ppl_lcdd" = xyes)

# The comparison driver is a developer tool, not a dependency of libppl.
AC_ARG_VAR([POLYLIB_CPPFLAGS], [preprocessor flags for the optional GMP PolyLib driver])
AC_ARG_VAR([POLYLIB_LIBS], [linker flags for the optional GMP PolyLib driver])
AC_ARG_WITH([polylib],
  AS_HELP_STRING([--with-polylib@<:@=PREFIX@:>@],
                 [build the optional GMP PolyLib comparison driver (default=no)]),
  [], [with_polylib=no])
build_polylib_lcdd=no
AS_IF([test x"$with_polylib" != xno], [
  AS_IF([test x"$build_ppl_lcdd" != xyes],
    [AC_MSG_ERROR([--with-polylib requires the ppl_lcdd demo; remove --disable-ppl_lcdd])])
  AS_IF([test -z "$with_polylib"],
    [AC_MSG_ERROR([--with-polylib needs yes, no, or an installation prefix])])
  AS_IF([test x"$with_polylib" = xyes], [
    AS_IF([test x"$PKG_CONFIG" != xno && "$PKG_CONFIG" --exists polylibgmp], [
      AS_IF([test -z "$POLYLIB_CPPFLAGS"],
        [POLYLIB_CPPFLAGS=`"$PKG_CONFIG" --cflags polylibgmp`])
      AS_IF([test -z "$POLYLIB_LIBS"],
        [POLYLIB_LIBS=`"$PKG_CONFIG" --libs polylibgmp`])
    ])
  ], [
    AS_IF([test -z "$POLYLIB_CPPFLAGS"],
      [POLYLIB_CPPFLAGS="-I$with_polylib/include"])
    AS_IF([test -z "$POLYLIB_LIBS"],
      [POLYLIB_LIBS="-L$with_polylib/lib -lpolylibgmp"])
  ])
  AS_IF([test -z "$POLYLIB_LIBS"], [POLYLIB_LIBS=-lpolylibgmp])
  polylib_save_CPPFLAGS=$CPPFLAGS
  polylib_save_LIBS=$LIBS
  CPPFLAGS="$CPPFLAGS $extra_includes $POLYLIB_CPPFLAGS"
  LIBS="$POLYLIB_LIBS $extra_libraries $LIBS"
  AC_MSG_CHECKING([whether the GMP PolyLib comparison driver can be linked])
  AC_LINK_IFELSE([AC_LANG_PROGRAM([[
#include <gmp.h>
extern "C" {
#include <polylib/polylibgmp.h>
}
]], [[
  Matrix* constraints = Matrix_Alloc(1, 3);
  value_set_si(constraints->p[0][0], 1);
  value_set_si(constraints->p[0][1], 1);
  value_set_si(constraints->p[0][2], -1);
  Polyhedron* polyhedron = Constraints2Polyhedron(constraints, 0);
  Matrix* rays = Polyhedron2Rays(polyhedron);
  Matrix_Free(rays);
  Polyhedron_Free(polyhedron);
  Matrix_Free(constraints);
]])], [build_polylib_lcdd=yes], [build_polylib_lcdd=no])
  CPPFLAGS=$polylib_save_CPPFLAGS
  LIBS=$polylib_save_LIBS
  AC_MSG_RESULT([$build_polylib_lcdd])
  AS_IF([test x"$build_polylib_lcdd" != xyes],
    [AC_MSG_ERROR([GMP PolyLib was requested but its headers or library are unusable; set POLYLIB_CPPFLAGS and POLYLIB_LIBS, or use --without-polylib])])
])
AC_SUBST([POLYLIB_CPPFLAGS])
AC_SUBST([POLYLIB_LIBS])
AM_CONDITIONAL([BUILD_POLYLIB_LCDD], [test x"$build_polylib_lcdd" = xyes])

# Standalone Polka is used only for native developer comparisons.
AC_ARG_VAR([POLKA_CPPFLAGS], [preprocessor flags for the optional standalone GMP Polka driver])
AC_ARG_VAR([POLKA_LIBS], [linker flags for the optional standalone GMP Polka driver])
AC_ARG_WITH([polka],
  AS_HELP_STRING([--with-polka@<:@=PREFIX@:>@],
                 [build the standalone GMP Polka developer comparison (default=no)]),
  [], [with_polka=no])
build_polka_lcdd=no
AS_IF([test x"$with_polka" != xno], [
  AS_IF([test x"$build_ppl_lcdd" != xyes],
    [AC_MSG_ERROR([--with-polka requires the ppl_lcdd demo; remove --disable-ppl_lcdd])])
  AS_IF([test -z "$with_polka"],
    [AC_MSG_ERROR([--with-polka needs yes, no, or an installation prefix])])
  AS_IF([test x"$cross_compiling" = xyes],
    [AC_MSG_ERROR([the optional Polka comparison requires a native build to verify its numeric ABI])])
  AS_IF([test x"$with_polka" != xyes], [
    AS_IF([test -z "$POLKA_CPPFLAGS"], [POLKA_CPPFLAGS="-I$with_polka/include"])
    AS_IF([test -z "$POLKA_LIBS"], [POLKA_LIBS="-L$with_polka/lib -lpolkag"])
  ])
  AS_IF([test -z "$POLKA_LIBS"], [POLKA_LIBS=-lpolkag])
  polka_save_CPPFLAGS=$CPPFLAGS
  polka_save_LIBS=$LIBS
  CPPFLAGS="$CPPFLAGS $extra_includes $POLKA_CPPFLAGS"
  LIBS="$POLKA_LIBS $extra_libraries $LIBS"
  AC_MSG_CHECKING([whether standalone Polka provides the usable GMP conversion ABI])
  AC_RUN_IFELSE([AC_LANG_SOURCE([[
#include <gmp.h>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cassert>
extern "C" {
#define bool polka_bool
#define true polka_true
#define false polka_false
#define POLKA_NUM 3
#include <polka/poly.h>
#undef POLKA_NUM
#undef false
#undef true
#undef bool
}
int main() {
  if (polka_integer != 3 || sizeof(polka_bool) != sizeof(int)) return 1;
  polka_initialize(polka_false, 1, 32);
  matrix_t* m = matrix_alloc(2, 3, polka_false);
  pkint_set_si(m->p[0][0], 1);
  pkint_set_si(m->p[0][1], -1);
  pkint_set_si(m->p[0][2], 1);
  pkint_set_si(m->p[1][0], 1);
  pkint_set_si(m->p[1][1], 1);
  pkint_set_si(m->p[1][2], 0);
  poly_t* p = poly_of_constraints(m);
  poly_minimize(p);
  const matrix_t* f = poly_frames(p);
  const bool ok = f && f->nbrows == 2 && f->nbcolumns == 3;
  poly_free(p);
  polka_finalize();
  return ok ? 0 : 1;
}
]])], [build_polka_lcdd=yes], [build_polka_lcdd=no], [build_polka_lcdd=no])
  CPPFLAGS=$polka_save_CPPFLAGS
  LIBS=$polka_save_LIBS
  AC_MSG_RESULT([$build_polka_lcdd])
  AS_IF([test x"$build_polka_lcdd" != xyes],
    [AC_MSG_ERROR([Standalone GMP Polka was requested but its headers, library or numeric ABI are unusable; see README.polka.md and POLKA_CPPFLAGS/POLKA_LIBS, or use --without-polka])])
])
AC_SUBST([POLKA_CPPFLAGS])
AC_SUBST([POLKA_LIBS])
AM_CONDITIONAL([BUILD_POLKA_LCDD], [test x"$build_polka_lcdd" = xyes])

enableval=yes
AC_MSG_CHECKING([whether to build the ppl_lpsol program])
AC_ARG_ENABLE(ppl_lpsol,
  AS_HELP_STRING([--enable-ppl_lpsol], [build the ppl_lpsol program]))
case "${enableval}" in
yes)
  AC_MSG_RESULT(yes)
  ;;
no)
  AC_MSG_RESULT(no)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-ppl_lpsol, needs yes or no])
  ;;
esac
build_ppl_lpsol=$enableval
AM_CONDITIONAL(BUILD_PPL_LPSOL, test x"$build_ppl_lpsol" = xyes)

enableval=yes
AC_MSG_CHECKING([whether to build the ppl_pips program])
AC_ARG_ENABLE(ppl_pips,
  AS_HELP_STRING([--enable-ppl_pips], [build the ppl_pips program]))
case "${enableval}" in
yes)
  AC_MSG_RESULT(yes)
  ;;
no)
  AC_MSG_RESULT(no)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-ppl_pips, needs yes or no])
  ;;
esac
build_ppl_pips=$enableval
AM_CONDITIONAL(BUILD_PPL_PIPS, test x"$build_ppl_pips" = xyes)

# Exact PIP checking is optional and does not change libppl's dependencies.
AC_ARG_VAR([ISL_CPPFLAGS], [preprocessor flags for optional ppl_pips semantic checking])
AC_ARG_VAR([ISL_LIBS], [linker flags for optional ppl_pips semantic checking])
AC_ARG_WITH([isl],
  AS_HELP_STRING([--with-isl@<:@=PREFIX@:>@],
                 [enable exact ppl_pips checking with ISL (default=no)]),
  [], [with_isl=no])
ppl_pips_isl=no
AS_IF([test x"$with_isl" != xno], [
  AS_IF([test x"$build_ppl_pips" != xyes],
    [AC_MSG_ERROR([--with-isl requires the ppl_pips demo; remove --disable-ppl_pips])])
  AS_IF([test -z "$with_isl"],
    [AC_MSG_ERROR([--with-isl needs yes, no, or an installation prefix])])
  AS_IF([test x"$with_isl" = xyes], [
    AS_IF([test x"$PKG_CONFIG" != xno && "$PKG_CONFIG" --exists isl], [
      AS_IF([test -z "$ISL_CPPFLAGS"],
        [ISL_CPPFLAGS=`"$PKG_CONFIG" --cflags isl`])
      AS_IF([test -z "$ISL_LIBS"],
        [ISL_LIBS=`"$PKG_CONFIG" --libs isl`])
    ])
  ], [
    AS_IF([test -z "$ISL_CPPFLAGS"], [
      AS_IF([test ! -r "$with_isl/include/isl/ctx.h"],
        [AC_MSG_ERROR([the requested ISL prefix has no include/isl/ctx.h])])
      ISL_CPPFLAGS="-I$with_isl/include"
    ])
    AS_IF([test -z "$ISL_LIBS"],
      [ISL_LIBS="-L$with_isl/lib -lisl"])
  ])
  AS_IF([test -z "$ISL_LIBS"], [ISL_LIBS=-lisl])
  isl_save_CPPFLAGS=$CPPFLAGS
  isl_save_LIBS=$LIBS
  CPPFLAGS="$CPPFLAGS $extra_includes $ISL_CPPFLAGS"
  LIBS="$ISL_LIBS $extra_libraries $LIBS"
  AC_LANG_PUSH([C++])
  AC_MSG_CHECKING([whether ISL supports exact PIP checking])
  AC_LINK_IFELSE([AC_LANG_PROGRAM([[
#include <isl/ctx.h>
#include <isl/options.h>
#include <isl/set.h>
]], [[
  isl_ctx* context = isl_ctx_alloc();
  isl_options_set_on_error(context, ISL_ON_ERROR_CONTINUE);
  isl_ctx_set_max_operations(context, 0);
  isl_set* input = isl_set_read_from_str(context,
    "[p] -> { [x] : p >= 0 and x >= p }");
  isl_set* optimum = isl_set_lexmin(input);
  isl_bool equal = isl_set_is_equal(optimum, optimum);
  isl_set_free(optimum);
  isl_ctx_free(context);
  return equal != isl_bool_true;
]])], [ppl_pips_isl=yes], [ppl_pips_isl=no])
  AC_MSG_RESULT([$ppl_pips_isl])
  AC_LANG_POP([C++])
  CPPFLAGS=$isl_save_CPPFLAGS
  LIBS=$isl_save_LIBS
  AS_IF([test x"$ppl_pips_isl" != xyes],
    [AC_MSG_ERROR([ISL was requested but its headers, library or exact PIP API are unusable; set ISL_CPPFLAGS and ISL_LIBS, or use --without-isl])])
])
AC_SUBST([ISL_CPPFLAGS])
AC_SUBST([ISL_LIBS])
AC_SUBST([ppl_pips_isl])
AM_CONDITIONAL([HAVE_PPL_PIPS_ISL], [test x"$ppl_pips_isl" = xyes])

enableval=yes
AC_MSG_CHECKING([whether to build the PPL documentation])
AC_ARG_ENABLE(documentation,
  AS_HELP_STRING([--enable-documentation], [build the PPL documentation]))
case "${enableval}" in
yes)
  AC_MSG_RESULT(yes)
  ;;
no)
  AC_MSG_RESULT(no)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-documentation, needs yes or no])
  ;;
esac
build_documentation=$enableval
AM_CONDITIONAL(BUILD_DOCUMENTATION, test x"$build_documentation" = xyes)

# Generation and automatic installation are separate packaging decisions.
AC_ARG_ENABLE([install-manuals],
  AS_HELP_STRING([--disable-install-manuals],
    [skip automatic HTML/PDF/PostScript manual installation; retain text notices]),
  [install_manuals=$enableval], [install_manuals=yes])
AS_CASE([$install_manuals], [yes|no], [],
  [AC_MSG_ERROR([--enable-install-manuals needs yes or no])])
AM_CONDITIONAL([INSTALL_MANUALS], [test x"$install_manuals" = xyes])
AC_SUBST([install_manuals])

# Browsable requirements are optional, independently of the library build.
PPL_CHECK_STRICTDOC([0.30.3])

# Define lists of available interfaces: lowercase and blank-separated.
non_prolog_interfaces="cxx c ocaml java"
prolog_interfaces="ciao_prolog gnu_prolog sicstus_prolog swi_prolog xsb_prolog yap_prolog"
available_interfaces="${non_prolog_interfaces} ${prolog_interfaces}"

# This is the list of interfaces that are enabled by default.
default_interfaces=${available_interfaces}

enableval=not_specified
explicit_interface_list=no
AC_MSG_CHECKING([which interfaces were requested])
AC_ARG_ENABLE(interfaces,
  AS_HELP_STRING([--enable-interfaces=INTERFACES],
                 [enable some or all the library interfaces]))
# Interface names, all and none are case-insensitive.
enableval=`printf '%s\n' "${enableval}" | tr '[[:upper:]]' '[[:lower:]]'`
case x"${enableval}" in
xyes | x)
  AC_MSG_ERROR([--enable-interfaces needs at least one argument chosen among c++ c ocaml java ${prolog_interfaces}, none and all])
  ;;
xnone | xno)
  for interface in ${available_interfaces}
  do
    eval ${interface}_interface_enabled=no
  done
  AC_MSG_RESULT(none)
  ;;
xall)
  for interface in ${available_interfaces}
  do
    eval ${interface}_interface_enabled=yes
  done
  AC_MSG_RESULT([${available_interfaces}])
  ;;
*)
  if test x"${enableval}" = xnot_specified
  then
    enableval=${default_interfaces}
  else
    explicit_interface_list=yes
  fi
  # Make the list blank-separated and turn "c++" into "cxx".
  required_interfaces=`printf '%s\n' "${enableval}" | sed -e 's/-/_/g' -e 's/[[  ,]][[   ,]]*/ /g' -e 's/c++/cxx/g'`
  # Check that the specified interfaces exist.
  for interface in ${required_interfaces}
  do
    case " ${available_interfaces} " in
    *\ ${interface}\ *)
      ;;
    *)
      AC_MSG_ERROR([unknown interface ${interface}: choose among c++ c ocaml java ${prolog_interfaces} (or use all or none alone)])
      ;;
    esac
  done
  # Initialize the enabled variable for each interface.
  for interface in ${available_interfaces}
  do
    case " ${required_interfaces} " in
    *\ ${interface}\ *)
      eval ${interface}_interface_enabled=yes
      enabled_interfaces="${enabled_interfaces}${enabled_interfaces:+ }${interface}"
      ;;
    *)
      eval ${interface}_interface_enabled=no
      ;;
    esac
  done
  AC_MSG_RESULT([${enabled_interfaces}])
  ;;
esac

if test x${cxx_interface_enabled} = xyes
then
  build_cxx_interface=yes
fi
AM_CONDITIONAL(BUILD_CXX_INTERFACE, test x$build_cxx_interface = xyes)

if test x${c_interface_enabled} = xyes
then
  build_c_interface=yes
fi
AM_CONDITIONAL(BUILD_C_INTERFACE, test x$build_c_interface = xyes)

# Checks for systems for which the interface is enabled.

# Allow to specify the Java SDK installation directory.
AC_ARG_VAR([JAVA_HOME], [Java SDK installation directory])
AC_ARG_WITH(java,
  AS_HELP_STRING([--with-java=DIR], [use the Java SDK installed in DIR]),
  java_dir=$with_java,
  java_dir=$JAVA_HOME)

case "${host_os}" in
# Ask macOS for the selected JDK when no installation was specified.
darwin*)
  if test "x$java_dir" = x && test -x /usr/libexec/java_home
  then
    java_dir=`/usr/libexec/java_home 2>/dev/null`
  fi
  ;;
*)
  ;;
esac

if test "x$java_dir" != x
then
  JAVAPREFIX="${java_dir}/bin"
fi

# Checks for Java.
if test x${java_interface_enabled} = xyes
then
  # Check for Java programs. Order here is important: check first
  # for the compiler.
  AC_PROG_JAVAC
  AC_PROG_JAVA
  AC_PROG_JAR
  PPL_CHECK_JNI

  ac_save_CPPFLAGS="$CPPFLAGS"
  CPPFLAGS="$CPPFLAGS $JNIFLAGS"
  AC_LANG_PUSH(C++)
  # A compile-time check also gives the right answer when cross compiling.
  AC_MSG_CHECKING([whether jlong can contain data pointers])
  AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[#include <jni.h>]],
    [[static_assert(sizeof(jlong) >= sizeof(void*),
                    "jlong cannot contain a data pointer");]])],
  ac_jlong_can_contain_pointers=yes
  AC_MSG_RESULT(yes),
  ac_jlong_can_contain_pointers=no
  AC_MSG_RESULT(no))
  AC_LANG_POP(C++)
  CPPFLAGS="$ac_save_CPPFLAGS"
fi

# In order to build the Java interface, it must be enabled and all the
# Java tools must be available.
if test x${java_interface_enabled} = xyes \
&& test "x$JAVA" != xno \
&& test "x$ac_cv_javac_supports_enums" != xno \
&& test "x$ac_cv_prog_java_works" = xyes \
&& test "x$JAR" != xno \
&& test "x$ppl_jni_available" = xyes \
&& test x${ac_jlong_can_contain_pointers} = xyes
then
  build_java_interface=yes
fi
AM_CONDITIONAL(BUILD_JAVA_INTERFACE, test x$build_java_interface = xyes)


# Zarith supplies the OCaml integer representation and its public C bridge.
AC_ARG_WITH(
  [zarith],
  [AS_HELP_STRING([--with-zarith=DIR], [use Zarith installed in DIR])],
  [case "$withval" in
     yes | no) AC_MSG_ERROR([--with-zarith requires a directory]);;
     *) zarith_dir=$withval;;
   esac],
  [zarith_dir=])
AC_ARG_WITH([ocaml-libdir],
  [AS_HELP_STRING([--with-ocaml-libdir=DIR],
                  [install OCaml packages under DIR (default: LIBDIR/ocaml)])],
  [case "$withval" in
     yes | no) AC_MSG_ERROR([--with-ocaml-libdir requires a directory]);;
     *) ocaml_libdir=$withval;;
   esac],
  [ocaml_libdir='${libdir}/ocaml'])
AC_SUBST([ocaml_libdir])
ocamlc_zarith=no
ocamlopt_zarith=no
ocaml_shared=no
ocaml_native_plugin=no
OCAML_EXT_DLL=
OCAML_PIC_FLAGS=
if test x${ocaml_interface_enabled} = xyes; then
  AC_PROG_OCAML
  AC_PATH_TOOL([OCAMLFIND], [ocamlfind], [no])
  AC_PATH_TOOL([OCAMLMKLIB], [ocamlmklib], [no])
  AC_PATH_TOOL([OCAML], [ocaml], [no])
  if test "x$OCAMLC" != xno; then
    if test -z "$zarith_dir"; then
      if test "x$OCAMLFIND" != xno; then
        zarith_dir=`"$OCAMLFIND" query zarith 2>/dev/null` || zarith_dir=
      fi
      if test -z "$zarith_dir" && test -d "$OCAMLLIB/zarith"; then
        zarith_dir=$OCAMLLIB/zarith
      fi
    fi
    AC_MSG_CHECKING([for Zarith compatible with the selected OCaml compiler])
    cat >conftest.ml <<'PPL_OCAML_EOF'
let _ = Z.add (Z.of_int 1) (Z.of_string "123456789012345678901234567890")
PPL_OCAML_EOF
    if test -f "$zarith_dir/zarith.cma" \
       && test -f "$zarith_dir/zarith.h" \
       && "$OCAMLC" -I "$zarith_dir" -c conftest.ml >&AS_MESSAGE_LOG_FD 2>&1; then
      ocamlc_zarith=yes
      if test "x$OCAMLOPT" != xno && test -f "$zarith_dir/zarith.cmxa" \
         && "$OCAMLOPT" -I "$zarith_dir" -c conftest.ml >&AS_MESSAGE_LOG_FD 2>&1; then
        ocamlopt_zarith=yes
      fi
      cat >conftest-zarith.cc <<'PPL_ZARITH_EOF'
#include <gmp.h>
#include <zarith.h>
int main() {
  value (*from_mpz)(mpz_t) = &ml_z_from_mpz;
  void (*to_mpz)(mpz_t, value) = &ml_z_mpz_set_z;
  (void) from_mpz;
  (void) to_mpz;
  return 0;
}
PPL_ZARITH_EOF
      if $CXX $CPPFLAGS $CXXFLAGS $extra_includes \
         -I"$OCAMLLIB" -I"$zarith_dir" -c conftest-zarith.cc \
         -o conftest-zarith.$ac_objext >&AS_MESSAGE_LOG_FD 2>&1; then :
      else ocamlc_zarith=no; ocamlopt_zarith=no
      fi
      rm -f conftest-zarith.cc conftest-zarith.$ac_objext
      AC_MSG_RESULT([$ocamlc_zarith])
    else
      AC_MSG_RESULT([no])
    fi
    rm -f conftest.ml conftest.cmi conftest.cmo conftest.cmx conftest.o
  fi
  if test x$ocamlc_zarith = xyes && test "x$OCAMLMKLIB" != xno \
     && test "x`"$OCAMLMKLIB" -vnum`" = "x$OCAMLVERSION"; then
    build_ocaml_interface=yes
    OCAML_EXT_DLL=`"$OCAMLC" -config-var ext_dll`
    if test x$enable_shared = xyes \
       && test "x`"$OCAMLC" -config-var supports_shared_libraries`" = xtrue; then
      ocaml_shared=yes
      OCAML_PIC_FLAGS=$lt_prog_compiler_pic_CXX
      if test x$ocamlopt_zarith = xyes; then
        echo 'let version = 1' >conftest.ml
        if "$OCAMLOPT" -shared -o conftest.cmxs conftest.ml >&AS_MESSAGE_LOG_FD 2>&1; then
          ocaml_native_plugin=yes
        fi
        rm -f conftest.ml conftest.cmi conftest.cmx conftest.o conftest.cmxs
      fi
    fi
  else
    ocamlc_zarith=no
    ocamlopt_zarith=no
    case "${enable_interfaces-not_specified}" in
      not_specified | all)
        AC_MSG_WARN([disabling the OCaml interface: compatible OCaml, ocamlmklib and Zarith are required; use --with-zarith=DIR]);;
      *) AC_MSG_ERROR([the requested OCaml interface requires compatible OCaml, ocamlmklib and Zarith; use --with-zarith=DIR]);;
    esac
  fi
fi
AC_SUBST([zarith_dir])
AC_SUBST([OCAML_EXT_DLL])
AC_SUBST([OCAML_PIC_FLAGS])
OCAML_META_BYTE_PLUGIN=
OCAML_META_NATIVE_ARCHIVE=
OCAML_META_NATIVE_PLUGIN=
if test x$ocaml_shared = xyes; then
  OCAML_META_BYTE_PLUGIN='plugin(byte) = "ppl_ocaml.cma"'
fi
if test x$ocamlopt_zarith = xyes; then
  OCAML_META_NATIVE_ARCHIVE='archive(native) = "ppl_ocaml.cmxa"'
fi
if test x$ocaml_native_plugin = xyes; then
  OCAML_META_NATIVE_PLUGIN='plugin(native) = "ppl_ocaml.cmxs"'
fi
AC_SUBST([OCAML_META_BYTE_PLUGIN])
AC_SUBST([OCAML_META_NATIVE_ARCHIVE])
AC_SUBST([OCAML_META_NATIVE_PLUGIN])
AM_CONDITIONAL(HAVE_OCAMLC, test x$ocamlc_zarith = xyes)
AM_CONDITIONAL(HAVE_OCAMLOPT, test x$ocamlopt_zarith = xyes)
AM_CONDITIONAL(OCAML_SHARED, test x$ocaml_shared = xyes)
AM_CONDITIONAL(OCAML_NATIVE_PLUGIN, test x$ocaml_native_plugin = xyes)
AM_CONDITIONAL(HAVE_OCAML_TOPLEVEL, test -n "$OCAML" && test "x$OCAML" != xno)
case $host_os in
  darwin*) ocaml_darwin=yes;;
  *) ocaml_darwin=no;;
esac
AM_CONDITIONAL(OCAML_DARWIN, test x$ocaml_darwin = xyes)
AM_CONDITIONAL(BUILD_OCAML_INTERFACE, test x$build_ocaml_interface = xyes)

# Checks for Ciao Prolog.
if test x${ciao_prolog_interface_enabled} = xyes
then
  AC_CHECK_CIAO_PROLOG
fi

# The Ciao module is a dynamically loaded library: interfaces/Prolog/Ciao
# builds nothing unless shared libraries are enabled.
if test x${ciao_prolog_interface_enabled} = xyes \
&& test x$have_ciao_prolog = xyes \
&& test x"$enable_shared" != xyes
then
  AC_MSG_WARN([the Ciao Prolog interface requires --enable-shared])
fi
if test x${ciao_prolog_interface_enabled} = xyes \
&& test x$have_ciao_prolog = xyes \
&& test x"$enable_shared" = xyes
then
  build_ciao_prolog_interface=yes
fi
AM_CONDITIONAL(BUILD_CIAO_PROLOG_INTERFACE,
               test x$build_ciao_prolog_interface = xyes)

# Checks for GNU Prolog.
if test x${gnu_prolog_interface_enabled} = xyes
then
  AC_CHECK_GNU_PROLOG
fi

if test x${gnu_prolog_interface_enabled} = xyes \
&& test x$have_gnu_prolog = xyes
then
  build_gnu_prolog_interface=yes
fi
AM_CONDITIONAL(BUILD_GNU_PROLOG_INTERFACE,
               test x$build_gnu_prolog_interface = xyes)

# Checks for SICStus.
if test x${sicstus_prolog_interface_enabled} = xyes
then
  AC_CHECK_SICSTUS_PROLOG
fi

if test x${sicstus_prolog_interface_enabled} = xyes \
&& test x$have_sicstus_prolog = xyes
then
  build_sicstus_prolog_interface=yes
fi
AM_CONDITIONAL(BUILD_SICSTUS_PROLOG_INTERFACE,
               test x$build_sicstus_prolog_interface = xyes)

# Checks for SWI-Prolog.
if test x${swi_prolog_interface_enabled} = xyes
then
  AC_CHECK_SWI_PROLOG
fi

# Exclude the SWI-Prolog foreign-code adapter on Cygwin.
if test x${swi_prolog_interface_enabled} = xyes \
&& test x$have_swi_prolog = xyes \
&& test x"${host_os}" != xcygwin
then
  build_swi_prolog_interface=yes
fi
AM_CONDITIONAL(BUILD_SWI_PROLOG_INTERFACE,
               test x$build_swi_prolog_interface = xyes)

# Checks for XSB.
if test x${xsb_prolog_interface_enabled} = xyes
then
  AC_CHECK_XSB_PROLOG
fi

if test x${xsb_prolog_interface_enabled} = xyes \
&& test x$have_xsb_prolog = xyes
then
  build_xsb_prolog_interface=yes
fi
AM_CONDITIONAL(BUILD_XSB_PROLOG_INTERFACE,
               test x$build_xsb_prolog_interface = xyes)

# Checks for YAP.
if test x${yap_prolog_interface_enabled} = xyes
then
  AC_CHECK_YAP_PROLOG
fi

# The YAP module is a dynamically loaded library: interfaces/Prolog/YAP
# builds nothing unless shared libraries are enabled.
if test x${yap_prolog_interface_enabled} = xyes \
&& test x$have_yap_prolog = xyes \
&& test x"$enable_shared" != xyes
then
  AC_MSG_WARN([the YAP Prolog interface requires --enable-shared])
fi
if test x${yap_prolog_interface_enabled} = xyes \
&& test x$have_yap_prolog = xyes \
&& test x"$enable_shared" = xyes
then
  build_yap_prolog_interface=yes
fi
AM_CONDITIONAL(BUILD_YAP_PROLOG_INTERFACE,
               test x$build_yap_prolog_interface = xyes)

# Test if some Prolog interfaces have to be built.
if test x$build_ciao_prolog_interface = xyes \
|| test x$build_gnu_prolog_interface = xyes \
|| test x$build_sicstus_prolog_interface = xyes \
|| test x$build_swi_prolog_interface = xyes \
|| test x$build_xsb_prolog_interface = xyes \
|| test x$build_yap_prolog_interface = xyes
then
  build_some_prolog_interfaces=yes
fi
AM_CONDITIONAL(BUILD_SOME_PROLOG_INTERFACES,
               test x$build_some_prolog_interfaces = xyes)

built_interface_list=
missing_interface_list=
for interface in $available_interfaces
do
  eval ppl_build_interface=\$build_${interface}_interface
  eval ppl_requested_interface=\$${interface}_interface_enabled
  if test x"$ppl_build_interface" = xyes; then
    built_interface_list="${built_interface_list}${built_interface_list:+ }${interface}"
  elif test x"$ppl_requested_interface" = xyes; then
    missing_interface_list="${missing_interface_list}${missing_interface_list:+ }${interface}"
  fi
done
AC_MSG_NOTICE([Interfaces to be built: ${built_interface_list:-none}])
if test x"$explicit_interface_list" = xyes && test -n "$missing_interface_list"; then
  AC_MSG_ERROR([Requested interfaces unavailable: $missing_interface_list. See the dependency checks above and config.log.])
fi

if test x$build_documentation = xyes \
|| test x$build_c_interface = xyes \
|| test x$build_java_interface = xyes \
|| test x$build_ocaml_interface = xyes \
|| test x$build_some_prolog_interfaces = xyes
then
  # The documentation regression also expands the Prolog manual templates.
  # Look for a recent enough version of GNU M4.
  AC_PROG_GNU_M4
fi

# Define the list of instantiations that are enabled by default.
# Different instantiations are separated by a '@' character.
di="        Polyhedron @ Grid"
di="${di} @ Rational_Box"
di="${di} @ BD_Shape<mpz_class> @ BD_Shape<mpq_class>"
di="${di} @ Octagonal_Shape<mpz_class> @ Octagonal_Shape<mpq_class>"
di="${di} @ Constraints_Product<C_Polyhedron, Grid>"
di="${di} @ Pointset_Powerset<C_Polyhedron>"
di="${di} @ Pointset_Powerset<NNC_Polyhedron>"
if test $ac_supported_double = 1
then
  di="${di} @ Double_Box @ BD_Shape<double> @ Octagonal_Shape<double>"
fi
default_instantiations="${di}"

# Define the list of all instantiations.
# Different instantiations are separated by a '@' character.
ai="        Int8_Box @ Int16_Box @ Int32_Box @ Int64_Box"
ai="${ai} @ Uint8_Box @ Uint16_Box @ Uint32_Box @ Uint64_Box"
ai="${ai} @ Z_Box @ Rational_Box"
ai="${ai} @ BD_Shape<int8_t> @ BD_Shape<int16_t>"
ai="${ai} @ BD_Shape<int32_t> @ BD_Shape<int64_t>"
ai="${ai} @ BD_Shape<mpz_class> @ BD_Shape<mpq_class>"
ai="${ai} @ Octagonal_Shape<int8_t> @ Octagonal_Shape<int16_t>"
ai="${ai} @ Octagonal_Shape<int32_t> @ Octagonal_Shape<int64_t>"
ai="${ai} @ Octagonal_Shape<mpz_class> @ Octagonal_Shape<mpq_class>"
ai="${ai} @ Polyhedron @ Grid"
ai="${ai} @ Pointset_Powerset<Int8_Box> @ Pointset_Powerset<Int16_Box>"
ai="${ai} @ Pointset_Powerset<Int32_Box> @ Pointset_Powerset<Int64_Box>"
ai="${ai} @ Pointset_Powerset<Uint8_Box> @ Pointset_Powerset<Uint16_Box>"
ai="${ai} @ Pointset_Powerset<Uint32_Box> @ Pointset_Powerset<Uint64_Box>"
ai="${ai} @ Pointset_Powerset<Rational_Box> @ Pointset_Powerset<Z_Box>"
ai="${ai} @ Pointset_Powerset<BD_Shape<int8_t> >"
ai="${ai} @ Pointset_Powerset<BD_Shape<int16_t> >"
ai="${ai} @ Pointset_Powerset<BD_Shape<int32_t> >"
ai="${ai} @ Pointset_Powerset<BD_Shape<int64_t> >"
ai="${ai} @ Pointset_Powerset<BD_Shape<mpq_class> >"
ai="${ai} @ Pointset_Powerset<BD_Shape<mpz_class> >"
ai="${ai} @ Pointset_Powerset<Octagonal_Shape<int8_t> >"
ai="${ai} @ Pointset_Powerset<Octagonal_Shape<int16_t> >"
ai="${ai} @ Pointset_Powerset<Octagonal_Shape<int32_t> >"
ai="${ai} @ Pointset_Powerset<Octagonal_Shape<int64_t> >"
ai="${ai} @ Pointset_Powerset<Octagonal_Shape<mpq_class> >"
ai="${ai} @ Pointset_Powerset<Octagonal_Shape<mpz_class> >"
ai="${ai} @ Pointset_Powerset<C_Polyhedron>"
ai="${ai} @ Pointset_Powerset<NNC_Polyhedron>"
ai="${ai} @ Pointset_Powerset<Grid>"
ai="${ai} @ Constraints_Product<C_Polyhedron, Grid>"
ai="${ai} @ Constraints_Product<NNC_Polyhedron, Grid>"
ai="${ai} @ Constraints_Product<Grid, C_Polyhedron>"
ai="${ai} @ Constraints_Product<Grid, NNC_Polyhedron>"
if test $ac_supported_float = 1
then
  ai="${ai} @ Float_Box @ BD_Shape<float>"
  ai="${ai} @ Octagonal_Shape<float>"
  ai="${ai} @ Pointset_Powerset<Float_Box>"
  ai="${ai} @ Pointset_Powerset<BD_Shape<float> >"
  ai="${ai} @ Pointset_Powerset<Octagonal_Shape<float> >"
fi
if test $ac_supported_double = 1
then
  ai="${ai} @ Double_Box @ BD_Shape<double>"
  ai="${ai} @ Octagonal_Shape<double>"
  ai="${ai} @ Pointset_Powerset<Double_Box>"
  ai="${ai} @ Pointset_Powerset<BD_Shape<double> >"
  ai="${ai} @ Pointset_Powerset<Octagonal_Shape<double> >"
fi
if test $ac_supported_long_double = 1
then
  ai="${ai} @ Long_Double_Box @ BD_Shape<long double>"
  ai="${ai} @ Octagonal_Shape<long double>"
  ai="${ai} @ Pointset_Powerset<Long_Double_Box>"
  ai="${ai} @ Pointset_Powerset<BD_Shape<long double> >"
  ai="${ai} @ Pointset_Powerset<Octagonal_Shape<long double> >"
fi
available_instantiations=${ai}

enableval=not_specified
AC_MSG_CHECKING([which instantiations are enabled])
AC_ARG_ENABLE(instantiations,
  AS_HELP_STRING([--enable-instantiations=INSTANTIATIONS],
                 [enable instantiations for the non-C++ interfaces]))
case x"${enableval}" in
xyes | x)
  ai_one_per_line=`echo "${available_instantiations}" | sed -e 's/ *@ */\n/g' -e 's/ *\([[A-Z]]\)/\1/g'`
  AC_MSG_ERROR([
--enable-instantiations needs at least one argument chosen among none,
all, and an @-separated list of instantiation specifiers included
in the following list:
${ai_one_per_line}])
  ;;
xno | xnone)
  enableval=
  AC_MSG_RESULT(none)
  ;;
*)
  if test x"${enableval}" = xnot_specified
  then
    enableval=${default_instantiations}
  elif test x"${enableval}" = xall
  then
    enableval=${available_instantiations}
  fi
  # Avoid extra blanks.
  required_instantiations=`echo "${enableval}" | sed -e 's/[[    ]][[    ]]*/ /g' -e 's/[[ ]]*\([[@<>,]]\)/\1/g' -e 's/\([[@<>,]]\)[[ ]]*/\1/g' -e 's/>>/> >/g' -e 's/^[[ ]]//g' -e 's/[[ ]]$//g'`
  # Check the specified instantiations for validity.
  ac_save_CPPFLAGS="$CPPFLAGS"
  CPPFLAGS="$CPPFLAGS -I${srcdir} ${gmp_include_options}"
  old_IFS="${IFS}"
  IFS=@
  set -- ${required_instantiations}
  IFS="${old_IFS}"
  for instantiation
  do
    AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#include "instchk.hh"

using namespace Parma_Polyhedra_Library;

bool valid = ${instantiation}::valid_instantiation();
]])],
      valid_instantiation=yes,
      valid_instantiation=no)
    if test x${valid_instantiation} != xyes
    then
      AC_MSG_ERROR([invalid instantiation ${instantiation}])
    fi
  done
  CPPFLAGS="$ac_save_CPPFLAGS"
  required_instantiations_canonical_names=`echo "${required_instantiations}" | sed -e 's/> //g' -e 's/>//g' -e 's/[[< ,]]/_/g'`

  required_instantiations_c_source_names=`echo "${required_instantiations_canonical_names}" | sed -e 's/@Pointset_Powerset_Polyhedron/@Pointset_Powerset_C_Polyhedron@Pointset_Powerset_NNC_Polyhedron/g' -e 's/^Pointset_Powerset_Polyhedron/Pointset_Powerset_C_Polyhedron@Pointset_Powerset_NNC_Polyhedron/g'`
  required_instantiations_c_cxx_objects=`echo "${required_instantiations_c_source_names}" | sed -e 's/@/.lo /g' -e 's/$/.lo/g' | sed -e 's/\([[^. ]]*\)\.lo/ppl_c_\1.lo/g'`
  required_instantiations_c_cxx_sources=`echo "${required_instantiations_c_cxx_objects}" | sed -e 's/\([[^. ]]*\)\.lo/\1.cc/g'`
  required_instantiations_c_cxx_headers=`echo "${required_instantiations_c_cxx_sources}" | sed -e 's/\.cc/.hh/g'`

  required_instantiations_prolog_source_names=`echo "${required_instantiations_canonical_names}" | sed -e 's/@Pointset_Powerset_Polyhedron/@Pointset_Powerset_C_Polyhedron@Pointset_Powerset_NNC_Polyhedron/g' -e 's/^Pointset_Powerset_Polyhedron/Pointset_Powerset_C_Polyhedron@Pointset_Powerset_NNC_Polyhedron/g'`
  required_instantiations_prolog_cxx_objects=`echo "${required_instantiations_prolog_source_names}" | sed -e 's/@/.lo /g' -e 's/$/.lo/g' | sed -e 's/\([[^. ]]*\)\.lo/ppl_prolog_\1.lo/g'`
  required_instantiations_prolog_cxx_sources=`echo "${required_instantiations_prolog_cxx_objects}" | sed -e 's/\([[^. ]]*\)\.lo/\1.cc/g'`
  required_instantiations_prolog_cxx_headers=`echo "${required_instantiations_prolog_cxx_sources}" | sed -e 's/\.cc/.hh/g'`
  required_instantiations_prolog_generated_test_sources=`echo "${required_instantiations_prolog_source_names}" | sed -e 's/@/.pl /g' -e 's/$/.pl/g' | sed -e 's/\([[^. ]]*\)\.pl/ppl_prolog_generated_test_\1.pl/g'`

  required_instantiations_java_source_names=`echo "${required_instantiations_canonical_names}" | sed -e 's/^Polyhedron/Polyhedron@C_Polyhedron@NNC_Polyhedron/g' -e 's/@Polyhedron/@Polyhedron@C_Polyhedron@NNC_Polyhedron/g' -e 's/@Pointset_Powerset_Polyhedron/@Pointset_Powerset_C_Polyhedron@Pointset_Powerset_NNC_Polyhedron/g' -e 's/^Pointset_Powerset_Polyhedron/Pointset_Powerset_C_Polyhedron@Pointset_Powerset_NNC_Polyhedron/g' | sed -e 's/Pointset_Powerset_[[a-zA-Z0-9_]]*/&@&_Iterator/g'`
  required_instantiations_java_sources=`echo "${required_instantiations_java_source_names}" | sed -e 's/@/.java /g' -e 's/$/.java/g'`
  required_instantiations_java_classes=`echo "${required_instantiations_java_sources}" | sed -e 's/\.java/.class/g'`
  required_instantiations_java_cxx_headers_sources=`echo "${required_instantiations_java_sources}" | sed -e 's/\([[^. ]]*\)\.java/parma_polyhedra_library_\1.h/g'`
  required_instantiations_java_cxx_objects=`echo "${required_instantiations_canonical_names}" | sed -e 's/@/.lo /g' -e 's/$/.lo/g' | sed -e 's/\([[^. ]]*\)\.lo/ppl_java_\1.lo/g'`
  required_instantiations_java_cxx_sources=`echo "${required_instantiations_java_cxx_objects}" | sed -e 's/\([[^. ]]*\)\.lo/\1.cc/g'`

  required_instantiations_ocaml_source_names=`echo "${required_instantiations_canonical_names}" | sed -e 's/@Pointset_Powerset_Polyhedron/@Pointset_Powerset_C_Polyhedron@Pointset_Powerset_NNC_Polyhedron/g' -e 's/^Pointset_Powerset_Polyhedron/Pointset_Powerset_C_Polyhedron@Pointset_Powerset_NNC_Polyhedron/g'`
  required_instantiations_ocaml_cxx_objects=`echo "${required_instantiations_ocaml_source_names}" | sed -e 's/@/.o /g' -e 's/$/.o/g' | sed -e 's/\([[^. ]]*\)\.o/ppl_ocaml_\1.o/g'`
  required_instantiations_ocaml_cxx_sources=`echo "${required_instantiations_ocaml_cxx_objects}" | sed -e 's/\([[^. ]]*\)\.o/\1.cc/g'`
  required_instantiations_ocaml_cxx_headers=`echo "${required_instantiations_ocaml_cxx_sources}" | sed -e 's/\.cc/.hh/g'`

  AC_MSG_RESULT([${required_instantiations}])
  ;;
esac

# Legacy domain-specific fixtures require their standalone interface.
case "@${required_instantiations_canonical_names}@" in
  *@Polyhedron@*) has_polyhedron_interface=yes ;;
  *) has_polyhedron_interface=no ;;
esac
AM_CONDITIONAL(HAS_POLYHEDRON_INTERFACE,
               test x$has_polyhedron_interface = xyes)
AC_SUBST(has_polyhedron_interface)

enableval=no
AC_MSG_CHECKING([whether tests should be run under Valgrind])
AC_ARG_ENABLE(valgrind-tests,
  AS_HELP_STRING([--enable-valgrind-tests],
                 [run library tests under Valgrind]))
case "${enableval}" in
yes)
  AC_CHECK_PROG(VALGRIND, valgrind, valgrind)
  if test x"$VALGRIND" = xvalgrind
  then
    AC_MSG_RESULT(yes)
    enable_valgrind_tests=yes
  else
    AC_MSG_ERROR([bad value ${enableval} for --enable-valgrind-tests, cannot find Valgrind])
  fi
  ;;
no)
  AC_MSG_RESULT(no)
  enable_valgrind_tests=no
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-valgrind-tests, needs yes or no])
  ;;
esac
AM_CONDITIONAL(VALGRIND_TESTS_ENABLED, test x"$enable_valgrind_tests" = xyes)

enableval=thorough
AC_MSG_CHECKING([whether `make check' does a thorough or quick check])
AC_ARG_ENABLE(check,
  AS_HELP_STRING([--enable-check=KIND],
                 [select thorough or quick `make check']))
case "${enableval}" in
thorough)
  AC_MSG_RESULT(thorough)
  ;;
quick)
  AC_MSG_RESULT(quick)
  ;;
*)
  AC_MSG_ERROR([bad value ${enableval} for --enable-check, needs thorough or quick])
  ;;
esac
AM_CONDITIONAL(THOROUGH_MAKE_CHECK, test x"$enableval" = xthorough)

# Checks for md5sum.
AC_CHECK_PROG(MD5SUM, md5sum, md5sum)
AM_CONDITIONAL(HAVE_MD5SUM, test x$MD5SUM = xmd5sum)
if test x$MD5SUM = xmd5sum
then
  AC_TEXT_MD5SUM
fi

# GLPK is used only by the optional ppl_lpsol demo.
AC_ARG_WITH([glpk],
  AS_HELP_STRING([--with-glpk@<:@=DIR@:>@],
                 [build ppl_lpsol using GLPK, optionally from DIR/include and DIR's library directories (default: auto)]),
  [glpk_requested=yes], [with_glpk=yes; glpk_requested=no])
GLPK_CPPFLAGS=
GLPK_LDFLAGS=
GLPK_LIBS=
have_glpk=no
have_glpk_header=no
AC_LANG_PUSH([C])
if test x"$with_glpk" != xno; then
  glpk_save_ac_compile=$ac_compile
  glpk_save_ac_link=$ac_link
  glpk_save_LIBS=$LIBS
  case "$with_glpk" in
    '') AC_MSG_ERROR([--with-glpk needs yes, no, or an installation prefix]) ;;
    yes)
      AC_CHECK_HEADERS([glpk.h glpk/glpk.h], [have_glpk_header=yes])
      GLPK_LIBS=-lglpk
      ;;
    *)
      case "$with_glpk" in
        /* | ?:[[\\/]]*) glpk_prefix=$with_glpk ;;
        *) glpk_prefix="$ac_pwd/$with_glpk" ;;
      esac
      if test -f "$glpk_prefix/include/glpk.h"; then
        AC_DEFINE([HAVE_GLPK_H], [1], [Define to 1 if you have the <glpk.h> header file.])
      elif test -f "$glpk_prefix/include/glpk/glpk.h"; then
        AC_DEFINE([HAVE_GLPK_GLPK_H], [1], [Define to 1 if you have the <glpk/glpk.h> header file.])
      else
        AC_MSG_ERROR([the requested GLPK prefix $with_glpk has no GLPK header in include])
      fi
      have_glpk_header=yes
      case "$host_os" in
        darwin*) glpk_libnames='libglpk.dylib libglpk.a' ;;
        mingw*|cygwin*) glpk_libnames='libglpk.dll.a libglpk.a' ;;
        *) glpk_libnames='libglpk.so libglpk.a' ;;
      esac
      glpk_multiarch=$($CC $CFLAGS -print-multiarch 2>/dev/null) || glpk_multiarch=
      # Clang may lack -print-multiarch on Linux. The canonical host,
      # without its vendor, also identifies the usual multiarch directory.
      case "$host_os:$glpk_multiarch" in
        linux*:) glpk_multiarch=$host_cpu-$host_os ;;
      esac
      case "$glpk_multiarch" in
        .|..|*[[!A-Za-z0-9_.-]]*) glpk_multiarch= ;;
      esac
      glpk_library=
      for glpk_libdir in "$glpk_prefix/lib" "$glpk_prefix/lib64" \
                         ${glpk_multiarch:+"$glpk_prefix/lib/$glpk_multiarch"}; do
        for glpk_libname in $glpk_libnames; do
          if test -f "$glpk_libdir/$glpk_libname"; then
            glpk_library="$glpk_libdir/$glpk_libname"
            break 2
          fi
        done
      done
      if test -z "$glpk_library"; then
        AC_MSG_ERROR([the requested GLPK prefix $with_glpk has no GLPK library in its library directories])
      fi
      glpk_quote_word () {
        glpk_quoted=$(printf '%s' "$[]1" | "$SED" "s/'/'\\\\''/g")
        printf "'%s'" "$glpk_quoted"
      }
      GLPK_CPPFLAGS=$(glpk_quote_word "-I$glpk_prefix/include")
      GLPK_LDFLAGS=$(glpk_quote_word "-R$glpk_libdir")
      GLPK_LIBS=$(glpk_quote_word "$glpk_library")
      # Insert a shell-quoted word before Autoconf evaluates each command.
      ac_compile=${ac_compile%%'$CPPFLAGS'*}"$GLPK_CPPFLAGS "'$CPPFLAGS'${ac_compile#*'$CPPFLAGS'}
      ac_link=${ac_link%%'$CPPFLAGS'*}"$GLPK_CPPFLAGS "'$CPPFLAGS'${ac_link#*'$CPPFLAGS'}
      ;;
  esac
  if test x"$have_glpk_header" = xyes; then
    # An explicit prefix supplies a library file, so the link test cannot
    # succeed by finding another libglpk farther down the search path.
    ac_link=${ac_link%%'$LIBS'*}"$GLPK_LIBS "'$LIBS'${ac_link#*'$LIBS'}
    LIBS="$extra_libraries $LIBS"
    AC_MSG_CHECKING([whether the GLPK headers and library can be used together])
    AC_LINK_IFELSE([AC_LANG_PROGRAM([[
#if defined(HAVE_GLPK_GLPK_H)
#include <glpk/glpk.h>
#elif defined(HAVE_GLPK_H)
#include <glpk.h>
#endif
]], [[
      glp_prob* problem = glp_create_prob();
      glp_smcp options;
      glp_init_smcp(&options);
      glp_exact(problem, &options);
      glp_delete_prob(problem);
    ]])], [have_glpk=yes], [have_glpk=no])
    AC_MSG_RESULT([$have_glpk])
  fi
  if test x"$have_glpk" = xyes; then
    AC_CHECK_DECL(lib_set_print_hook,
                  AC_DEFINE(PPL_GLPK_HAS_LIB_SET_PRINT_HOOK,
                            1,
                            [Defined if GLPK provides lib_set_print_hook().]),
                  ,
                  [
#if defined(HAVE_GLPK_GLPK_H)
#include <glpk/glpk.h>
#elif defined(HAVE_GLPK_H)
#include <glpk.h>
#endif
                  ])
    AC_CHECK_FUNC(_glp_lib_print_hook,
                  AC_DEFINE(PPL_GLPK_HAS_GLP_LIB_PRINT_HOOK,
                            1,
                            [Defined if GLPK provides _glp_lib_print_hook().]))
    AC_CHECK_DECL(glp_term_out,
                  AC_DEFINE(PPL_GLPK_HAS_GLP_TERM_OUT,
                            1,
                            [Defined if GLPK provides glp_term_out().]),
                  ,
                  [
#if defined(HAVE_GLPK_GLPK_H)
#include <glpk/glpk.h>
#elif defined(HAVE_GLPK_H)
#include <glpk.h>
#endif
                  ])
    AC_CHECK_DECL(glp_term_hook,
                  AC_DEFINE(PPL_GLPK_HAS_GLP_TERM_HOOK,
                            1,
                            [Defined if GLPK provides glp_term_hook().]),
                  ,
                  [
#if defined(HAVE_GLPK_GLPK_H)
#include <glpk/glpk.h>
#elif defined(HAVE_GLPK_H)
#include <glpk.h>
#endif
                  ])
  fi
  ac_compile=$glpk_save_ac_compile
  ac_link=$glpk_save_ac_link
  LIBS=$glpk_save_LIBS
fi
AC_LANG_POP([C])
if test x"$have_glpk" != xyes && test x"$with_glpk" != xno; then
  if test x"$glpk_requested" = xyes; then
    AC_MSG_ERROR([GLPK was requested but its headers and library could not be linked together; see config.log])
  elif test x"$build_ppl_lpsol" = xyes && test x"$build_c_interface" = xyes; then
    AC_MSG_WARN([ppl_lpsol will be skipped because usable GLPK headers and library were not found. Use --with-glpk=DIR for a non-default installation.])
  fi
fi
AC_SUBST([GLPK_CPPFLAGS])
AC_SUBST([GLPK_LDFLAGS])
AC_SUBST([GLPK_LIBS])
AM_CONDITIONAL([HAVE_GLPK], [test x"$have_glpk" = xyes])
AC_MSG_CHECKING([whether ppl_lpsol will be built])
if test x"$build_ppl_lpsol" != xyes; then
  AC_MSG_RESULT([no (disabled)])
elif test x"$build_c_interface" != xyes; then
  AC_MSG_RESULT([no (the C interface is not built)])
elif test x"$with_glpk" = xno; then
  AC_MSG_RESULT([no (--without-glpk)])
elif test x"$have_glpk" != xyes; then
  AC_MSG_RESULT([no (GLPK not available)])
else
  AC_MSG_RESULT([yes])
fi

# Checks for header declarations.
AC_CHECK_DECLS([RLIMIT_DATA, RLIMIT_RSS, RLIMIT_VMEM, RLIMIT_AS],
               ,
               ,
               [
#ifdef HAVE_SYS_RESOURCE_H
# include <sys/resource.h>
#endif
               ])

AC_CHECK_DECLS([getrusage, setrlimit],
               ,
               ,
               [
#ifdef HAVE_SYS_TIME_H
# include <sys/time.h>
#endif
#ifdef HAVE_SYS_RESOURCE_H
# include <sys/resource.h>
#endif
])

AC_CHECK_DECLS([setitimer], [], [], [[
#ifdef HAVE_SYS_TIME_H
# include <sys/time.h>
#endif
]])

AC_CHECK_DECLS([sigaction], , , [#include <csignal>])

# Watchdog transactions require a signal mask that is specified for threads.
ppl_saved_sigmask_LIBS="$LIBS"
# FreeBSD libc exports no-op pthread stubs. Link the thread implementation
# even for PPL builds without per-thread numerical state.
AS_CASE([$host_os], [freebsd*], [
  AS_IF([test "x$enable_thread_safe" != xyes], [
    AC_CHECK_LIB([pthread], [pthread_sigmask], [
      LIBS="-lpthread $LIBS"
      extra_libraries="${extra_libraries}${extra_libraries:+ }-lpthread"
      PPL_PC_PRIVATE_LIBS="$PPL_PC_PRIVATE_LIBS -lpthread"
    ], [
      AC_MSG_ERROR([FreeBSD Watchdog support requires the POSIX thread library (-lpthread)])
    ])
  ])
])
AC_SEARCH_LIBS([pthread_sigmask], [pthread], [
  AC_CHECK_DECL([pthread_sigmask], [
    AC_DEFINE([PPL_HAVE_PTHREAD_SIGMASK], [1],
              [Define to 1 if pthread_sigmask is declared and linkable.])
    AS_IF([test "x$ac_cv_search_pthread_sigmask" != "xnone required"], [
      extra_libraries="${extra_libraries}${extra_libraries:+ }${ac_cv_search_pthread_sigmask}"
      PPL_PC_PRIVATE_LIBS="$PPL_PC_PRIVATE_LIBS $ac_cv_search_pthread_sigmask"
    ])
  ], [
    LIBS="$ppl_saved_sigmask_LIBS"
    AC_DEFINE([PPL_HAVE_PTHREAD_SIGMASK], [0],
              [Define to 1 if pthread_sigmask is declared and linkable.])
  ], [[#include <csignal>]])
], [
  AC_DEFINE([PPL_HAVE_PTHREAD_SIGMASK], [0],
            [Define to 1 if pthread_sigmask is declared and linkable.])
])

# Checks for typedefs, structures, and compiler characteristics.
AC_CHECK_TYPES([timeval])
AC_CHECK_TYPES([siginfo_t], [], [], [[
#include <signal.h>
]])

# Check whether we can limit memory in C and C++ using setrlimit().
AC_CXX_SUPPORTS_LIMITING_MEMORY

# Checks for library functions.
# Nothing for the time being.

# If we are using GCC or Clang (including Intel LLVM), we want to compile
# with lots of warnings enabled, but we still want to disable some warnings
# that give rise to false positives.
if test x"$GCC" = xyes
then
  if test x"$CLANG" = xyes
  then
    CFLAGS="$CFLAGS -Weverything -Wno-exit-time-destructors -Wno-global-constructors -Wno-documentation -Wno-missing-noreturn -Wno-covered-switch-default -Wno-unreachable-code -Wno-c++98-compat-pedantic -Wno-switch-enum -Wno-sign-conversion -Wno-c++98-compat -Wno-padded -Wno-disabled-macro-expansion -Wno-c++11-long-long -Wno-zero-length-array -Wno-documentation-unknown-command"
    AC_CLANG_WARNING_WORKAROUNDS([C], [CFLAGS])
  else
    CFLAGS="$CFLAGS -W -Wall -Wno-type-limits"
  fi
fi
if test x"$GXX" = xyes
then
  if test x"$CLANGXX" = xyes
  then
    CXXFLAGS="$CXXFLAGS -Weverything -Wno-exit-time-destructors -Wno-global-constructors -Wno-documentation -Wno-missing-noreturn -Wno-covered-switch-default -Wno-unreachable-code -Wno-c++98-compat-pedantic -Wno-switch-enum -Wno-sign-conversion -Wno-c++98-compat -Wno-padded -Wno-disabled-macro-expansion -Wno-c++11-long-long -Wno-zero-length-array -Wno-documentation-unknown-command"
    AC_CLANG_WARNING_WORKAROUNDS([C++], [CXXFLAGS])
  else
    CXXFLAGS="$CXXFLAGS -W -Wall -Wno-type-limits"
  fi
fi

AC_SUBST(LIBEXT, [$libext])
AC_SUBST(SHREXT, [$shrext_cmds])
AC_SUBST(extra_includes)
# Discovery metadata needs private link dependencies without build flags.
PPL_CHECK_CXX_RUNTIME_LIBS

# Detect exception-runtime defects before selecting allocation-failure tests.
PPL_CHECK_CXX_VECTOR_UNWIND

# Verify shared-library replacement allocation before selecting its fixtures.
PPL_CHECK_CXX_NEW_INTERPOSITION
PPL_CHECK_BD_COMPILE_EVIDENCE

# ocamlmklib accepts ordinary library flags, not Libtool's .la inputs.
OCAML_STUB_LIBS=
for ppl_library in $extra_libraries $PPL_CXX_LIBS; do
  case "$ppl_library" in
    "$gmp_build_dir/libgmp.la") ppl_library="-L$gmp_build_dir/.libs -lgmpxx -lgmp";;
    "$gmp_build_dir/libgmpxx.la") continue;;
  esac
  OCAML_STUB_LIBS="$OCAML_STUB_LIBS $ppl_library"
done
AC_SUBST([OCAML_STUB_LIBS])
AC_SUBST([PPL_PC_PRIVATE_LIBS])
AC_SUBST([PPL_PC_CXX_FLAGS])
AC_SUBST([PPL_PC_C_FLAGS])
PPL_CONFIG_CXX_RUNTIME_LIBS=$(printf '%s\n' "$PPL_CXX_LIBS" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_CXX_RUNTIME_LIBS])

# config.status substitutes these into C literals and pkg-config flag fields.
# Keep directory tokens for relocation; neither helper evaluates shell text.
ppl_metadata_prefix=$prefix
test x"$ppl_metadata_prefix" != xNONE || ppl_metadata_prefix=$ac_default_prefix
ppl_metadata_exec_prefix=$exec_prefix
test x"$ppl_metadata_exec_prefix" != xNONE || ppl_metadata_exec_prefix='${prefix}'
PPL_CONFIG_PREFIX=$(printf '%s\n' "$ppl_metadata_prefix" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_PREFIX])
PPL_CONFIG_EXEC_PREFIX=$(printf '%s\n' "$ppl_metadata_exec_prefix" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_EXEC_PREFIX])
PPL_CONFIG_INCLUDEDIR=$(printf '%s\n' "$includedir" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_INCLUDEDIR])
PPL_CONFIG_BINDIR=$(printf '%s\n' "$bindir" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_BINDIR])
PPL_CONFIG_LIBDIR=$(printf '%s\n' "$libdir" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_LIBDIR])
PPL_CONFIG_DATAROOTDIR=$(printf '%s\n' "$datarootdir" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_DATAROOTDIR])
PPL_CONFIG_DATADIR=$(printf '%s\n' "$datadir" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_DATADIR])
PPL_CONFIG_CPPFLAGS=$(printf '%s\n' "$CPPFLAGS" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_CPPFLAGS])
PPL_CONFIG_CFLAGS=$(printf '%s\n' "$CFLAGS" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_CFLAGS])
PPL_CONFIG_CXXFLAGS=$(printf '%s\n' "$CXXFLAGS" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_CXXFLAGS])
PPL_CONFIG_LDFLAGS=$(printf '%s\n' "$LDFLAGS" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_LDFLAGS])
PPL_CONFIG_CLIENT_CFLAGS=$(printf '%s\n' "$PPL_PC_C_FLAGS" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_CLIENT_CFLAGS])
PPL_CONFIG_CLIENT_CXXFLAGS=$(printf '%s\n' "$PPL_PC_CXX_FLAGS" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_CLIENT_CXXFLAGS])
PPL_CONFIG_EXTRA_INCLUDES=$(printf '%s\n' "$extra_includes" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_EXTRA_INCLUDES])
PPL_CONFIG_EXTRA_LIBRARIES=$(printf '%s\n' "$extra_libraries" | $SED -f "$srcdir/utils/escape_c_string.sed")
AC_SUBST([PPL_CONFIG_EXTRA_LIBRARIES])
PPL_PC_PREFIX=$(printf '%s\n' "$ppl_metadata_prefix" | $SED -f "$srcdir/utils/escape_pc_path.sed")
AC_SUBST([PPL_PC_PREFIX])
PPL_PC_EXEC_PREFIX=$(printf '%s\n' "$ppl_metadata_exec_prefix" | $SED -f "$srcdir/utils/escape_pc_path.sed")
AC_SUBST([PPL_PC_EXEC_PREFIX])
PPL_PC_LIBDIR=$(printf '%s\n' "$libdir" | $SED -f "$srcdir/utils/escape_pc_path.sed")
AC_SUBST([PPL_PC_LIBDIR])
PPL_PC_INCLUDEDIR=$(printf '%s\n' "$includedir" | $SED -f "$srcdir/utils/escape_pc_path.sed")
AC_SUBST([PPL_PC_INCLUDEDIR])

AC_SUBST(extra_libraries)
# gplc invokes the linker directly, which cannot consume libtool .la files.
GNU_PROLOG_LIBS=""
for ppl_library in $extra_libraries
do
  case "$ppl_library" in
    "$gmp_build_dir/libgmp.la") ppl_library="-L$gmp_build_dir/.libs -lgmpxx -lgmp";;
    "$gmp_build_dir/libgmpxx.la") continue;;
  esac
  GNU_PROLOG_LIBS="$GNU_PROLOG_LIBS $ppl_library"
done
AC_SUBST(GNU_PROLOG_LIBS)
AC_SUBST(debug_flag)
AC_SUBST(coefficient_mnemonic)
AC_SUBST(required_instantiations)
AC_SUBST(required_instantiations_canonical_names)
AC_SUBST(required_instantiations_c_cxx_headers)
AC_SUBST(required_instantiations_c_cxx_sources)
AC_SUBST(required_instantiations_c_cxx_objects)
AC_SUBST(required_instantiations_prolog_cxx_headers)
AC_SUBST(required_instantiations_prolog_cxx_sources)
AC_SUBST(required_instantiations_prolog_cxx_objects)
AC_SUBST(required_instantiations_prolog_generated_test_sources)
AC_SUBST(required_instantiations_java_sources)
AC_SUBST(required_instantiations_java_classes)
# Generated JNI header filenames; keep distinct from the C++ source list.
AC_SUBST(required_instantiations_java_cxx_headers_sources)
AC_SUBST(required_instantiations_java_cxx_sources)
AC_SUBST(required_instantiations_java_cxx_objects)
AC_SUBST(required_instantiations_ocaml_cxx_headers)
AC_SUBST(required_instantiations_ocaml_cxx_sources)
AC_SUBST(required_instantiations_ocaml_cxx_objects)

AC_CONFIG_FILES(Makefile
                src/Makefile
                src/version.hh
                src/ppl-config.cc
                src/ppl.pc
                src/ppl_private.pc
                tests/Makefile
                tests/BD_Shape/Makefile
                tests/Box/Makefile
                tests/Concrete_Expression/Makefile
                tests/CO_Tree/Makefile
                tests/Grid/Makefile
                tests/MIP_Problem/Makefile
                tests/Octagonal_Shape/Makefile
                tests/Partially_Reduced_Product/Makefile
                tests/PIP_Problem/Makefile
                tests/Polyhedron/Makefile
                tests/Powerset/Makefile
                tests/Watchdog/Makefile
                utils/Makefile
                m4/Makefile
                demos/Makefile
                demos/ppl_lcdd/Makefile
                demos/ppl_lcdd/examples/Makefile
                demos/ppl_lpsol/Makefile
                demos/ppl_lpsol/examples/Makefile
                demos/ppl_pips/Makefile
                demos/ppl_pips/examples/Makefile
                doc/Makefile
                doc/requirements/Makefile
                doc/user.doxyconf-latex
                doc/devref.doxyconf-latex
                doc/user.doxyconf-html
                doc/devref.doxyconf-html
                doc/user-language-interface.doxyconf
                doc/devref-language-interface.doxyconf
                interfaces/Makefile
                interfaces/C/Makefile
                interfaces/C/ppl_c_version.h
                interfaces/C/ppl_c.pc
                interfaces/C/tests/Makefile
                interfaces/Java/Makefile
                interfaces/Java/jni/Makefile
                interfaces/Java/tests/Makefile
                interfaces/Java/parma_polyhedra_library/Makefile
                interfaces/OCaml/META
                interfaces/OCaml/Makefile
                interfaces/OCaml/tests/Makefile
                interfaces/Prolog/Makefile
                interfaces/Prolog/Ciao/Makefile
                interfaces/Prolog/GNU/Makefile
                interfaces/Prolog/SICStus/Makefile
                interfaces/Prolog/SWI/Makefile
                interfaces/Prolog/XSB/Makefile
                interfaces/Prolog/YAP/Makefile
                interfaces/Prolog/tests/Makefile
                )
AC_OUTPUT

if test x"$gmp_supports_exceptions" = xno
then
  AC_MSG_WARN([CANNOT PROPAGATE EXCEPTIONS BACK FROM GMP:
*** MEMORY EXHAUSTION MAY RESULT IN ABRUPT TERMINATION.
*** This is OK, if you do not plan to use the bounded memory capabilities
*** offered by the PPL.  Otherwise, if you are using GCC, Clang or Intel LLVM
*** compiler, please make sure you use a version of GMP compiled with the
*** `-fexceptions' compiler option.
*** To build such a version, you can configure GMP as follows:
*** CPPFLAGS=-fexceptions ./configure --enable-cxx --prefix=/usr/local])
fi

if test x"$PERL" = xno
then
  AC_MSG_WARN([PERL UNAVAILABLE:
***  CANNOT REBUILD SOME FILES IF SOURCES ARE CHANGED.
*** Perl could not be found on your system.  This is OK, if you only plan
*** to build the PPL without modifying the sources and without trying to
*** build a distribution out of a CVS working copy.  If this is not the case,
*** then you need to add Perl to your development environment:
*** see http://www.perl.org/ for more information.])
fi

if test x"$coefficient_kind" = xnative
then
  AC_MSG_WARN([USING NATIVE INTEGERS IS EXTREMELY DANGEROUS:
*** CONSIDER ANY RESULT YOU WILL GET FROM THE LIBRARY AS PSEUDO-RANDOM!!!
*** You have requested to use a native integral type to represent
*** coefficients.  This means that arithmetic overflows will be possible
*** and will not be detected.  The consequence of that is that nothing
*** can be said about the behavior of the library:  whatever the
*** documentation says, it does not apply to the version of the library
*** you are about to build.  Just one arithmetic overflow is enough
*** to invalidate any possible significance of the results.
*** Please, do not assume that your computation will not overflow because
*** only small coefficients are involved.  Do not do it because
*** (1) coefficients may grow very rapidly depending on the polyhedra
***     computations being performed;
*** (2) the library may do internal polyhedra computations that you
***     cannot easily anticipate;
*** (3) the library has never had, among its design goals, the one of
***     trying to keep the coefficients small.
***
*** Please, consider using a _checked_ native integral type instead.])
fi

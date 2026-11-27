dnl A function to check for the existence and usability of GMP.
dnl Copyright (C) 2001-2010 Roberto Bagnara
dnl Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
dnl
dnl This file is part of the Parma Polyhedra Library (PPL).
dnl
dnl The PPL is free software; you can redistribute it and/or modify it
dnl under the terms of the GNU Affero General Public License as published by
dnl the Free Software Foundation; version 3 of the License only.
dnl
dnl The PPL is distributed in the hope that it will be useful, but WITHOUT
dnl ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
dnl FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
dnl License for more details.
dnl
dnl You should have received a copy of the GNU Affero General Public License
dnl along with this program; if not, see <https://www.gnu.org/licenses/>.
dnl
dnl For the most up-to-date information see the Parma Polyhedra Library
dnl site: https://bugseng.com/ppl .

AC_DEFUN([AC_CHECK_GMP],
[
# GMP headers are external to PPL.  Use system-header search paths when
# both configured compilers support them, since extra_includes is shared
# by C and C++ compilations.  Keep -I for other compilers.
AC_CACHE_CHECK([whether the C and C++ compilers support -isystem],
  [ppl_cv_c_cxx_isystem],
[
  ppl_save_CPPFLAGS="$CPPFLAGS"
  AS_MKDIR_P([conftest.gmp-include])
  echo '/* System-header search path probe. */' \
    > conftest.gmp-include/ppl-gmp-system-header.h
  CPPFLAGS="$CPPFLAGS -isystem conftest.gmp-include"
  ppl_cv_c_cxx_isystem=no
  AC_LANG_PUSH([C])
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#include <ppl-gmp-system-header.h>
int main(void) { return 0; }
]])], [ppl_cv_c_cxx_isystem=yes])
  AC_LANG_POP([C])
  if test x"$ppl_cv_c_cxx_isystem" = xyes
  then
    AC_LANG_PUSH([C++])
    AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#include <ppl-gmp-system-header.h>
int main() { return 0; }
]])], [], [ppl_cv_c_cxx_isystem=no])
    AC_LANG_POP([C++])
  fi
  CPPFLAGS="$ppl_save_CPPFLAGS"
  rm -f conftest.gmp-include/ppl-gmp-system-header.h
  rmdir conftest.gmp-include
])
if test x"$ppl_cv_c_cxx_isystem" = xyes
then
  gmp_include_flag="-isystem "
else
  gmp_include_flag="-I"
fi

AC_ARG_WITH(gmp,
  AS_HELP_STRING([--with-gmp=DIR],
		 [search for libgmp/libgmpxx in DIR/include and DIR/lib]))

AC_ARG_WITH(gmp-include,
  AS_HELP_STRING([--with-gmp-include=DIR],
		 [search for libgmp/libgmpxx headers in DIR]))

AC_ARG_WITH(gmp-lib,
  AS_HELP_STRING([--with-gmp-lib=DIR],
		 [search for libgmp/libgmpxx library objects in DIR]))

if test -n "$with_gmp"
then
  gmp_include_options="${gmp_include_flag}$with_gmp/include"
  gmp_include_options_fallback="-I$with_gmp/include"
  gmp_library_paths="$with_gmp/lib"
fi

if test -n "$with_gmp_include"
then
  gmp_include_options="${gmp_include_flag}$with_gmp_include"
  gmp_include_options_fallback="-I$with_gmp_include"
fi

if test -n "$with_gmp_lib"
then
  gmp_library_paths="$with_gmp_lib"
fi

gmp_libs="-lgmpxx -lgmp"

AC_ARG_WITH(gmp-build,
  AS_HELP_STRING([--with-gmp-build=DIR],
                 [use a non-installed build of GMP in DIR]),
  gmp_build_dir=$with_gmp_build
  if test -n "$with_gmp" \
  || test -n "$with_gmp_include" || test -n "$with_gmp_lib"
  then
    AC_MSG_ERROR([cannot use --with-gmp-build and other --with-gmp* options together])
  else
    gmp_srcdir=`echo @abs_srcdir@ | $gmp_build_dir/config.status --file=-`
    gmp_include_options="${gmp_include_flag}$gmp_build_dir ${gmp_include_flag}$gmp_build_dir/tune ${gmp_include_flag}$gmp_srcdir"
    gmp_include_options_fallback="-I$gmp_build_dir -I$gmp_build_dir/tune -I$gmp_srcdir"
    gmp_libs="$gmp_build_dir/libgmp.la $gmp_build_dir/libgmpxx.la"
  fi)

# -L selects a library at link time, but does not tell the runtime loader
# where to find its SONAME.  Preserve the selected directory in both the
# configure probes and extra_libraries (also exported to native clients).
# Use Libtool's C++ compiler flags, rather than its -R option, since the
# latter is not a runtime-path option for every compiler driver.
if test -n "$gmp_library_paths"
then
  gmp_library_directory=`cd "$gmp_library_paths" 2>/dev/null && pwd` \
    || AC_MSG_ERROR([cannot access GMP library directory $gmp_library_paths])
  gmp_library_paths="$gmp_library_directory"
  gmp_runtime_options=$(
    libdir="$gmp_library_paths"
    wl="$lt_prog_compiler_wl_CXX"
    eval "printf '%s\\n' \"$hardcode_libdir_flag_spec_CXX\""
  )
  gmp_library_options="-L$gmp_library_paths${gmp_runtime_options:+ $gmp_runtime_options}"
fi

# Accepting -isystem does not make it safe for every directory.  Moving a
# standard C header directory ahead of the C++ wrappers can break their
# include_next search (for example, with --with-gmp=/usr).  Check the actual
# selected paths without caching a directory-specific result as compiler
# support.  Keep the same paths with -I if necessary; the real GMP checks
# below must still establish version, header/library and C++ compatibility.
if test x"$ppl_cv_c_cxx_isystem" = xyes \
   && test -n "$gmp_include_options"
then
  AC_MSG_CHECKING([whether the GMP include paths preserve C++ standard headers])
  ppl_gmp_save_CPPFLAGS="$CPPFLAGS"
  CPPFLAGS="$CPPFLAGS $gmp_include_options"
  AC_LANG_PUSH([C++])
  AC_COMPILE_IFELSE([AC_LANG_PROGRAM([[
#include <cstdlib>
#include <cmath>
]], [[return std::abs(0);]])],
    [AC_MSG_RESULT([yes])],
    [AC_MSG_RESULT([no, using -I])
     gmp_include_flag="-I"
     gmp_include_options="$gmp_include_options_fallback"])
  AC_LANG_POP([C++])
  CPPFLAGS="$ppl_gmp_save_CPPFLAGS"
fi

gmp_library_options="$gmp_library_options $gmp_libs"

ac_save_CPPFLAGS="$CPPFLAGS"
CPPFLAGS="$CPPFLAGS $gmp_include_options"
ac_save_LIBS="$LIBS"
LIBS="$LIBS $gmp_library_options"

# AC_USE_LIBTOOL already wraps link probes, including non-installed .la
# files.  Keep CXX unchanged so compile-only header probes also work.
AC_LANG_PUSH(C++)

AC_MSG_CHECKING([for the GMP library version 6.3.0 or above])
AC_RUN_IFELSE([AC_LANG_SOURCE([[
#include <gmp.h>
#include <climits>
#include <string>
#include <sstream>
#include <iostream>

#if __GNU_MP_VERSION < 6 || (__GNU_MP_VERSION == 6 && __GNU_MP_VERSION_MINOR < 3)
#error GMP version 6.3.0 or higher is required
#endif

#ifndef BITS_PER_MP_LIMB
#define BITS_PER_MP_LIMB GMP_LIMB_BITS
#endif

int
main() {
  std::string header_version;
  {
    std::ostringstream s(header_version);
    s << __GNU_MP_VERSION << "." << __GNU_MP_VERSION_MINOR
      << "." << __GNU_MP_VERSION_PATCHLEVEL;
    header_version = s.str();
  }

  std::string library_version = gmp_version;

  if (header_version != library_version) {
    std::cerr
      << "GMP header (gmp.h) and library (libgmp.*) version mismatch:\n"
      << "header gives " << header_version << ";\n"
      << "library gives " << library_version << "." << std::endl;
    return 1;
  }

  if (sizeof(mp_limb_t)*CHAR_BIT != BITS_PER_MP_LIMB
      || BITS_PER_MP_LIMB != mp_bits_per_limb) {
    std::cerr
      << "GMP header (gmp.h) and library (libgmp.*) bits-per-limb mismatch:\n"
      << "header gives " << BITS_PER_MP_LIMB << ";\n"
      << "library gives " << mp_bits_per_limb << ".\n"
      << "This probably means you are on a bi-arch system and\n"
      << "you are compiling with the wrong header or linking with\n"
      << "the wrong library." << std::endl;
    return 1;
  }

  mpz_t n;
  mpz_init_set_str(n, "3141592653589793238462643383279502884", 10);
  mpz_clear(n);
  return 0;
}
]])],
  AC_MSG_RESULT(yes)
  ac_cv_have_gmp=yes,
  [# Tell a program that ran and rejected GMP (exit status 1) from one
  # that could not start or crashed, e.g. on a C++ runtime mismatch.
  if test -f conftest$ac_exeext; then
    ppl_gmp_run_status=$ac_status
    if test x"$ppl_gmp_run_status" = x1; then
      ppl_gmp_failure=mismatch
      AC_MSG_RESULT([no (header/library mismatch, see config.log)])
    else
      ppl_gmp_failure=runtime
      AC_MSG_RESULT([no (test program failed with status $ppl_gmp_run_status)])
    fi
  else
    ppl_gmp_failure=build
    AC_MSG_RESULT(no)
  fi
  ac_cv_have_gmp=no],
  AC_LINK_IFELSE([AC_LANG_SOURCE([[
#include <gmp.h>

#if __GNU_MP_VERSION < 6 || (__GNU_MP_VERSION == 6 && __GNU_MP_VERSION_MINOR < 3)
#error GMP version 6.3.0 or higher is required
#endif

int
main() {
  mpz_t n;
  mpz_init_set_str(n, "3141592653589793238462643383279502884", 10);
  mpz_clear(n);
  return 0;
}
]])],
    AC_MSG_RESULT([yes (assuming compatible target library)])
    ac_cv_have_gmp=yes,
    AC_MSG_RESULT(no)
    ac_cv_have_gmp=no))

have_gmp=${ac_cv_have_gmp}

if test x"$ac_cv_have_gmp" = xyes
then

# Do not execute a program using the C++ class definition until the header
# and library agree about relocation.  The exception probe below exercises
# the C++ interface after these consistency checks.
AC_CHECK_SIZEOF(mp_limb_t, , [#include <gmp.h>])

AC_MSG_CHECKING([whether GMP headers provide integer relocation revision 2])
AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#include <gmpxx.h>
#if !defined(__GMPXX_HAVE_MPZ_RELOCATION) || __GMPXX_HAVE_MPZ_RELOCATION != 2
#error Integer relocation revision 2 is unavailable
#endif
]])], [gmp_relocation_header=yes], [gmp_relocation_header=no])
AC_MSG_RESULT([$gmp_relocation_header])

if test x"$gmp_relocation_header" = xyes
then
  AC_MSG_CHECKING([for the consuming GMP integer relocation operations])
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#include <gmpxx.h>
#include <cstddef>
#include <type_traits>
typedef mpz_class* (*scalar_type)(mpz_class*, mpz_class*) noexcept;
typedef void (*range_type)(mpz_class*, mpz_class*, std::size_t) noexcept;
typedef void (*shift_type)(mpz_class*, std::size_t, std::size_t) noexcept;
static_assert(std::is_same<decltype(&mpz_class::relocate_into),
                           scalar_type>::value, "scalar relocation signature");
static_assert(std::is_same<decltype(&mpz_class::relocate_range),
                           range_type>::value, "range relocation signature");
static_assert(std::is_same<decltype(&mpz_class::relocate_shift_right),
                           shift_type>::value, "right shift signature");
static_assert(std::is_same<decltype(&mpz_class::relocate_shift_left),
                           shift_type>::value, "left shift signature");
]])], [AC_MSG_RESULT([yes])],
    [AC_MSG_RESULT([no])
     AC_MSG_ERROR([GMP advertises integer relocation revision 2 but its API is incompatible.
See README.gmp-relocation.md for the supported patch and installation instructions.])])
else
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#include <gmpxx.h>
#if defined(__GMPXX_HAVE_MPZ_RELOCATION) && __GMPXX_HAVE_MPZ_RELOCATION != 0
#error Unsupported integer relocation revision
#endif
]])], [],
    [AC_MSG_ERROR([The selected GMP header has an unsupported integer relocation extension.
See README.gmp-relocation.md for the supported patch and installation instructions.])])
fi

# Check the selected C++ library independently of the header.  The external
# call cannot disappear during linking and is never executed by configure.
AC_MSG_CHECKING([whether libgmpxx provides integer relocation revision 2])
AC_LINK_IFELSE([AC_LANG_PROGRAM([[
#include <gmp.h>
extern "C" __GMP_DECLSPEC_XX void __gmpxx_mpz_relocation_v2(void);
]], [[__gmpxx_mpz_relocation_v2();]])],
  [gmp_relocation_library=yes], [gmp_relocation_library=no])
AC_MSG_RESULT([$gmp_relocation_library])

if test x"$gmp_relocation_library" = xno
then
  # Do not mistake the superseded experimental extension for stock GMP.
  AC_LINK_IFELSE([AC_LANG_PROGRAM([[
#include <gmp.h>
extern "C" __GMP_DECLSPEC_XX void __gmpxx_mpz_relocation_v1(void);
]], [[__gmpxx_mpz_relocation_v1();]])],
    [AC_MSG_ERROR([The selected libgmpxx has an obsolete integer relocation extension.
Use matching stock GMP, or rebuild with the patch in README.gmp-relocation.md.])],
    [])
fi

if test x"$gmp_relocation_header" != x"$gmp_relocation_library"
then
  AC_MSG_ERROR([GMP headers and libgmpxx disagree about the integer relocation extension.
Use matching stock headers and libraries, or rebuild and select patched GMP.
See README.gmp-relocation.md for installation instructions.])
fi

# Inline arithmetic wrappers can link through GMP's C interface even when
# libgmpxx uses an incompatible C++ standard library.  Require its external
# stream operators too.  Link only, so this also checks cross-compilation.
AC_MSG_CHECKING([whether the GMP C++ interface is link-compatible])
AC_LINK_IFELSE([AC_LANG_SOURCE([[
#include <gmpxx.h>
#include <sstream>

int
main() {
  mpz_class integer;
  mpq_class rational;
  std::istringstream input("17 5/7");
  input >> integer >> rational;
  std::ostringstream output;
  output << integer << ' ' << rational;
  return input && output.str() == "17 5/7" ? 0 : 1;
}
]])],
  [AC_MSG_RESULT(yes)],
  [AC_MSG_RESULT(no)
   AC_MSG_ERROR([Cannot link GMP C++ stream operations with the selected C++ compiler.
The selected libgmpxx may lack C++ support or use an incompatible C++
standard library ABI (for example, libc++ versus libstdc++).
Use a compatible compiler, or rebuild GMP with --enable-cxx and the selected
C++ compiler. Check --with-gmp, --with-gmp-include and --with-gmp-lib.
See config.log for the linker error.])])

if test x"$gmp_relocation_header" = xyes
then
  gmp_relocation=2
else
  gmp_relocation=0
  if test x"$coefficient_kind" = xunbounded
  then
    AC_MSG_WARN([GMP lacks the optional integer-relocation extension.
PPL will use its existing coefficient relocation.  Its C++ object-lifetime
assumptions pose a potential portability risk, including undefined behavior.
No incorrect behavior attributable to these transfers has been reproduced.
See README.gmp-relocation.md for the patch and installation instructions.])
  fi
fi
AC_DEFINE_UNQUOTED(PPL_GMPXX_MPZ_RELOCATION, $gmp_relocation,
  [GMP integer relocation extension revision used to build PPL; 0 if absent.])

AC_MSG_CHECKING([whether GMP has been compiled with support for exceptions])
AC_RUN_IFELSE([AC_LANG_SOURCE([[
#include <gmpxx.h>
#include <new>
#include <cstddef>

static void*
x_malloc(size_t) {
  throw std::bad_alloc();
}

static void*
x_realloc(void*, size_t, size_t) {
  throw std::bad_alloc();
}

static void
x_free(void*, size_t) {
}

int main() {
  mp_set_memory_functions(x_malloc, x_realloc, x_free);
  try {
    mpz_class n("3141592653589793238462643383279502884");
  }
  catch (std::bad_alloc&) {
    return 0;
  }
  return 1;
}
]])],
  AC_MSG_RESULT(yes)
  ac_cv_gmp_supports_exceptions=yes,
  AC_MSG_RESULT(no)
  ac_cv_gmp_supports_exceptions=no,
  AC_MSG_RESULT([assuming yes])
  ac_cv_gmp_supports_exceptions=yes)

gmp_supports_exceptions=${ac_cv_gmp_supports_exceptions}
if test x"$gmp_supports_exceptions" = xyes
then
  value=1
else
  value=0
fi
AC_DEFINE_UNQUOTED(PPL_GMP_SUPPORTS_EXCEPTIONS, $value,
  [Not zero if GMP has been compiled with support for exceptions.])

fi

AC_LANG_POP(C++)
LIBS="$ac_save_LIBS"
CPPFLAGS="$ac_save_CPPFLAGS"

])

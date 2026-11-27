dnl Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
dnl This file is part of the Parma Polyhedra Library (PPL).
dnl Distributed under the GNU Affero General Public License, version 3 only.

dnl Add the installed Intel LLVM runtime directory to native Linux links.
AC_DEFUN([PPL_CONFIGURE_INTEL_RUNTIME], [
AS_CASE([$host_os], [linux*], [
  AS_IF([test "$cross_compiling" = no], [
    ppl_icpx=no
    AS_IF([test x"$CLANGXX" = xyes], [
      AC_LANG_PUSH([C++])
      AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#ifndef __INTEL_LLVM_COMPILER
# error This is not the Intel LLVM compiler.
#endif
      ]])], [ppl_icpx=yes])
      AC_LANG_POP([C++])
    ])

    # Shared libraries need their own runtime path. In particular, the GMP
    # regression clears the environment before loading an Intel-built DSO.
    for ppl_intel_lang in C++ C; do
      AS_CASE([$ppl_intel_lang], [C++], [
        test "$ppl_icpx" = yes || continue
        ppl_intel_driver=$CXX
        ppl_intel_flags=$CXXFLAGS
      ], [
        test x"$ICX" = xyes || continue
        ppl_intel_driver=$CC
        ppl_intel_flags=$CFLAGS
      ])
      AC_MSG_CHECKING([for the Intel LLVM $ppl_intel_lang runtime directory])
      ppl_intel_svml=$(eval "$ppl_intel_driver $ppl_intel_flags $CPPFLAGS -print-file-name=libsvml.so" \
                       2>&AS_MESSAGE_LOG_FD) || ppl_intel_svml=
      ppl_intel_dir=
      AS_CASE([$ppl_intel_svml], [*/*], [
        AS_IF([test -r "$ppl_intel_svml"], [
          ppl_intel_dir=$(CDPATH= cd "$(dirname "$ppl_intel_svml")" && pwd -P)
        ])
      ])
      AS_CASE([$ppl_intel_dir], [''|*[[!a-zA-Z0-9_./+-]]*], [
        AC_MSG_RESULT([unavailable])
        AC_MSG_WARN([cannot infer an Intel LLVM $ppl_intel_lang runtime path; set LDFLAGS or configure the system loader])
      ], [
        AC_MSG_RESULT([$ppl_intel_dir])
        ppl_intel_rpath=-Wl,-rpath,$ppl_intel_dir
        AS_CASE([" $LDFLAGS "], [*" $ppl_intel_rpath "*], [],
          [LDFLAGS="${LDFLAGS:+$LDFLAGS }$ppl_intel_rpath"])
      ])
    done
  ])
])
])


dnl Libraries needed when a C driver links the C or OCaml interface. Use the
dnl configured C++ ABI, not the host OS name; no target execution is needed.
AC_DEFUN([PPL_CHECK_CXX_RUNTIME_LIBS], [
AC_ARG_VAR([PPL_CXX_LIBS], [C++ runtime libraries for static C consumers])
AS_IF([test x"$build_c_interface" = xyes || test x"$build_ocaml_interface" = xyes], [
  AC_MSG_CHECKING([for C++ runtime libraries usable by the C linker])
  AC_LANG_PUSH([C++])
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#include <iostream>
#include <stdexcept>
#include <string>
extern "C" int ppl_cxx_runtime_probe(int n) {
  try {
    if (n < 0) throw std::runtime_error("negative size");
    std::string s(static_cast<unsigned>(n), 'x');
    std::cout << s;
    return static_cast<int>(s.size());
  }
  catch (const std::exception&) { return -1; }
}
  ]])], [mv conftest.$ac_objext ppl-cxx-runtime.$ac_objext],
  [AC_MSG_ERROR([cannot compile the C++ runtime link probe])])
  AC_LANG_POP([C++])
  ppl_save_LIBS=$LIBS
  ppl_cxx_runtime_found=no
  AC_LANG_PUSH([C])
  for ppl_cxx_candidate in "$PPL_CXX_LIBS" "$postdeps_CXX" '-lc++' '-lstdc++' '-lC'; do
    LIBS="ppl-cxx-runtime.$ac_objext $ppl_cxx_candidate $ppl_save_LIBS"
    AC_LINK_IFELSE([AC_LANG_PROGRAM(
      [[extern int ppl_cxx_runtime_probe(int);]],
      [[return ppl_cxx_runtime_probe(1);]])],
      [PPL_CXX_LIBS=$ppl_cxx_candidate; ppl_cxx_runtime_found=yes; break])
    AS_IF([test x"$ac_env_PPL_CXX_LIBS_set" = xset], [break])
  done
  AC_LANG_POP([C])
  LIBS=$ppl_save_LIBS
  rm -f ppl-cxx-runtime.$ac_objext
  AS_IF([test x"$ppl_cxx_runtime_found" != xyes],
    [AC_MSG_ERROR([cannot link C++ objects with the C linker; set PPL_CXX_LIBS])])
  AC_MSG_RESULT([${PPL_CXX_LIBS:-none}])
])
AC_SUBST([PPL_CXX_LIBS])
])


dnl A link or resource-limit check cannot establish register preservation.
dnl Test the selected C++ compiler/runtime without changing its flags.
AC_DEFUN([PPL_CHECK_CXX_VECTOR_UNWIND], [
AC_REQUIRE([AC_PROG_CXX])
AC_LANG_PUSH([C++])
AC_CACHE_CHECK([whether C++ exceptions preserve nonvolatile vector registers],
  [ppl_cv_cxx_vector_unwind], [
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#if !defined(__powerpc64__) || !defined(__ELF__) \
    || !defined(_CALL_ELF) || _CALL_ELF != 2
# error "not a PowerPC64 ELFv2 target"
#endif
int main() { return 0; }
  ]])], [
    AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#if !defined(__ALTIVEC__) || (!defined(__GNUC__) && !defined(__clang__))
# error "selected compiler flags cannot compile the vector witness"
#endif
int main() { return 0; }
    ]])], [
    AC_RUN_IFELSE([AC_LANG_SOURCE([[
/* Check callee-saved vector registers across native C++ exception unwinding.
   Copyright (C) 2001-2010 Roberto Bagnara
   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)

This file is part of the Parma Polyhedra Library (PPL).

The PPL is free software; you can redistribute it and/or modify it
under the terms of the GNU Affero General Public License as published by
the Free Software Foundation; version 3 of the License only.

The PPL is distributed in the hope that it will be useful, but WITHOUT
ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public
License for more details.

You should have received a copy of the GNU Affero General Public License
along with this program; if not, see <https://www.gnu.org/licenses/>.

For the most up-to-date information see the Parma Polyhedra Library
site: https://bugseng.com/ppl . */


// Keep this witness independent of PPL objects and replacement allocators.
extern "C" int puts(const char*);

#if defined(__powerpc64__) && defined(__ELF__) && defined(__ALTIVEC__) \
    && defined(_CALL_ELF) && _CALL_ELF == 2 \
    && (defined(__GNUC__) || defined(__clang__))
namespace {
using Quad = unsigned int __attribute__((vector_size(16)));

// The clobber makes the compiler save the caller's register and emit its
// unwind rule. Ordinary return and exception unwinding must both restore it.
#define DEFINE_REGISTER_CHECK(n)                                           \
  __attribute__((noinline)) void damage_##n(bool throwing) {                \
    __asm__ volatile("vspltisw " #n ",-1" ::: "v" #n);                     \
    if (throwing) {                                                        \
      throw n;                                                             \
    }                                                                      \
  }                                                                        \
  __attribute__((noinline)) bool check_##n(bool throwing) {                 \
    register Quad value __asm__("v" #n) = {17U, 29U, 43U, 71U};             \
    __asm__ volatile("" : "+v"(value));                                    \
    bool caught = false;                                                   \
    try {                                                                  \
      damage_##n(throwing);                                                 \
    } catch (int number) {                                                 \
      caught = number == n;                                                \
    } catch (...) {                                                        \
      return false;                                                        \
    }                                                                      \
    __asm__ volatile("" : "+v"(value));                                    \
    return caught == throwing && value[0] == 17U && value[1] == 29U          \
      && value[2] == 43U && value[3] == 71U;                                \
  }

DEFINE_REGISTER_CHECK(20)
DEFINE_REGISTER_CHECK(21)
DEFINE_REGISTER_CHECK(22)
DEFINE_REGISTER_CHECK(23)
DEFINE_REGISTER_CHECK(24)
DEFINE_REGISTER_CHECK(25)
DEFINE_REGISTER_CHECK(26)
DEFINE_REGISTER_CHECK(27)
DEFINE_REGISTER_CHECK(28)
DEFINE_REGISTER_CHECK(29)
DEFINE_REGISTER_CHECK(30)
DEFINE_REGISTER_CHECK(31)
#undef DEFINE_REGISTER_CHECK
} // namespace
#endif

int
main() {
#if defined(__powerpc64__) && defined(__ELF__) && defined(__ALTIVEC__) \
    && defined(_CALL_ELF) && _CALL_ELF == 2 \
    && (defined(__GNUC__) || defined(__clang__))
  bool passed = true;
#define CHECK_REGISTER(n)                                                 \
  if (!check_##n(false)) {                                                 \
    puts("v" #n ": ordinary-return control failed");                       \
    passed = false;                                                       \
  }                                                                       \
  if (!check_##n(true)) {                                                  \
    puts("v" #n ": exception register restoration failed");                \
    passed = false;                                                       \
  }
  CHECK_REGISTER(20)
  CHECK_REGISTER(21)
  CHECK_REGISTER(22)
  CHECK_REGISTER(23)
  CHECK_REGISTER(24)
  CHECK_REGISTER(25)
  CHECK_REGISTER(26)
  CHECK_REGISTER(27)
  CHECK_REGISTER(28)
  CHECK_REGISTER(29)
  CHECK_REGISTER(30)
  CHECK_REGISTER(31)
#undef CHECK_REGISTER
  return passed ? 0 : 1;
#else
  puts("SKIP: this witness requires PowerPC64 ELFv2 with AltiVec");
  return 77;
#endif
}

    ]])], [ppl_cv_cxx_vector_unwind=yes],
      [ppl_cv_cxx_vector_unwind=no],
      [ppl_cv_cxx_vector_unwind=unknown])
    ], [ppl_cv_cxx_vector_unwind=unknown])
  ], [ppl_cv_cxx_vector_unwind=not-needed])
])
AC_LANG_POP([C++])
AS_CASE([$ppl_cv_cxx_vector_unwind],
  [yes|not-needed], [],
  [no], [AC_MSG_WARN([C++ exception vector-register preservation is unavailable; dependent exception-path tests will be skipped. See README.configure.md.])],
  [unknown], [AC_MSG_WARN([cannot verify C++ exception vector-register preservation with the selected target/compiler; dependent exception-path tests will be skipped. See README.configure.md.])],
  [AC_MSG_ERROR([invalid ppl_cv_cxx_vector_unwind value: $ppl_cv_cxx_vector_unwind])])
PPL_CXX_VECTOR_UNWIND_RESULT=$ppl_cv_cxx_vector_unwind
AC_SUBST([PPL_CXX_VECTOR_UNWIND_RESULT])
AM_CONDITIONAL([CXX_VECTOR_UNWINDING_WORKS],
  [test "x$ppl_cv_cxx_vector_unwind" = xyes \
    || test "x$ppl_cv_cxx_vector_unwind" = xnot-needed])
])

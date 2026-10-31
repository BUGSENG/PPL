dnl Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
dnl This file is part of the Parma Polyhedra Library (PPL).
dnl Distributed under the GNU Affero General Public License, version 3 only.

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

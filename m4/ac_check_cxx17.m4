dnl Require an explicitly selected C++17 language mode.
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
dnl site: http://bugseng.com/products/ppl/ .

AC_DEFUN([PPL_REQUIRE_CXX17],
[
AC_LANG_PUSH(C++)
AC_MSG_CHECKING([for an option that selects C++17])
ppl_cxx17_save_CXXFLAGS="$CXXFLAGS"
ppl_cxx17_works=no
for ppl_cxx17_flag in -std=c++17 -std=gnu++17 -std=c++1z -std=gnu++1z -qlanglvl=extended1z
do
  # Keep the selected standard after user-supplied language options.
  CXXFLAGS="$ppl_cxx17_save_CXXFLAGS $ppl_cxx17_flag"
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#if __cplusplus != 201703L
#error C++17 language mode is required
#endif

template <typename... T>
constexpr int ppl_cxx17_sum(T... args) {
  return (0 + ... + args);
}

struct ppl_cxx17_pair {
  int first;
  int second;
};

int main() {
  auto [first, second] = ppl_cxx17_pair{1, 2};
  if constexpr (ppl_cxx17_sum(1, 2) == 3)
    return first + second - 3;
  return 1;
}
]])], [ppl_cxx17_works=yes; break])
done
if test x"$ppl_cxx17_works" != xyes
then
  CXXFLAGS="$ppl_cxx17_save_CXXFLAGS"
  AC_MSG_RESULT([no])
  AC_MSG_ERROR([a compiler supporting C++17 is required; cannot select C++17 with the supplied CXX, CXXFLAGS and CPPFLAGS (see config.log)])
fi
AC_MSG_RESULT([$ppl_cxx17_flag])

# Keep the existing public feature macro for clients of ppl-config.h.
AC_DEFINE([HAVE_CXX11], [],
          [Defined if the C++ compiler supports C++11 features.])
AC_LANG_POP(C++)
])

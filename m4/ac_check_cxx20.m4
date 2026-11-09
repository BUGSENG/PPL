dnl Require an explicitly selected C++20 language mode.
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

AC_DEFUN([PPL_REQUIRE_CXX20],
[
AC_LANG_PUSH(C++)
AC_MSG_CHECKING([for an option that selects C++20])
ppl_cxx20_save_CXXFLAGS="$CXXFLAGS"
ppl_cxx20_works=no
for ppl_cxx20_flag in -std=c++20 -std=gnu++20 -std=c++2a -std=gnu++2a
do
  # Keep the selected standard after user-supplied language options.
  CXXFLAGS="$ppl_cxx20_save_CXXFLAGS $ppl_cxx20_flag"
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#include <array>
#include <ranges>

#if __cplusplus != 202002L
#error C++20 language mode is required
#endif

template <typename T>
concept ppl_cxx20_addable = requires(T value) { value + value; };

consteval int ppl_cxx20_sum(int first, int second) {
  return first + second;
}

static_assert(ppl_cxx20_addable<int>);
static_assert(ppl_cxx20_sum(1, 2) == 3);

consteval bool ppl_cxx20_ranges_work() {
  std::array<int, 3> values{1, 2, 3};
  const auto tail = std::ranges::subrange(values.begin() + 1, values.end());
  int sum = 0;
  for (int value : tail) {
    sum += value;
  }
  return tail.size() == 2 && sum == 5;
}

static_assert(ppl_cxx20_ranges_work());

int main() {
  return ppl_cxx20_sum(1, 2) - 3;
}
]])], [ppl_cxx20_works=yes; break])
done
if test x"$ppl_cxx20_works" != xyes
then
  CXXFLAGS="$ppl_cxx20_save_CXXFLAGS"
  AC_MSG_RESULT([no])
  AC_MSG_ERROR([a compiler and standard library supporting C++20 are required; cannot select a usable C++20 configuration with the supplied CXX, CXXFLAGS and CPPFLAGS (see config.log)])
fi
AC_MSG_RESULT([$ppl_cxx20_flag])

# Keep the existing public feature macro for clients of ppl-config.h.
AC_DEFINE([HAVE_CXX11], [],
          [Defined if the C++ compiler supports C++11 features.])
AC_LANG_POP(C++)
])

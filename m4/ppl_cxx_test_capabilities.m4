dnl Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
dnl This file is part of the Parma Polyhedra Library (PPL).
dnl Distributed under the GNU Affero General Public License, version 3 only.

dnl Replacement new in an executable need not intercept a shared library.
dnl Use the selected Libtool C++ link mode, not the host OS name.
AC_DEFUN([PPL_CHECK_CXX_NEW_INTERPOSITION], [
AC_REQUIRE([AC_PROG_CXX])
AC_REQUIRE([AC_PROG_GREP])
AC_REQUIRE([LT_OUTPUT])
AC_CACHE_CHECK([whether executable allocation replacements intercept shared C++ code],
  [ppl_cv_cxx_new_interposition], [
  AS_IF([test "x$enable_shared" != xyes],
    [ppl_cv_cxx_new_interposition=not-needed], [
    AS_IF([test "x$cross_compiling" = xyes],
      [ppl_cv_cxx_new_interposition=unknown], [
      ppl_new_dir=conftest-ppl-new-$$
      ppl_new_libtool="$ac_pwd/libtool"
      AS_MKDIR_P(["$ppl_new_dir"])
      cat >"$ppl_new_dir/module.cc" <<'_PPL_NEW_EOF'
#include <cstddef>
#include <new>
extern "C" void* ppl_new_module_allocate(std::size_t size) {
  void* (*volatile allocate)(std::size_t) = &::operator new;
  return allocate(size);
}
extern "C" void ppl_new_module_release(void* p) {
  void (*volatile release)(void*) = &::operator delete;
  release(p);
}
_PPL_NEW_EOF
      cat >"$ppl_new_dir/main.cc" <<'_PPL_NEW_EOF'
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <new>
static volatile bool observing = false;
static volatile bool fail_next = false;
static volatile unsigned allocations = 0;
static volatile unsigned releases = 0;
void* operator new(std::size_t size) {
  if (observing) {
    allocations = allocations + 1;
    if (fail_next) {
      fail_next = false;
      throw std::bad_alloc();
    }
  }
  void* p = std::malloc(size ? size : 1);
  if (!p) throw std::bad_alloc();
  return p;
}
void operator delete(void* p) noexcept {
  if (observing && p) releases = releases + 1;
  std::free(p);
}
void operator delete(void* p, std::size_t) noexcept { ::operator delete(p); }
extern "C" void* ppl_new_module_allocate(std::size_t);
extern "C" void ppl_new_module_release(void*);
int main() {
  // Positive control: the executable's own replacement must be visible.
  void* (*volatile local_allocate)(std::size_t) = &::operator new;
  void (*volatile local_release)(void*) = &::operator delete;
  observing = true;
  void* local = local_allocate(32);
  local_release(local);
  observing = false;
  if (allocations != 1 || releases != 1) {
    std::puts("PPL_NEW_INTERPOSITION=unknown");
    return 77;
  }
  allocations = 0;
  releases = 0;
  observing = true;
  void* shared = ppl_new_module_allocate(32);
  ppl_new_module_release(shared);
  observing = false;
  if (allocations != 1 || releases != 1) {
    std::puts("PPL_NEW_INTERPOSITION=no");
    return 1;
  }
  allocations = 0;
  releases = 0;
  bool caught = false;
  void* escaped = nullptr;
  observing = true;
  fail_next = true;
  try { escaped = ppl_new_module_allocate(32); }
  catch (const std::bad_alloc&) { caught = true; }
  catch (...) {
    observing = false;
    fail_next = false;
    std::puts("PPL_NEW_INTERPOSITION=unknown");
    return 77;
  }
  observing = false;
  fail_next = false;
  if (escaped) ppl_new_module_release(escaped);
  if (!caught || escaped || allocations != 1 || releases != 0) {
    std::puts("PPL_NEW_INTERPOSITION=no");
    return 1;
  }
  std::puts("PPL_NEW_INTERPOSITION=yes");
  return 0;
}
_PPL_NEW_EOF
      ppl_cv_cxx_new_interposition=unknown
      AS_IF([(
        cd "$ppl_new_dir" &&
        "$SHELL" "$ppl_new_libtool" --quiet --tag=CXX --mode=compile \
          $CXX $CPPFLAGS $CXXFLAGS -c module.cc -o module.lo &&
        "$SHELL" "$ppl_new_libtool" --quiet --tag=CXX --mode=link \
          $CXX $CXXFLAGS $LDFLAGS -no-undefined -avoid-version \
          -rpath "$ac_pwd/$ppl_new_dir" -o libppl_new_probe.la module.lo $LIBS &&
        "$SHELL" "$ppl_new_libtool" --quiet --tag=CXX --mode=link \
          $CXX $CPPFLAGS $CXXFLAGS $LDFLAGS -o new-probe \
          main.cc libppl_new_probe.la $LIBS
      ) >&AS_MESSAGE_LOG_FD 2>&1], [
        (
          cd "$ppl_new_dir" &&
          "$SHELL" "$ppl_new_libtool" --quiet --mode=execute ./new-probe
        ) >"$ppl_new_dir/result" 2>&AS_MESSAGE_LOG_FD
        ppl_new_status=$?
        cat "$ppl_new_dir/result" >&AS_MESSAGE_LOG_FD
        AS_IF([test "$ppl_new_status" = 0 &&
               $GREP '^PPL_NEW_INTERPOSITION=yes$' "$ppl_new_dir/result" >/dev/null],
          [ppl_cv_cxx_new_interposition=yes], [
          AS_IF([test "$ppl_new_status" = 1 &&
                 $GREP '^PPL_NEW_INTERPOSITION=no$' "$ppl_new_dir/result" >/dev/null],
            [ppl_cv_cxx_new_interposition=no])
        ])
      ])
      rm -rf "$ppl_new_dir"
    ])
  ])
])
AS_CASE([$ppl_cv_cxx_new_interposition],
  [yes|not-needed], [],
  [no|unknown], [AC_MSG_WARN([shared allocation interception is unavailable; dependent test fixtures will report SKIP. See README.configure.md.])],
  [AC_MSG_ERROR([invalid ppl_cv_cxx_new_interposition value: $ppl_cv_cxx_new_interposition])])
PPL_CXX_NEW_INTERPOSITION_RESULT=$ppl_cv_cxx_new_interposition
AC_SUBST([PPL_CXX_NEW_INTERPOSITION_RESULT])
])


dnl Opt-in diagnostic artifacts, never a replacement for an original failure.
AC_DEFUN([PPL_CHECK_BD_COMPILE_EVIDENCE], [
AC_ARG_ENABLE([portability-compile-evidence],
  [AS_HELP_STRING([--enable-portability-compile-evidence],
    [retain BD_Shape frequency1 compiler intermediates for diagnosis])],
  [], [enable_portability_compile_evidence=no])
AS_CASE([$enable_portability_compile_evidence], [yes|no], [],
  [AC_MSG_ERROR([--enable-portability-compile-evidence accepts yes or no])])
AS_IF([test "x$enable_portability_compile_evidence" = xyes], [
  AC_MSG_CHECKING([whether C++ compilation can save preprocessed evidence])
  ppl_evidence_save_CXXFLAGS=$CXXFLAGS
  CXXFLAGS="-save-temps=obj $CXXFLAGS"
  AC_LANG_PUSH([C++])
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#include <string>
int main() { std::string value("abcd"); value.erase(1, 2); return value.size() != 2; }
  ]])], [AS_IF([test -s conftest.ii], [ppl_evidence_works=yes], [ppl_evidence_works=no])],
       [ppl_evidence_works=no])
  AC_LANG_POP([C++])
  CXXFLAGS=$ppl_evidence_save_CXXFLAGS
  AC_MSG_RESULT([$ppl_evidence_works])
  AS_IF([test "x$ppl_evidence_works" != xyes],
    [AC_MSG_ERROR([the selected compiler cannot retain requested -save-temps=obj evidence])])
])
PPL_BD_COMPILE_EVIDENCE=$enable_portability_compile_evidence
AC_SUBST([PPL_BD_COMPILE_EVIDENCE])
AM_CONDITIONAL([BD_COMPILE_EVIDENCE],
  [test "x$enable_portability_compile_evidence" = xyes])
])

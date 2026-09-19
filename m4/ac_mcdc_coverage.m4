dnl Check LLVM source-based branch and MC/DC coverage end to end.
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

dnl _PPL_CHECK_MCDC_COVERAGE_LANGUAGE(LANGUAGE)
AC_DEFUN([_PPL_CHECK_MCDC_COVERAGE_LANGUAGE],
[
AC_LANG_PUSH([$1])
AC_MSG_CHECKING([whether $1 compilation, execution, and LLVM tools provide branch and MC/DC coverage])
ppl_mcdc_works=no
ppl_mcdc_probe_dir="$ac_pwd/conftest.mcdc.$$"
if (umask 077 && mkdir "$ppl_mcdc_probe_dir")
then
  # This fixture does not use configure's definitions.  Write it without
  # confdefs.h, whose unused macros can trigger user-supplied -Werror flags.
  cat > conftest.$ac_ext <<'_PPL_MCDC_SOURCE'
static int
ppl_mcdc_decision(int a, int b) {
  return a && b;
}

int
main(void) {
  volatile int a = 0;
  volatile int b = 1;
  int result = ppl_mcdc_decision(a, b);
  a = 1;
  b = 0;
  result += ppl_mcdc_decision(a, b);
  b = 1;
  result += ppl_mcdc_decision(a, b);
  return result != 1;
}
_PPL_MCDC_SOURCE
  AC_LINK_IFELSE([],
    [
      if (
        LC_ALL=C
        LLVM_PROFILE_FILE="$ppl_mcdc_probe_dir/profile.profraw"
        export LC_ALL LLVM_PROFILE_FILE
        AS_ECHO(["running ./conftest$ac_exeext with LLVM_PROFILE_FILE=$LLVM_PROFILE_FILE"])
        ./conftest$ac_exeext \
          && "$LLVM_PROFDATA" merge -sparse "$LLVM_PROFILE_FILE" \
               -o "$ppl_mcdc_probe_dir/profile.profdata" \
          && "$LLVM_COV" report "./conftest$ac_exeext" \
               -instr-profile="$ppl_mcdc_probe_dir/profile.profdata" \
               -show-branch-summary -show-mcdc-summary \
               > "$ppl_mcdc_probe_dir/report"
      ) >&AS_MESSAGE_LOG_FD 2>&1
      then
        cat "$ppl_mcdc_probe_dir/report" >&AS_MESSAGE_LOG_FD
        # The last six columns are branch and MC/DC totals, uncovered
        # counts, and percentages.  Require the two-condition decision
        # to be present and fully covered, not just accepted options.
        if LC_ALL=C "$AWK" '
          /MC\/DC Conditions/ { mcdc_columns = 1 }
          $[]1 == "TOTAL" && NF >= 7 {
            if ($(NF - 5) == 4 && $(NF - 4) == 0 \
                && $(NF - 3) == "100.00%" && $(NF - 2) == 2 \
                && $(NF - 1) == 0 && $NF == "100.00%")
              covered = 1
          }
          END { exit !(mcdc_columns && covered) }
        ' "$ppl_mcdc_probe_dir/report" >&AS_MESSAGE_LOG_FD 2>&1
        then
          ppl_mcdc_works=yes
        fi
      fi
    ])
  rm -rf "$ppl_mcdc_probe_dir"
else
  AC_MSG_ERROR([cannot create the MC/DC coverage probe directory])
fi
AC_MSG_RESULT([$ppl_mcdc_works])
if test x"$ppl_mcdc_works" != xyes
then
  AC_MSG_ERROR([$1 branch and MC/DC coverage failed; select a compiler and compatible LLVM_COV and LLVM_PROFDATA tools, and check config.log])
fi
AC_LANG_POP([$1])
])

AC_DEFUN([PPL_CHECK_MCDC_COVERAGE],
[
AC_REQUIRE([AC_PROG_AWK])
AC_ARG_VAR([LLVM_COV], [llvm-cov compatible with the MC/DC compilers])
AC_ARG_VAR([LLVM_PROFDATA], [llvm-profdata compatible with the MC/DC compilers])
if test x"$enable_mcdc_coverage" = xyes
then
  AC_PATH_PROG([LLVM_COV], [llvm-cov], [no])
  AC_PATH_PROG([LLVM_PROFDATA], [llvm-profdata], [no])
  if test x"$LLVM_COV" = xno || test x"$LLVM_PROFDATA" = xno
  then
    AC_MSG_ERROR([--enable-mcdc-coverage requires LLVM_COV and LLVM_PROFDATA])
  fi

  # Keep user-supplied options last, so an option disabling coverage is
  # detected by the checks instead of being silently overridden.
  ppl_mcdc_flags="-fprofile-instr-generate -fcoverage-mapping -fcoverage-mcdc"
  CFLAGS="$ppl_mcdc_flags $CFLAGS"
  CXXFLAGS="$ppl_mcdc_flags $CXXFLAGS"
  _PPL_CHECK_MCDC_COVERAGE_LANGUAGE([C])
  _PPL_CHECK_MCDC_COVERAGE_LANGUAGE([C++])
fi
])

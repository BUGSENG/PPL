dnl Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
dnl Distributed under the GNU Affero General Public License, version 3 only.

dnl Save caller flags before PPL adds language, optimization and warning flags.
AC_DEFUN([PPL_SAVE_DISTCHECK_FLAGS],
[
ppl_distcheck_CFLAGS=$CFLAGS
ppl_distcheck_CXXFLAGS=$CXXFLAGS
ppl_distcheck_CPPFLAGS=$CPPFLAGS
ppl_distcheck_LDFLAGS=$LDFLAGS
ppl_distcheck_LIBS=$LIBS
])

dnl The archive's nested configure runs in another directory and does not
dnl otherwise inherit the compiler or dependency selections of this build.
AC_DEFUN([PPL_CONFIGURE_DISTCHECK],
[
AC_REQUIRE([AC_PROG_SED])
ppl_distcheck_configure_flags=
ppl_distcheck_add_arg () {
  ppl_distcheck_arg=$(printf '%s\n' "$[]1" | $SED "s/'/'\\\\''/g")
  ppl_distcheck_configure_flags="$ppl_distcheck_configure_flags '$ppl_distcheck_arg'"
}
for ppl_distcheck_compiler in CC CXX; do
  eval "ppl_distcheck_value=\${$ppl_distcheck_compiler}"
  case "$ppl_distcheck_value" in
    ./* | ../*) ppl_distcheck_value="$ac_pwd/$ppl_distcheck_value" ;;
  esac
  ppl_distcheck_add_arg "$ppl_distcheck_compiler=$ppl_distcheck_value"
done
for ppl_distcheck_flag in CFLAGS CXXFLAGS CPPFLAGS LDFLAGS LIBS; do
  eval "ppl_distcheck_value=\${ppl_distcheck_$ppl_distcheck_flag}"
  ppl_distcheck_add_arg "$ppl_distcheck_flag=$ppl_distcheck_value"
done
m4_foreach_w([ppl_dependency_option], [gmp gmp_include gmp_lib gmp_build glpk],
[
AS_VAR_SET_IF([with_]ppl_dependency_option,
  [AS_VAR_COPY([ppl_distcheck_value], [with_]ppl_dependency_option)
   case "$ppl_distcheck_value" in
     /* | ?:[[\\/]]* | yes | no | '') ;;
     *) ppl_distcheck_value="$ac_pwd/$ppl_distcheck_value" ;;
   esac
   ppl_distcheck_add_arg "--with-[]m4_translit(ppl_dependency_option, [_], [-])=$ppl_distcheck_value"])
])
# Dollar escaping is shared by make implementations; hash-comment escaping
# is not. Construct each literal hash in the shell after make has parsed the
# assignment, so caller backslashes are never doubled or eaten by make.
ppl_distcheck_configure_flags=$(printf '%s\n' "$ppl_distcheck_configure_flags" \
  | $SED 's/\$/$$/g')
ppl_distcheck_hash_quote="'\"\$\$(printf '\\043')\"'"
ppl_distcheck_make_flags=
while :; do
  case $ppl_distcheck_configure_flags in
    *'#'*)
      ppl_distcheck_make_flags=$ppl_distcheck_make_flags${ppl_distcheck_configure_flags%%#*}$ppl_distcheck_hash_quote
      ppl_distcheck_configure_flags=${ppl_distcheck_configure_flags#*#}
      ;;
    *)
      ppl_distcheck_make_flags=$ppl_distcheck_make_flags$ppl_distcheck_configure_flags
      break
      ;;
  esac
done
ppl_distcheck_configure_flags=$ppl_distcheck_make_flags
AC_SUBST([ppl_distcheck_configure_flags])
])

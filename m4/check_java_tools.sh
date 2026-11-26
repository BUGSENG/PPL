#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
# Honor the matchers selected by configure, including in child fixtures.
: "${GREP:=grep}"
export GREP

set -eu
command -v autoconf >/dev/null 2>&1 || exit 77
test "$JAVA" != no && test "$JAVAC" != no || exit 77
source_directory=$(cd "$srcdir" && pwd)
work=java-tools-$$
mkdir "$work"
ppl_phase=setup
ppl_report_failure() {
  echo "Java-tool fixture failed in phase: $ppl_phase" >&2
  printf 'selected JAVA=%s\nselected JAVAC=%s\n' "$JAVA" "$JAVAC" >&2
  for ppl_log in "$work/autoconf.log" "$work"/*/configure.log \
      "$work"/*/config.log "$work"/*/tools.log "$work"/*/result; do
    test -f "$ppl_log" || continue
    printf '\n--- %s ---\n' "$ppl_log" >&2
    tail -c 65536 "$ppl_log" >&2
  done
}
ppl_cleanup() {
  ppl_status=$?
  trap - 0
  if test "$ppl_status" -ne 0; then
    if test "${PPL_JAVA_TOOL_OUTER_GUARD:-no}" = yes; then
      # The outer guard snapshots these files after terminating its process
      # group, then removes its entire private tree. Do not race that snapshot.
      echo "Java-tool fixture failed in phase: $ppl_phase" >&2
      exit "$ppl_status"
    fi
    ppl_report_failure
  fi
  rm -rf "$work"
  exit "$ppl_status"
}
trap ppl_cleanup 0
trap 'exit 1' 1 2 3 15
work=$(cd "$work" && pwd)
# The selected tools may be bare names or explicit paths.  Keep their
# original search path before installing the logging wrappers below.
REAL_JAVA=$JAVA REAL_JAVAC=$JAVAC
ppl_original_path=$PATH
export REAL_JAVA REAL_JAVAC ppl_original_path
ppl_tool_log=$work/tools.log
export ppl_tool_log
mkdir "$work/bin"
cat >"$work/bin/java" <<'JAVA'
#!/bin/sh
printf 'java %s\n' "$*" >>"$ppl_tool_log"
PATH=$ppl_original_path exec $REAL_JAVA "$@"
JAVA
cat >"$work/bin/javac" <<'JAVAC'
#!/bin/sh
printf 'javac %s\n' "$*" >>"$ppl_tool_log"
PATH=$ppl_original_path exec $REAL_JAVAC "$@"
JAVAC
cat >"$work/bin/compile-fails" <<'FAIL'
#!/bin/sh
case $(cat Test.java) in
  *'enum Relation_Symbol'*) PATH=$ppl_original_path exec $REAL_JAVAC "$@" ;;
  *) exit 1 ;;
esac
FAIL
cat >"$work/bin/runtime-fails" <<'FAIL'
#!/bin/sh
exit 1
FAIL
cat >"$work/bin/uudecode" <<'FAIL'
#!/bin/sh
touch "$ppl_tool_log.uudecode"
exit 1
FAIL
chmod +x "$work/bin/"*
cat >"$work/configure.ac" <<EOF_AC
AC_INIT([PPL Java tool selection], [1])
AC_PREREQ([2.69])
m4_include([$source_directory/ac_prog_javac.m4])
m4_include([$source_directory/ac_prog_java.m4])
AC_DEFUN([PPL_CHECK_JAVA_TOOLS], [
AC_PROG_JAVAC
AC_PROG_JAVA
])
PPL_CHECK_JAVA_TOOLS
JAVA_PROBE_RESULT=\$ac_cv_prog_java_works
AC_SUBST([JAVA_PROBE_RESULT])
AC_CONFIG_FILES([result])
AC_OUTPUT
EOF_AC
printf '%s\n' 'works=@JAVA_PROBE_RESULT@' 'java=@JAVA@' 'javac=@JAVAC@' >"$work/result.in"
ppl_phase=autoconf
printf 'Java-tool phase: %s\n' "$ppl_phase"
(cd "$work" && autoconf >autoconf.log 2>&1)
run() {
  name=$1 expected=$2 compiler=$3 runtime=$4 prefix=$5
  mkdir "$work/$name"
  ppl_tool_log=$work/$name/tools.log
  export ppl_tool_log
  : >"$ppl_tool_log"
  ppl_phase=configure-$name
  printf 'Java-tool phase: %s compiler=%s runtime=%s prefix=%s\n' \
    "$ppl_phase" "$compiler" "$runtime" "$prefix"
  (
    cd "$work/$name"
    PATH="$work/bin:$PATH" JAVA="$runtime" JAVAC="$compiler" \
      JAVAPREFIX="$prefix" JAVAFLAGS=-Dppl.tools.probe=yes JAVACFLAGS=-g:none \
      "$work/configure" >configure.log 2>&1
  )
  ppl_phase=verify-$name
  $GREP "^works=$expected$" "$work/$name/result" >/dev/null
  test ! -e "$work/$name/Test.java" && test ! -e "$work/$name/Test.class"
  test ! -e "$ppl_tool_log.uudecode"
  printf 'PASS: Java-tool case %s expected=%s\n' "$name" "$expected"
}
run explicit yes "$REAL_JAVAC" "$REAL_JAVA" /nonexistent-prefix
run prefix yes '' '' "$work/bin"
ppl_phase=verify-forwarded-flags
$GREP 'java .*-Dppl[.]tools[.]probe=yes' "$ppl_tool_log" >/dev/null
$GREP 'javac .*-g:none' "$ppl_tool_log" >/dev/null
run compile-fails no "$work/bin/compile-fails" "$work/bin/java" ''
ppl_phase=verify-no-runtime
if $GREP '^java ' "$ppl_tool_log" >/dev/null; then
  echo 'Runtime invoked after a failed bytecode compilation' >&2; exit 1
fi
run runtime-fails no "$REAL_JAVAC" "$work/bin/runtime-fails" ''
run missing-compiler no no "$work/bin/java" ''
ppl_phase=verify-no-runtime
if $GREP '^java ' "$ppl_tool_log" >/dev/null; then
  echo 'Runtime invoked without a usable compiler' >&2; exit 1
fi

# Check native header generation and the JNI development headers.
#
# COPYLEFT
#
#   Copyright (C) 2002      Luc Maisonobe <luc@spaceroots.org>
#   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
#   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
#
#   Copying and distribution of this file, with or without
#   modification, are permitted in any medium without royalty provided
#   the copyright notice and this notice are preserved.

AC_DEFUN([PPL_CHECK_JNI],[
AC_REQUIRE([AC_CANONICAL_HOST])dnl
AC_ARG_VAR([JNIFLAGS], [C++ preprocessor flags for the JNI headers])
ppl_jni_available=no
AC_MSG_CHECKING([whether $JAVAC generates JNI headers with -h])
mkdir conftest.java.dir
cat > conftest.java.dir/PPLJavaProbe.java <<\EOF
public class PPLJavaProbe {
  public static native void probe();
  public static void main(String[[]] args) {
    System.out.print(System.getProperty("java.home"));
  }
}
EOF
if AC_TRY_COMMAND([$JAVAC $JAVACFLAGS -h conftest.java.dir -d conftest.java.dir conftest.java.dir/PPLJavaProbe.java]) \
   && test -s conftest.java.dir/PPLJavaProbe.h
then
  AC_MSG_RESULT([yes])
  ac_save_CPPFLAGS="$CPPFLAGS"
  CPPFLAGS="$CPPFLAGS $JNIFLAGS"
  AC_LANG_PUSH([C++])
  AC_MSG_CHECKING([for usable JNI headers])
  AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#include "conftest.java.dir/PPLJavaProbe.h"
  ]])], [ppl_jni_available=yes], [
    # java.home is the JDK root on current JDKs and its jre subdirectory
    # on JDK 8.  An explicit installation takes precedence.
    ppl_java_home=$java_dir
    if test "x$ppl_java_home" = x
    then
      ppl_java_home=`$JAVA $JAVAFLAGS -classpath conftest.java.dir PPLJavaProbe 2>/dev/null`
    fi
    case "$host_os" in
      darwin*) ppl_jni_os=darwin ;;
      linux*) ppl_jni_os=linux ;;
      mingw*|cygwin*) ppl_jni_os=win32 ;;
      solaris*) ppl_jni_os=solaris ;;
      freebsd*) ppl_jni_os=freebsd ;;
      aix*) ppl_jni_os=aix ;;
      *) ppl_jni_os=$host_os ;;
    esac
    if test "x$ppl_java_home" != x
    then
      for ppl_jni_dir in "$ppl_java_home/include" "$ppl_java_home/../include"
      do
        test -f "$ppl_jni_dir/jni.h" || continue
        CPPFLAGS="$ac_save_CPPFLAGS $JNIFLAGS -I$ppl_jni_dir -I$ppl_jni_dir/$ppl_jni_os"
        AC_COMPILE_IFELSE([AC_LANG_SOURCE([[
#include "conftest.java.dir/PPLJavaProbe.h"
        ]])], [
          JNIFLAGS="$JNIFLAGS -I$ppl_jni_dir -I$ppl_jni_dir/$ppl_jni_os"
          ppl_jni_available=yes
          break
        ])
      done
    fi
  ])
  AC_MSG_RESULT([$ppl_jni_available])
  AC_LANG_POP([C++])
  CPPFLAGS="$ac_save_CPPFLAGS"
else
  AC_MSG_RESULT([no])
fi
rm -rf conftest.java.dir
])

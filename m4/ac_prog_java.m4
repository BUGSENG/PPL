#### http://autoconf-archive.cryp.to/ac_prog_java_works.html
#
# SYNOPSIS
#
#   AC_PROG_JAVA_WORKS
#
# DESCRIPTION
#
#   Internal probe used by AC_PROG_JAVA. Compile with the selected
#   javac and execute that class with the selected Java runtime.
#
# LAST MODIFICATION
#
#   2026-10-31
#
# COPYLEFT
#
#   Copyright (C) 2000      Stephane Bortzmeyer <bortzmeyer@pasteur.fr>
#   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
#   Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
#
#   This program is free software; you can redistribute it and/or
#   modify it under the terms of the GNU General Public License as
#   published by the Free Software Foundation; either version 2 of the
#   License, or (at your option) any later version.
#
#   This program is distributed in the hope that it will be useful, but
#   WITHOUT ANY WARRANTY; without even the implied warranty of
#   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
#   General Public License for more details.
#
#   You should have received a copy of the GNU General Public License
#   along with this program; if not, write to the Free Software
#   Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA
#   02111-1307, USA.
#
#   As a special exception, the respective Autoconf Macro's copyright
#   owner gives unlimited permission to copy, distribute and modify the
#   configure scripts that are the output of Autoconf when processing
#   the Macro. You need not follow the terms of the GNU General Public
#   License when using or distributing such scripts, even though
#   portions of the text of the Macro appear in them. The GNU General
#   Public License (GPL) does govern all other use of the material that
#   constitutes the Autoconf Macro.
#
#   This special exception to the GPL applies to versions of the
#   Autoconf Macro released by the Autoconf Macro Archive. When you
#   make and distribute a modified version of the Autoconf Macro, you
#   may extend this special exception to the GPL to apply to your
#   modified version as well.
AC_DEFUN([AC_PROG_JAVA_WORKS], [
AC_REQUIRE([AC_PROG_JAVAC])dnl
AC_CACHE_CHECK([whether $JAVA runs classes compiled by $JAVAC],
  [ac_cv_prog_java_works], [
  ac_cv_prog_java_works=no
  rm -f Test.java Test.class
  cat >Test.java <<'EOF'
public class Test {
  public static void main(String@<:@@:>@ args) {
    System.exit(0);
  }
}
EOF
  if test "x$ac_cv_javac_supports_enums" = xyes; then
    if AC_TRY_COMMAND([$JAVAC $JAVACFLAGS Test.java]) \
        && test -s Test.class; then
      if AC_TRY_COMMAND([$JAVA $JAVAFLAGS -classpath . Test]); then
        ac_cv_prog_java_works=yes
      else
        AC_MSG_WARN([The selected Java runtime cannot run the compiler's output; see config.log.])
      fi
    else
      cat Test.java >&AS_MESSAGE_LOG_FD
      AC_MSG_WARN([The selected Java compiler failed; see config.log.])
    fi
  fi
  rm -f Test.java Test.class
])
AC_PROVIDE([$0])dnl
])


##### http://autoconf-archive.cryp.to/ac_prog_java.html
#
# SYNOPSIS
#
#   AC_PROG_JAVA
#
# DESCRIPTION
#
#   AC_PROG_JAVA locates java, honoring JAVA and JAVAPREFIX. It checks
#   that the runtime can execute a class built by the selected javac,
#   honoring JAVAFLAGS and JAVACFLAGS. Call AC_PROG_JAVAC first.
#   JAVA and JAVAC may be set explicitly to select matching tools.
#
# LAST MODIFICATION
#
#   2026-10-31
#
# COPYLEFT
#
#   Copyright (c) 2000      Stephane Bortzmeyer <bortzmeyer@pasteur.fr>
#   Copyright (C) 2001-2010 Roberto Bagnara <bagnara@cs.unipr.it>
#
#   This program is free software; you can redistribute it and/or
#   modify it under the terms of the GNU General Public License as
#   published by the Free Software Foundation; either version 2 of the
#   License, or (at your option) any later version.
#
#   This program is distributed in the hope that it will be useful, but
#   WITHOUT ANY WARRANTY; without even the implied warranty of
#   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
#   General Public License for more details.
#
#   You should have received a copy of the GNU General Public License
#   along with this program; if not, write to the Free Software
#   Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA
#   02111-1307, USA.
#
#   As a special exception, the respective Autoconf Macro's copyright
#   owner gives unlimited permission to copy, distribute and modify the
#   configure scripts that are the output of Autoconf when processing
#   the Macro. You need not follow the terms of the GNU General Public
#   License when using or distributing such scripts, even though
#   portions of the text of the Macro appear in them. The GNU General
#   Public License (GPL) does govern all other use of the material that
#   constitutes the Autoconf Macro.
#
#   This special exception to the GPL applies to versions of the
#   Autoconf Macro released by the Autoconf Macro Archive. When you
#   make and distribute a modified version of the Autoconf Macro, you
#   may extend this special exception to the GPL to apply to your
#   modified version as well.


AC_DEFUN([AC_PROG_JAVA],[
AC_REQUIRE([AC_EXEEXT])dnl
if test x$JAVAPREFIX = x; then
        test x$JAVA = x && AC_CHECK_PROGS(JAVA, java$EXEEXT, no)
else
        test x$JAVA = x && AC_PATH_PROGS(JAVA, java$EXEEXT, no, $JAVAPREFIX)
fi
if test ! x$JAVA = "xno"
then
 	AC_PROG_JAVA_WORKS
fi
AC_PROVIDE([$0])dnl
])

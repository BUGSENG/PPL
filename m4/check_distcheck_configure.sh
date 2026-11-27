#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
# Run Automake's real distcheck recipe on a tiny archive and compare the
# outer and nested configure selections, including make/shell quoting.
set -eu
: "${PYTHON3:=python3}"
test "$PYTHON3" != no || exit 77
command -v "$PYTHON3" >/dev/null 2>&1 || exit 77
for tool in autoconf automake aclocal; do
  command -v "$tool" >/dev/null 2>&1 || exit 77
done
exec "$PYTHON3" - "$srcdir" <<'PYTHON'
import json
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys
import tempfile

source = Path(sys.argv[1]).resolve()
definition = re.search(
    r"AM_DISTCHECK_CONFIGURE_FLAGS = \\\n[^\n]+\n",
    (source.parent / "Makefile.am").read_text())
if definition is None:
    raise SystemExit("Missing inherited distcheck configure flags")


def run(command, directory, environment):
    result = subprocess.run(command, cwd=directory, env=environment,
                            text=True, stdout=subprocess.PIPE,
                            stderr=subprocess.STDOUT)
    if result.returncode:
        print(result.stdout)
        raise RuntimeError("Command failed: " + repr(command))
    return result.stdout


with tempfile.TemporaryDirectory(prefix="ppl-distcheck-configure-") as temp:
    work = Path(temp).resolve()
    fixture = work / "source"
    fixture.mkdir()
    (fixture / "build-aux").mkdir()
    shutil.copyfile(source / "ppl_distcheck.m4", fixture / "ppl_distcheck.m4")
    (fixture / "configure.ac").write_text('''\
AC_INIT([ppl-distcheck-fixture], [1])
AC_CONFIG_SRCDIR([witness.py])
AC_CONFIG_AUX_DIR([build-aux])
AM_INIT_AUTOMAKE([foreign])
AC_PROG_SED
AC_ARG_VAR([CC], [C compiler])
AC_ARG_VAR([CXX], [C++ compiler])
AC_ARG_VAR([CFLAGS], [C flags])
AC_ARG_VAR([CXXFLAGS], [C++ flags])
AC_ARG_VAR([CPPFLAGS], [preprocessor flags])
AC_ARG_VAR([LDFLAGS], [linker flags])
AC_ARG_VAR([LIBS], [libraries])
AC_ARG_WITH([cc], [], [CC=$with_cc])
AC_ARG_WITH([cxx], [], [CXX=$with_cxx])
AC_ARG_WITH([cflags], [], [CFLAGS="$CFLAGS $with_cflags"])
AC_ARG_WITH([cxxflags], [], [CXXFLAGS="$CXXFLAGS $with_cxxflags"])
AC_ARG_WITH([gmp])
AC_ARG_WITH([gmp-include])
AC_ARG_WITH([gmp-lib])
AC_ARG_WITH([gmp-build])
AC_ARG_WITH([glpk])
m4_include([ppl_distcheck.m4])
PPL_SAVE_DISTCHECK_FLAGS
"$PPL_TEST_PYTHON" "$srcdir/witness.py" "$PPL_TEST_RECORD" \\
  "$CC" "$CXX" "$CFLAGS" "$CXXFLAGS" "$CPPFLAGS" "$LDFLAGS" "$LIBS" \\
  "${with_gmp-unset}" "${with_gmp_include-unset}" \\
  "${with_gmp_lib-unset}" "${with_gmp_build-unset}" "${with_glpk-unset}"
# These project-added flags must not be accumulated by nested configure.
CFLAGS="$CFLAGS PPL_INTERNAL_C_FLAG"
CXXFLAGS="$CXXFLAGS PPL_INTERNAL_CXX_FLAG"
PPL_CONFIGURE_DISTCHECK
AC_CONFIG_FILES([Makefile])
AC_OUTPUT
''')
    (fixture / "Makefile.am").write_text(
        "EXTRA_DIST = witness.py ppl_distcheck.m4\n" + definition.group())
    (fixture / "witness.py").write_text('''\
import json
import sys
with open(sys.argv[1], "a") as stream:
    stream.write(json.dumps(sys.argv[2:]) + "\\n")
''')
    environment = os.environ.copy()
    # Tests must not reuse the enclosing build's compiler/flag environment.
    for variable in ("CC", "CXX", "CFLAGS", "CXXFLAGS", "CPPFLAGS", "LDFLAGS",
                     "LIBS", "CONFIG_SITE", "MAKEFLAGS", "MFLAGS",
                     "GNUMAKEFLAGS", "MAKEOVERRIDES",
                     "DISTCHECK_CONFIGURE_FLAGS"):
        environment.pop(variable, None)
    environment.update(CONFIG_SITE="/dev/null", PPL_TEST_PYTHON=sys.executable)
    run(["aclocal"], fixture, environment)
    run(["autoconf"], fixture, environment)
    run(["automake", "--add-missing", "--copy"], fixture, environment)
    make = os.environ.get("MAKE", "make")
    print("distcheck configure make: " + repr(make), flush=True)

    def check(name, options, compilers, overrides=None):
        build = work / name
        build.mkdir()
        record = work / (name + ".jsonl")
        env = environment.copy()
        env.update(compilers, PPL_TEST_RECORD=str(record))
        flags = {
            "CFLAGS": "-O1 -Dliteral='$cash#tag' -Dslash=\\# -Dtwo=\\\\#" + r" -Dhashes=## -Dthree=\\\# -Dfour=\\\\#" + " -Dsub='$(touch PPL_DISTCHECK_INJECTED)'",
            "CXXFLAGS": "-O0 -g -Dquote='quoted value'",
            "CPPFLAGS": "-I/include -Dliteral=$HOME -Dbrackets=[abc]",
            "LDFLAGS": "-L/library -Wl,-rpath,/library",
            "LIBS": "-lfixture",
        }
        env.update(flags)
        run([str(fixture / "configure")] + options, build, env)
        command = [make, "distcheck"]
        if overrides:
            command.append("DISTCHECK_CONFIGURE_FLAGS=" + overrides)
        output = run(command, build, env)
        if any(work.rglob("PPL_DISTCHECK_INJECTED")):
            raise RuntimeError("configure flags executed a shell command")
        if "archives ready for distribution" not in output:
            raise RuntimeError("distcheck did not complete: " + name)
        outer, nested = [json.loads(line) for line in record.read_text().splitlines()]
        expected = outer[:]
        for i in (0, 1):
            if expected[i].startswith(("./", "../")):
                expected[i] = str(build) + "/" + expected[i]
        for i in range(7, 12):
            if expected[i] not in ("unset", "", "yes", "no") \
                    and not expected[i].startswith("/"):
                expected[i] = str(build) + "/" + expected[i]
        if overrides:
            expected[0] = "override cc --driver=other"
            expected[2] = "-O3 -Doverride=$literal#tag"
            expected[7] = "/override/gmp"
        if nested != expected:
            raise RuntimeError(name + " did not preserve configure selections:\n"
                               + repr(expected) + "\n" + repr(nested))
        print("distcheck configure inheritance: " + name + " passed", flush=True)

    compilers = {"CC": "environment-cc --driver=env", "CXX": "environment-cxx"}
    selected = ["--with-cc=selected-cc --driver='c value'",
                "--with-cxx=selected-cxx --driver=$literal#tag",
                "--with-cflags=-Wextra", "--with-cxxflags=-Wpedantic"]
    check("prefix", selected + ["--with-gmp=../GMP '$literal' \\#prefix",
                               "--with-glpk=../GLPK 'build'"], compilers)
    check("split", selected + ["--with-gmp=../gmp",
          "--with-gmp-include=../headers", "--with-gmp-lib=/libraries"], compilers)
    check("uninstalled", ["--with-gmp-build=../gmp-build"],
          {"CC": "../toolchain/cc --driver=c", "CXX": "./toolchain/cxx"})
    check("environment", [], compilers)
    overrides = " ".join(shlex.quote(arg) for arg in (
        "CC=override cc --driver=other", "CFLAGS=-O3 -Doverride=$$literal#tag",
        "--with-gmp=/override/gmp"))
    check("override", selected + ["--with-gmp=../gmp"], compilers, overrides)
PYTHON

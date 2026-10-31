#!/usr/bin/env python3
"""Compile external clients using only installed pkg-config metadata."""
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# This file is part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.
import os
from pathlib import Path
import shlex
import subprocess
import sys

env = os.environ.copy()
pkg = shlex.split(env["PKG_CONFIG"])
libdir = Path(env["PPL_INSTALLED_LIBDIR"])
includedir = Path(env["PPL_INSTALLED_INCLUDEDIR"])
pcdir = libdir / "pkgconfig"
deps = env.get("PKG_CONFIG_LIBDIR")
if deps is None:
    deps = subprocess.check_output(
        pkg + ["--variable=pc_path", "pkg-config"], text=True).strip()
env["PKG_CONFIG_LIBDIR"] = str(pcdir) + os.pathsep + deps
env["PKG_CONFIG_PATH"] = ""


def pc_escape(value):
    return "".join("\\" + c if c.isspace() or c in "\\\"'#" else c
                   for c in str(value))


# These PPL-specific overrides stage arbitrary libdir/include layouts without
# redirecting GMP's identically named prefix/libdir variables.
overrides = [
    "--define-variable=ppl_libdir=" + pc_escape(libdir),
    "--define-variable=ppl_includedir=" + pc_escape(includedir),
]


def query(module, *options):
    return shlex.split(subprocess.check_output(
        pkg + overrides + list(options) + [module], env=env, text=True))


modules = []
if env["PPL_INSTALLED_CXX"] == "yes":
    modules.append(("ppl", "CXX", "CXXFLAGS", "pkg-consumer.cc"))
if "c" in sys.argv[1:]:
    modules.append(("ppl_c", "CC", "CFLAGS", "pkg-consumer.c"))
for module, compiler, flags, source in modules:
    if not (pcdir / (module + ".pc")).is_file():
        raise RuntimeError("missing installed metadata for " + module)
    version = subprocess.check_output(
        pkg + ["--modversion", module], env=env, text=True).strip()
    if version != env["PPL_INSTALLED_VERSION"]:
        raise RuntimeError("installed metadata version mismatch")
    if module == "ppl":
        Path(source).write_text("""
#include <ppl.hh>
#include <sstream>
using namespace Parma_Polyhedra_Library;
int main() {
  Variable x(0);
  C_Polyhedron p(1);
  p.add_constraint(2*x >= 1);
  if (p.is_empty() || p.space_dimension() != 1) return 1;
  std::ostringstream out;
  using namespace IO_Operators;
  out << p;
  return out.str().empty();
}
""")
    else:
        Path(source).write_text("""
#include <ppl_c.h>
int main(void) {
  ppl_Coefficient_t c;
  if (ppl_initialize() < 0 || ppl_new_Coefficient(&c) < 0) return 1;
  if (ppl_delete_Coefficient(c) < 0) return 1;
  return ppl_finalize() < 0;
}
""")
    cflags = query(module, "--cflags")
    if "-I" + str(includedir) not in cflags:
        raise RuntimeError("pkg-config does not select the staged header directory")
    modes = (False, True) if env["PPL_INSTALLED_SHARED"] == "yes" else (True,)
    for static in modes:
        options = ["--libs"] + (["--static"] if static else [])
        libs = query(module, *options)
        if "-L" + str(libdir) not in libs:
            raise RuntimeError("pkg-config does not select the staged library directory")
        if static and module == "ppl_c":
            if libs.index("-lppl_c") >= libs.index("-lppl"):
                raise RuntimeError("incorrect static C/core library order")
        output = source + (".static" if static else ".shared")
        command = (shlex.split(env[compiler]) + shlex.split(env[flags])
                   + ["-O2"] + cflags + [source] + libs + ["-o", output])
        subprocess.run(command, check=True)
        subprocess.run(["./" + output], check=True)
        print("Installed", module, "pkg-config client passed:",
              "static dependencies" if static else "shared dependencies")

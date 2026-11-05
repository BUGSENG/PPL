#!/usr/bin/env python3
# Reproduce coherent restricted numerical-backend profiles.
# Copyright (C) 2010-2026 BUGSENG srl (http://bugseng.com)
#
# This file is part of the Parma Polyhedra Library (PPL).
# The PPL is free software; you can redistribute it and/or modify it
# under the terms of the GNU Affero General Public License as published by
# the Free Software Foundation; version 3 of the License only.
# The PPL is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
# for more details. You should have received a copy of the license along
# with this program; if not, see <https://www.gnu.org/licenses/>.

"""Optional maintainer check; no generated profile is installed."""

import argparse
import os
from pathlib import Path
import re
import shlex
import subprocess
import sys


def definition(header, name):
    match = re.search(r"^#define[ \t]+" + re.escape(name) +
                      r"[ \t]+([01])[ \t]*$", header, re.MULTILINE)
    if match is None:
        raise RuntimeError("missing Boolean capability: " + name)
    return int(match.group(1))


def run_profile(source, build, profile, jobs, configure_args):
    build.mkdir()
    environment = dict(os.environ)
    make = shlex.split(environment.get("MAKE", "make"))
    common = ["numericinexactselectionspec1", "numericprotocols1",
              "smallconstantassign1", "interfacedboxpolicies1"]
    tests = (["numericexactnessnostatus1", "nativefloatingconversionspec1"] + common
             if profile == "no-inexact" else ["fpunonespec1"] + common)

    def run(label, command, directory=build):
        print(profile + ": " + label, flush=True)
        with (build / (label + ".log")).open("w") as log:
            subprocess.run(command, cwd=directory, env=environment,
                           stdout=log, stderr=subprocess.STDOUT, check=True)

    options = ["--disable-shared", "--enable-static", "--disable-pch",
               "--disable-documentation", "--disable-install-manuals",
               "--enable-interfaces=cxx", "--disable-ppl_lpsol",
               "--disable-ppl_lcdd", "--disable-ppl_pips",
               "--without-polka", "--without-polylib"]
    options += configure_args
    if profile == "no-fpu":
        options += ["--disable-fpmath"]
    run("configure", ["/bin/sh", str(source / "configure")] + options)
    run("capabilities", make + ["ppl-config.h"])
    config = build / "ppl-config.h"
    header = config.read_text()
    formats = ["PPL_SUPPORTED_FLOAT", "PPL_SUPPORTED_DOUBLE",
               "PPL_SUPPORTED_LONG_DOUBLE"]
    if profile == "no-inexact":
        if not definition(header, "PPL_CAN_CONTROL_FPU") or not any(
                definition(header, name) for name in formats):
            raise RuntimeError("no-inexact requires FPU control and an admitted format")
        # The C99 backend consults this capability. Native x87/SPARC backends
        # have their own status access and are not simulated by this override.
        compiler = shlex.split(environment.get("CXX", "c++"))
        macros = subprocess.check_output(compiler + ["-dM", "-E", "-x", "c++", "-"],
                                         input="", text=True, env=environment)
        if re.search(r"^#define (?:__i386__|__sparc|sparc|__sparc__)\b",
                     macros, re.MULTILINE):
            raise RuntimeError("no-inexact profile requires the C99 FPU backend")
        header, count = re.subn(
            r"^#define PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG [01]$",
            "#define PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG 0", header,
            flags=re.MULTILINE)
        if count != 1:
            raise RuntimeError("expected exactly one inexact-observation capability")
        # No library, helper or client has been compiled at this point.
        config.write_text(header)
    elif definition(header, "PPL_CAN_CONTROL_FPU") or any(
            definition(header, name) for name in formats):
        raise RuntimeError("--disable-fpmath did not disable control and formats")

    run("core", make + ["-j" + str(jobs), "-C", "src", "ppl.hh", "libppl.la"])
    public_header = (build / "src/ppl.hh").read_text()
    for name in ["PPL_CAN_CONTROL_FPU", "PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG"] + formats:
        if definition(public_header, name) != definition(header, name):
            raise RuntimeError("public-header capability mismatch: " + name)
    run("utils", make + ["-j" + str(jobs), "-C", "utils", "all"])
    run("support", make + ["-j" + str(jobs), "-C", "tests", "libppl_tests.a"])
    run("test-build", make + ["-j" + str(jobs)] + tests, build / "tests")
    run("test-run", make + ["-j" + str(jobs), "TESTS=" + " ".join(tests),
                           "check_PROGRAMS=" + " ".join(tests), "check-TESTS"],
        build / "tests")
    receipt = ["Profile: " + profile,
               "Source: " + str(source),
               "Configure: " + shlex.join(options)]
    receipt += [name + "=" + str(definition(header, name)) for name in
                ["PPL_CAN_CONTROL_FPU", "PPL_CXX_SUPPORTS_IEEE_INEXACT_FLAG"] + formats]
    for name in tests:
        record = (build / "tests" / (name + ".trs")).read_text()
        if ":test-result: PASS\n" not in record:
            raise RuntimeError(name + " did not PASS; SKIP is not profile validation")
        receipt += [name + ": PASS"]
    if profile == "no-inexact":
        receipt += ["Controlled C99 observation-unavailable configuration; "
                    "not evidence of physically absent IEEE flags."]
    (build / "RESULT.txt").write_text("\n".join(receipt) + "\n")
    print("\n".join(receipt), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path,
                        default=Path(__file__).resolve().parent.parent)
    parser.add_argument("--build-root", type=Path, required=True,
                        help="new directory outside the source tree; retained with logs")
    parser.add_argument("--profile", choices=["all", "no-inexact", "no-fpu"], default="all")
    parser.add_argument("--jobs", type=int, default=2)
    parser.add_argument("--configure-arg", action="append", default=[],
                        help="repeat as --configure-arg=--option=value")
    args = parser.parse_args()
    source = args.source.resolve()
    build = args.build_root.resolve()
    if args.jobs < 1:
        parser.error("--jobs must be positive")
    if not (source / "configure").is_file():
        parser.error("source must contain a generated configure script")
    if build.exists() or build == source or source in build.parents:
        parser.error("build-root must be a new directory outside the source tree")
    build.mkdir(parents=True)
    for profile in (["no-inexact", "no-fpu"] if args.profile == "all" else [args.profile]):
        run_profile(source, build / profile, profile, args.jobs, args.configure_arg)


if __name__ == "__main__":
    try:
        main()
    except (OSError, RuntimeError, subprocess.CalledProcessError) as error:
        sys.exit("numerical profile failed: " + str(error))

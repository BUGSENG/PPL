#!/usr/bin/env python3
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.

"""Check a source archive, configuration failures and independently installed clients.

Invoked by make check-build-contracts, separately from make check so that
archive/installation verification cannot recurse through the ordinary tests.
Additional configure arguments follow --. All outputs stay in a private
working directory; --work-dir retains it for inspection.
"""
import argparse
import os
from pathlib import Path
import subprocess
import tarfile
import tempfile


def run(command, directory, success=True, environment=None):
    result = subprocess.run(command, cwd=str(directory), env=environment,
                            text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    print(result.stdout, end="", flush=True)
    if (result.returncode == 0) != success:
        raise RuntimeError("Unexpected exit %s: %r" % (result.returncode, command))
    return result.stdout


## @verifies PPL-SPEC-001704 Builds exclusively from a fresh source archive.
def unpack_distribution(archive, work):
    source_parent = work / "unpacked"
    source_parent.mkdir()
    with tarfile.open(str(archive)) as package:
        for member in package.getmembers():
            name = Path(member.name)
            if name.is_absolute() or ".." in name.parts:
                raise RuntimeError("Unsafe archive member: " + member.name)
        if hasattr(tarfile, "data_filter"):
            package.extractall(str(source_parent), filter="data")
        else:
            # The input is the archive just produced by the project, not an
            # arbitrary downloaded archive. Older Python uses the build tar.
            subprocess.run(["tar", "xf", str(archive), "-C", str(source_parent)], check=True)
    roots = list(source_parent.iterdir())
    if len(roots) != 1 or not roots[0].is_dir():
        raise RuntimeError("Source archive must have one top-level directory")
    source = roots[0]
    for name in ("configure", "src/Makefile.in", "interfaces/ppl_interface_generator_common.m4",
                 "doc/requirements/schema/ppl.sgra"):
        if not (source / name).is_file():
            raise RuntimeError("Missing distributed input: " + name)
    return source


## @verifies PPL-SPEC-001701 Rejects an unusable required compiler and checks selected production modes.
def check_core_configuration(source, work, options):
    bad = work / "bad-compiler"
    bad.mkdir()
    environment = os.environ.copy()
    environment["CXX"] = "/usr/bin/false"
    output = run([str(source / "configure"), "--disable-documentation", "--without-strictdoc",
                  "--enable-interfaces=c cxx", "--with-cxx=/usr/bin/false"], bad,
                 success=False, environment=environment)
    if "compiler" not in output.lower():
        raise RuntimeError("Missing required-compiler diagnostic")
    build = work / "build"
    build.mkdir()
    prefix = work / "installed"
    run([str(source / "configure"), "--disable-documentation", "--without-strictdoc",
         "--enable-interfaces=c cxx"] + options + ["--prefix=" + str(prefix)], build)
    makefile = (build / "src/Makefile").read_text()
    if "-std=c++20" not in makefile and "-std=gnu++20" not in makefile:
        raise RuntimeError("C++20 mode not selected")
    c_makefile = (build / "interfaces/C/tests/Makefile").read_text()
    if "-std=c18" not in c_makefile and "-std=gnu18" not in c_makefile:
        raise RuntimeError("C18 mode not selected")
    return build, prefix


## @verifies PPL-SPEC-001702 A missing explicitly selected documentation tool is nonfatal and explained.
def check_optional_configuration(source, work, options):
    build = work / "missing-strictdoc"
    build.mkdir()
    missing = work / "no-such-strictdoc"
    output = run([str(source / "configure"), "--enable-interfaces=c cxx"] + options
                 + ["--enable-documentation", "--with-strictdoc=" + str(missing)], build)
    for token in ("warning", "strictdoc", "0.30.3", "--with-strictdoc"):
        if token not in output.lower():
            raise RuntimeError("Missing actionable StrictDoc diagnostic: " + token)
    makefile = (build / "doc/requirements/Makefile").read_text()
    if "\nall-local: $(requirements_html_index)" in makefile:
        raise RuntimeError("Unavailable StrictDoc advertised as enabled")


## @verifies PPL-SPEC-001703 Installs the archive build and runs the registered independent installed clients.
## @verifies PPL-SPEC-001704 Completes an out-of-tree archive build and installation.
def check_installed_clients(build, prefix, jobs, make):
    run([make, "-j" + str(jobs), "V=0"], build)
    run([make, "V=0", "install"], build)
    if not (prefix / "bin/ppl-config").is_file():
        raise RuntimeError("Missing installed client configuration tool")
    run([make, "-C", "interfaces", "V=0", "installcheck"], build)


def check_archive(args, work):
    source = unpack_distribution(args.archive.resolve(), work)
    options = args.configure_options
    if options[:1] == ["--"]:
        options = options[1:]
    build, prefix = check_core_configuration(source, work, options)
    check_optional_configuration(source, work, options)
    check_installed_clients(build, prefix, args.jobs, args.make)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--archive", required=True, type=Path)
    parser.add_argument("--work-dir", type=Path)
    parser.add_argument("--jobs", default=2, type=int)
    parser.add_argument("--make", default=os.environ.get("MAKE", "make"))
    parser.add_argument("configure_options", nargs=argparse.REMAINDER)
    args = parser.parse_args()
    if args.work_dir:
        args.work_dir.mkdir(parents=True, exist_ok=False)
        check_archive(args, args.work_dir.resolve())
    else:
        with tempfile.TemporaryDirectory(prefix="ppl-build-contracts-") as work:
            check_archive(args, Path(work))


if __name__ == "__main__":
    main()

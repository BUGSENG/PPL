#!/usr/bin/env python3
"""Check diagnostics for owning results and fallible exact updates."""
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Part of the Parma Polyhedra Library (PPL).
# Distributed under the GNU Affero General Public License, version 3 only.

import argparse
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cxx", required=True)
    parser.add_argument("--cppflags", default="")
    parser.add_argument("--cxxflags", default="")
    parser.add_argument("source", type=Path)
    args = parser.parse_args()
    command = (shlex.split(args.cxx) + shlex.split(args.cppflags)
               + shlex.split(args.cxxflags)
               + ["-fsyntax-only", "-Werror=unused-result"])

    def compile_source(source, *definitions):
        return subprocess.run(command + list(definitions) + [str(source)],
                              stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                              text=True)

    def require_success(result, description):
        if result.returncode:
            print(description, file=sys.stderr)
            print(result.stdout, file=sys.stderr)
            return False
        return True

    with tempfile.TemporaryDirectory(prefix="ppl-nodiscard-") as temporary:
        probe = Path(temporary) / "probe.cc"
        declaration = ('[[nodiscard("PPL nodiscard capability")]] '
                       'int result() { return 0; }\n')
        probe.write_text(declaration + 'int main() { return result(); }\n')
        if not require_success(compile_source(probe),
                               "Cannot compile the diagnostic capability probe"):
            return 1
        probe.write_text(declaration + 'int main() { result(); }\n')
        rejected = compile_source(probe)
        if rejected.returncode == 0:
            print("SKIP: compiler does not enforce nodiscard diagnostics")
            return 77
        if ("unused-result" not in rejected.stdout
                or "PPL nodiscard capability" not in rejected.stdout):
            print(rejected.stdout, file=sys.stderr)
            return 1
        probe.write_text(
            'struct Probe { [[nodiscard("PPL virtual nodiscard capability")]] '
            'virtual int* result() const = 0; };\n'
            'void check(Probe& p) { p.result(); }\n')
        rejected = compile_source(probe)
        virtual_diagnostics = rejected.returncode != 0
        if virtual_diagnostics:
            if ("unused-result" not in rejected.stdout
                    or "PPL virtual nodiscard capability" not in rejected.stdout):
                print(rejected.stdout, file=sys.stderr)
                return 1
        else:
            print("Compiler misses nodiscard through virtual dispatch "
                  "(GCC PR 84476); checking every qualified declaration")

    if not require_success(compile_source(args.source),
                           "Retained owning results or borrowed views were rejected"):
        return 1
    modes = [("qualified", ["-DPPL_NODISCARD_QUALIFIED"])]
    if virtual_diagnostics:
        modes.append(("virtual", []))
    for mode, definitions in modes:
        for case in range(15):
            rejected = compile_source(args.source, *definitions,
                                      "-DPPL_NODISCARD_CASE=" + str(case))
            reason = ("the caller owns the cloned subtree" if case < 3
                      else "the caller owns the allocated iterator")
            if (rejected.returncode == 0 or "unused-result" not in rejected.stdout
                    or reason not in rejected.stdout):
                print("Missing ownership diagnostic for", mode,
                      "case", case, file=sys.stderr)
                print(rejected.stdout, file=sys.stderr)
                return 1
        print("All 15 discarded owning results rejected:", mode)
    for case in range(11):
        rejected = compile_source(args.source,
                                  "-DPPL_NODISCARD_EXACT_CASE=" + str(case))
        if (rejected.returncode == 0 or "unused-result" not in rejected.stdout
                or "check whether the requested update succeeded" not in rejected.stdout):
            print("Missing exact-update diagnostic for case", case, file=sys.stderr)
            print(rejected.stdout, file=sys.stderr)
            return 1
    print("All 11 discarded exact-update results rejected")
    print("Retained results, explicit discards and borrowed views accepted")
    return 0


if __name__ == "__main__":
    sys.exit(main())

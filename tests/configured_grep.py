#!/usr/bin/env python3
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
"""Keep PPL-owned shell commands on configure's selected matchers."""
import ast
import io
import os
from pathlib import Path
import re
import shlex
import subprocess
import sys


MATCHERS = {"grep", "ggrep", "egrep", "fgrep"}
# Upstream bootstrap/discovery code runs before PPL has selected GREP.
UPSTREAM = {
    "ar-lib", "compile", "config.guess", "config.rpath", "config.sub",
    "depcomp", "install-sh", "ltmain.sh", "missing", "test-driver", "ylwrap",
    "m4/libtool.m4", "m4/ltoptions.m4", "m4/ltsugar.m4", "m4/ltversion.m4",
    "m4/lt~obsolete.m4",
}
SHELL = re.compile(r"^#![^\n]*(?:/|\s)(?:ba|da|k|z)?sh\b")
PREFIX = {"if", "elif", "while", "until", "then", "do", "!", "exec",
          "command", "env", "time", "nice", "shell"}


def heredocs(line, quote):
    delimiters = []
    i = 0
    while i < len(line):
        c = line[i]
        if c == "\\" and quote != "'":
            i += 2
            continue
        if quote:
            if c == quote:
                quote = None
        elif c == "#":
            break
        elif c in "\"'":
            quote = c
        elif line[i:i + 2] == "<<":
            match = re.match(r"<<(-?)\s*(['\"]?)([A-Za-z_][A-Za-z_0-9]*)\2", line[i:])
            if match:
                delimiters.append(match.groups())
                i += match.end()
                continue
        i += 1
    return delimiters, quote


def shell_regions(text, offset=0):
    """Separate shell stubs from non-shell here-documents (C++, TeX, etc.)."""
    lines = text.splitlines(keepends=True)
    main = []
    nested = []
    i = 0
    quote_state = None
    while i < len(lines):
        line = lines[i]
        main.append(line)
        i += 1
        delimiters, quote_state = heredocs(line, quote_state)
        for tabs, quote, delimiter in delimiters:
            start = i
            body = []
            while i < len(lines):
                candidate = lines[i].lstrip("\t") if tabs else lines[i]
                if candidate.rstrip("\r\n") == delimiter:
                    break
                body.append(lines[i])
                main.append("\n")
                i += 1
            if i < len(lines):
                main.append("\n")
                i += 1
            body = "".join(body)
            if SHELL.match(body.lstrip()) or "AC_INIT(" in body:
                nested.extend(shell_regions(body, offset + start))
    return [(offset, "".join(main))] + nested


def shell_calls(text, offset=0):
    issues = []
    for base, region in shell_regions(text, offset):
        lexer = shlex.shlex(io.StringIO(region), posix=True,
                            punctuation_chars=";&|()<>`[]\n")
        lexer.wordchars += "$/={}:+-."
        lexer.whitespace = " \t\r"
        expect_command = True
        redirect = False
        try:
            for token in lexer:
                if token and all(c in ";&|()<>`[]\n" for c in token):
                    redirect = token in ("<", ">", ">>")
                    if not redirect:
                        expect_command = any(c in ";&|([`\n" for c in token)
                    continue
                if redirect:
                    redirect = False
                    continue
                if token == "{":
                    expect_command = True
                    continue
                if not expect_command:
                    continue
                word = token[1:-1] if token[:1] in ("'", '"') and token[-1:] == token[:1] else token
                if word in PREFIX or word.startswith("-"):
                    continue
                if re.match(r"^[A-Za-z_][A-Za-z_0-9]*=", word):
                    continue
                if os.path.basename(word) in MATCHERS:
                    issues.append((base + region.count("\n", 0, max(0, lexer.instream.tell() - 1)) + 1, word))
                expect_command = False
        except ValueError as error:
            issues.append((base + lexer.lineno, "cannot inspect shell: " + str(error)))
    return issues


def template_calls(text):
    # M4 quotes and Make functions are not shell quotes. Inspect their shell
    # command positions without mistaking diagnostic prose for execution.
    issues = []
    command = re.compile(
        r"(?:^\s*(?:(?:if|elif|while|until|then|do|!)\s+)*|[|;`\[]\s*|\$\(shell\s+)"
        r"(?:/[^\s'\";|()]+/)?(g?grep|egrep|fgrep)(?=\s|$)")
    for number, line in enumerate(text.splitlines(), 1):
        if re.match(r"\s*(?:#|dnl\b|AC_MSG_)", line):
            continue
        if command.search(line):
            issues.append((number, line.strip()))
    return issues


def python_calls(text):
    issues = []
    for node in ast.walk(ast.parse(text)):
        if not isinstance(node, ast.Call) or not node.args:
            continue
        name = node.func.attr if isinstance(node.func, ast.Attribute) else ""
        if name not in {"run", "call", "Popen", "check_call", "check_output", "system", "popen"}:
            continue
        command = node.args[0]
        if isinstance(command, (ast.List, ast.Tuple)) and command.elts:
            first = command.elts[0]
            if isinstance(first, ast.Constant) and isinstance(first.value, str) and os.path.basename(first.value) in MATCHERS:
                issues.append((node.lineno, first.value))
        elif isinstance(command, ast.Constant) and isinstance(command.value, str):
            issues.extend((node.lineno + line - 1, word)
                          for line, word in shell_calls(command.value))
    return issues


def source_files(root):
    # A checkout's untracked build products are not maintained source. A
    # distribution archive needs no Git installation or repository metadata.
    try:
        result = subprocess.run(["git", "-C", str(root), "rev-parse", "--show-toplevel"],
                                capture_output=True, universal_newlines=True)
        if result.returncode == 0 and Path(result.stdout.strip()).resolve() == root.resolve():
            result = subprocess.check_output(["git", "-C", str(root), "ls-files", "-z"])
            return [root / p for p in result.decode().split("\0") if p]
    except OSError:
        pass
    files = []
    for directory, dirs, names in os.walk(str(root)):
        dirs[:] = [d for d in dirs if d not in {
            ".git", ".hg", ".svn", ".deps", ".libs", "autom4te.cache", "__pycache__"}
            and not (Path(directory) / d / "config.status").exists()]
        files.extend(Path(directory) / n for n in names)
    return files


def audit(root, documentation=True):
    issues = []
    for path in source_files(root):
        name = path.relative_to(root).as_posix()
        if not documentation and (name.startswith("doc/") or name == "devtools/generate_dox_biblio"):
            continue
        if (name in UPSTREAM or not path.is_file() or path.is_symlink()
                or path.name in {"configure", "aclocal.m4", "libtool"}
                or path.name == "Makefile.in" or path.name.endswith("~")):
            continue
        raw = path.read_bytes()
        if b"\0" in raw:
            continue
        try:
            text = raw.decode("utf-8")
        except UnicodeDecodeError:
            continue
        if SHELL.match(text) or name == "demos/ppl_lpsol/lpsol_test_functions":
            found = shell_calls(text)
        elif path.suffix in (".m4", ".am") or name == "configure.ac":
            found = template_calls(text)
        elif path.suffix == ".py":
            found = python_calls(text)
        else:
            found = []  # Includes Perl's unrelated grep language operator.
        issues.extend("%s:%s: %s" % (name, number, word) for number, word in found)
        if path.name == "Makefile.am":
            tests = re.search(r"^(?:TESTS|TESTS_ENVIRONMENT|LOG_COMPILER)\s*\+?=", text, re.M)
            if tests and not re.search(r"^include .*tests/(?:configured_tools|test_driver)\.am", text, re.M):
                issues.append(name + ": test commands need tests/configured_tools.am")
            if "serial-tests" in text and not re.search(
                    r"^TESTS_ENVIRONMENT\s*=\s*\$\(ppl_configured_grep_environment\)", text, re.M):
                issues.append(name + ": serial test commands need configured matchers")
            if re.search(r"^\t[^\n]*\$\(SHELL\)\s+(?:\"?\$\((?:top_|abs_)*srcdir\))", text, re.M):
                issues.append(name + ": explicit PPL helper commands must use $(ppl_shell)")
    return issues


def self_test():
    bad = ["grep x file\n", "if grep -F x file; then :; fi\n",
           "producer | /bin/grep x\n", "x=`fgrep x file`\n",
           "x=$(egrep x file)\n", "GREP=selected grep x\n",
           "cat >stub <<'EOF'\n#!/bin/sh\ngrep x file\nEOF\n"]
    for text in bad:
        assert shell_calls(text), "missed bare matcher: " + repr(text)
    good = [": \"${GREP:=grep}\"\n$GREP x file\n", "echo 'grep x file'\n",
            "# grep x file\n", "cat >x.cc <<'EOF'\n// grep is data\nEOF\n",
            "cat >stub <<'EOF'\n#!/bin/sh\n$FGREP x file\nEOF\n"]
    for text in good:
        assert not shell_calls(text), "mistook data for a command: " + repr(text)
    assert template_calls("x=`producer | grep VALUE=`\n")
    assert template_calls("result=$(shell grep x file)\n")
    assert python_calls("import subprocess\nsubprocess.run(['grep', 'x'])\n")
    assert not python_calls("message = 'grep x'\n")


if __name__ == "__main__":
    self_test()
    failures = audit(Path(sys.argv[1]).resolve(), "--without-documentation" not in sys.argv[2:])
    for failure in failures:
        print(failure, file=sys.stderr)
    if failures:
        sys.exit(1)
    print("PASS: PPL-owned commands use configured matchers and test environments")

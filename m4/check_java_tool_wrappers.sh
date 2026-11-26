#!/bin/sh
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
# Exercise the complete Java-tool fixture without requiring an installed JDK.
set -eu
command -v autoconf >/dev/null 2>&1 || exit 77
command -v python3 >/dev/null 2>&1 || exit 77
source_directory=$(cd "$srcdir" && pwd)
work=java-tool-wrappers-$$
mkdir "$work"
trap 'rm -rf "$work"' 0
trap 'exit 1' 1 2 3 15
work=$(cd "$work" && pwd)
mkdir "$work/bin"
cat >"$work/bin/javac" <<'JAVAC'
#!/bin/sh
set -eu
case " $* " in *' -g:none '*) ;; *) exit 1 ;; esac
test -f Test.java
printf '%s\n' bytecode >Test.class
JAVAC
cat >"$work/bin/java" <<'JAVA'
#!/bin/sh
set -eu
case " $* " in *' -Dppl.tools.probe=yes '*) ;; *) exit 1 ;; esac
case " $* " in *' -classpath . Test '*) ;; *) exit 1 ;; esac
test -s Test.class
JAVA
chmod +x "$work/bin/java" "$work/bin/javac"
run() {
  name=$1 compiler=$2 runtime=$3
  mkdir "$work/$name"
  printf 'Java-tool wrapper case: %s compiler=%s runtime=%s\n' \
    "$name" "$compiler" "$runtime"
  (
    cd "$work/$name"
    # Bound the whole private process group, including self-exec loops.
    PATH="$work/bin:$PATH" JAVA="$runtime" JAVAC="$compiler" \
      PPL_JAVA_TOOL_OUTER_GUARD=yes srcdir="$source_directory" python3 - \
      "${SHELL:-/bin/sh}" "$source_directory/check_java_tools.sh" <<'PYTHON'
import os
import re
from pathlib import Path
import select
import signal
import subprocess
import sys
import time

# One aggregate deadline incorrectly charges later cases for earlier work.
# Allow 60 seconds per named phase, with a finite overall cap. Only the next
# source-ordered phase can advance the deadline: output alone cannot extend it.
phases = ["autoconf", "configure-explicit", "configure-prefix",
          "configure-compile-fails", "configure-runtime-fails",
          "configure-missing-compiler"]
cases = ["explicit expected=yes", "prefix expected=yes",
         "compile-fails expected=no", "runtime-fails expected=no",
         "missing-compiler expected=no"]
phase_seconds = 60
started = time.monotonic()
absolute_deadline = started + phase_seconds * (len(phases) + 1)
deadline = started + phase_seconds
phase = "setup"
phase_index = case_index = 0
pending = b""
process = subprocess.Popen(sys.argv[1:], start_new_session=True,
                           stdout=subprocess.PIPE)
print("Java-tool child: pid=%s argv=%r phase-limit=%ss overall-limit=%ss" %
      (process.pid, sys.argv[1:], phase_seconds,
       phase_seconds * (len(phases) + 1)), file=sys.stderr, flush=True)
phase_started = started
timed_out = False
try:
    while True:
        remaining = min(deadline, absolute_deadline) - time.monotonic()
        if remaining <= 0:
            raise subprocess.TimeoutExpired(sys.argv[1:], phase_seconds)
        readable, _, _ = select.select([process.stdout], [], [], remaining)
        if not readable:
            raise subprocess.TimeoutExpired(sys.argv[1:], phase_seconds)
        output = os.read(process.stdout.fileno(), 65536)
        if not output:
            result = process.wait(timeout=max(
                0, min(deadline, absolute_deadline) - time.monotonic()))
            break
        sys.stdout.buffer.write(output)
        sys.stdout.buffer.flush()
        pending += output
        while b"\n" in pending:
            line, pending = pending.split(b"\n", 1)
            if line.startswith(b"Java-tool phase: "):
                name = line.split()[2].decode("ascii")
                if phase_index == len(phases) or name != phases[phase_index]:
                    raise RuntimeError("unexpected Java-tool phase: " + name)
                now = time.monotonic()
                print("Java-tool guard: phase=%s elapsed=%.3fs" %
                      (name, now - started), file=sys.stderr, flush=True)
                print("Java-tool previous phase: %s duration=%.3fs" %
                      (phase, now - phase_started), file=sys.stderr, flush=True)
                phase_started = now
                phase = name
                phase_index += 1
                deadline = min(now + phase_seconds, absolute_deadline)
            elif line.startswith(b"PASS: Java-tool case "):
                case = line[len(b"PASS: Java-tool case "):].decode("ascii")
                if case_index == len(cases) or case != cases[case_index]:
                    raise RuntimeError("unexpected Java-tool case: " + case)
                case_index += 1
        if len(pending) > 65536:
            raise RuntimeError("overlong Java-tool fixture output line")
    if result == 0 and (phase_index != len(phases) or case_index != len(cases)):
        raise RuntimeError("incomplete Java-tool phase/case ledger")
except (subprocess.TimeoutExpired, RuntimeError) as error:
    timed_out = isinstance(error, subprocess.TimeoutExpired)
    print("Java-tool guard failed: phase=%s elapsed=%.3fs reason=%s" %
          (phase, time.monotonic() - started, error), file=sys.stderr, flush=True)
    print("Java-tool failed phase duration: %.3fs" %
          (time.monotonic() - phase_started), file=sys.stderr, flush=True)
    try:
        os.killpg(process.pid, signal.SIGTERM)
    except ProcessLookupError:
        pass
    try:
        process.wait(timeout=5)
    except subprocess.TimeoutExpired:
        os.killpg(process.pid, signal.SIGKILL)
        process.wait()
    result = 1
if result:
    # The inner failure trap leaves files for this snapshot. Terminate at the
    # original deadline before reading logs; the outer trap removes them last.
    print("Java-tool failure: private log snapshot follows", file=sys.stderr,
          flush=True)
    remaining = 1024 * 1024
    # AIX reports configure[N]; other shells report configure: line N.
    # Preserve the corresponding generated source before the outer cleanup.
    # Bound log reads, source reads, line references and printed context.
    for root in sorted(Path.cwd().glob("java-tools-*")):
        source = root / "configure"
        references = set()
        for log in sorted(root.glob("*/configure.log")):
            try:
                with log.open("rb") as stream:
                    stream.seek(0, os.SEEK_END)
                    stream.seek(max(0, stream.tell() - 65536))
                    tail = stream.read(65536)
                references.update(int(n) for n in re.findall(
                    rb"configure(?:\[|: line )(\d+)", tail))
            except OSError as error:
                print("Java-tool source reference: %s" % error, file=sys.stderr)
        try:
            with source.open("rb") as stream:
                raw = stream.read(1024 * 1024 + 1)
            print("Java-tool generated source: %s bytes-read=%s truncated=%s" %
                  (source, len(raw), len(raw) > 1024 * 1024), file=sys.stderr)
            # No reported line is a localization gap, not a successful probe.
            if not references:
                print("Java-tool generated source: no configure line reference",
                      file=sys.stderr)
            lines = raw[:1024 * 1024].splitlines()
            for number in sorted(references)[:8]:
                print("Java-tool configure source context: line %s" % number,
                      file=sys.stderr)
                for index in range(max(0, number - 13), min(len(lines), number + 12)):
                    row = ("%s: " % (index + 1)).encode() + lines[index][:1024] + b"\n"
                    if len(row) > remaining:
                        break
                    remaining -= len(row)
                    print(row.decode("utf-8", errors="replace"), end="",
                          file=sys.stderr)
        except OSError as error:
            print("Java-tool generated source: %s" % error, file=sys.stderr)
    for path in sorted(Path.cwd().glob("java-tools-*/**/*")):
        if path.name not in {"autoconf.log", "configure.log", "config.log",
                             "tools.log", "result"} or not path.is_file():
            continue
        if remaining <= 0:
            print("Java-tool failure snapshot truncated", file=sys.stderr)
            break
        try:
            with path.open("rb") as stream:
                stream.seek(0, os.SEEK_END)
                size = stream.tell()
                count = min(size, 65536, remaining)
                stream.seek(size - count)
                data = stream.read(count)
            remaining -= len(data)
            print("--- %s (last %s of %s bytes) ---" % (path, len(data), size),
                  file=sys.stderr)
            print(data.decode("utf-8", errors="replace"), file=sys.stderr,
                  flush=True)
        except OSError as error:
            print("Java-tool snapshot: %s: %s" % (path, error), file=sys.stderr)
if timed_out:
    sys.exit("Java-tool wrapper fixture timed out")
sys.exit(result)
PYTHON
  )
  printf 'PASS: Java-tool wrappers %s\n' "$name"
}
run bare-names javac java
run absolute-paths "$work/bin/javac" "$work/bin/java"

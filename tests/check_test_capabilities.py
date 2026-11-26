#!/usr/bin/env python3
# Audit native test capabilities and their Automake execution paths.
# Copyright (C) 2026 BUGSENG srl (http://bugseng.com)
# Distributed under the GNU Affero General Public License, version 3 only.
# This conservative inventory is not a C++ preprocessor or proof of register
# liveness. Both conditional branches are included. Ignore the generic test
# harness catch, but retain test-authored throw/catch and fixture includes.
from pathlib import Path
import itertools
import json
import re
import subprocess
import shutil
import os
import sys
import tempfile

root = Path(__file__).resolve().parents[1]
TEST_ROOTS = ('tests', 'interfaces', 'demos', 'doc', 'm4')
CXX_SUFFIXES = ('.cc', '.cxx', '.hh', '.h', '.hpp')
HARNESS = {'tests/ppl_test.hh', 'tests/ppl_test.cc'}


def clean(text):
    """Remove comments and literals before looking for native operations."""
    tokens = (r'//[^\n]*|/\*.*?\*/|R"([^ ()\\\t\r\n]*)\(.*?\)\1"|'
              r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'')
    return re.sub(tokens, lambda match: '\n' * match[0].count('\n'),
                  text, flags=re.S)


def variables(path):
    """Union conditional assignments; do not execute make or its recipes."""
    text = re.sub(r'\\\n', ' ', path.read_text())
    result = {}
    for line in text.splitlines():
        match = re.match(r'^([A-Za-z_][\w]*)\s*(?:\+|:|\?)?=\s*(.*)', line)
        if match:
            result.setdefault(match[1], []).append(match[2].split('#')[0])
    return result


def expand(values, key, seen=()):
    if key in seen:
        return ''
    text = ' '.join(values.get(key, []))
    return re.sub(r'\$\((\w+)\)|\$\{(\w+)\}',
                  lambda match: expand(values, match[1] or match[2],
                                       seen + (key,)), text)


def closure(files):
    """Follow test-owned quoted includes, including cross-directory fixtures.

    Production headers and the generic harness are deliberately not used as
    evidence that a test intentionally exercises exception recovery. Otherwise
    nearly every numerical test would acquire a spurious requirement.
    """
    seen = set()
    todo = list(files)
    while todo:
        path = todo.pop()
        if not path.is_file() or path in seen:
            continue
        relative = path.relative_to(root).as_posix()
        if relative in HARNESS or path.relative_to(root).parts[0] not in TEST_ROOTS[:3]:
            continue
        seen.add(path)
        if path.suffix not in CXX_SUFFIXES + ('.c',):
            continue
        includes = re.findall(r'^\s*#\s*include\s*"([^"]+)"',
                              path.read_text(errors='replace'), re.M)
        for include in includes:
            for candidate in (path.parent / include, root / 'tests' / include):
                candidate = candidate.resolve()
                try:
                    parts = candidate.relative_to(root).parts
                except ValueError:
                    continue
                if candidate.is_file() and parts[0] in TEST_ROOTS[:3]:
                    todo.append(candidate)
                    break
    return sorted(seen)


def inventory():
    rows = []
    for makefile in sorted(root.rglob('Makefile.am')):
        if makefile.relative_to(root).parts[0] not in TEST_ROOTS:
            continue
        values = variables(makefile)
        programs = expand(values, 'check_PROGRAMS')
        if '$' in programs:
            raise AssertionError('unresolved check_PROGRAMS: ' + str(makefile))
        for name in sorted(set(programs.split())):
            if not re.fullmatch('[A-Za-z0-9_.+-]+', name):
                raise AssertionError('unrecognized check_PROGRAMS token: ' + name)
            key = re.sub('[^A-Za-z0-9_]', '_', name)
            source_values = dict(values, top_srcdir=[str(root)],
                                 srcdir=[str(makefile.parent)])
            sources = expand(source_values, key + '_SOURCES').split()
            if not sources:
                sources = [name + '.cc']
            sources = [(makefile.parent / item).resolve() for item in sources
                       if '$' not in item and '@' not in item]
            sources = [path for path in sources
                       if path.suffix in CXX_SUFFIXES and path.is_file()]
            if not sources:
                continue  # C, OCaml and generated-language programs are separate.
            dependencies = closure(sources)
            exceptions = []
            allocations = []
            for path in dependencies:
                text = clean(path.read_text(errors='replace'))
                relative = path.relative_to(root).as_posix()
                # DO_TEST_* variants may deliberately accept an overflow or
                # exception caught by ppl_test.hh. Plain DO_TEST only reports
                # unexpected exceptions as failures and is not a requirement.
                if (re.search(r'\bcatch\s*\(|\bthrow\s+(?!\()', text) or
                        re.search(r'\b(?:DO_TEST_[A-Z0-9_]+|COND_DO_TEST[A-Z0-9_]*)\s*\(', text)):
                    exceptions.append(relative)
                # Calls, placement-new and class-qualified allocation functions
                # are not evidence of a global replacement allocator.
                if re.search(r'(?<![:\w])operator\s+new\s*(?:\[\s*\])?'
                             r'\s*\([^;{}]*\)\s*\{', text):
                    allocations.append(relative)
            ldadd = expand(values, key + '_LDADD' if key + '_LDADD' in values
                           else 'LDADD')
            flags = expand(values, key + '_LDFLAGS') + ' ' + expand(values, 'AM_LDFLAGS')
            mode = ('static' if '-static' in flags.split() else
                    'shared-possible' if 'libppl' in ldadd else 'local')
            rows.append(dict(
                id=(makefile.parent.relative_to(root) / name).as_posix(),
                sources=[path.relative_to(root).as_posix() for path in sources],
                exception_evidence=exceptions, allocation_evidence=allocations,
                link_mode=mode, ldadd=ldadd,
                dependencies=[path.relative_to(root).as_posix()
                              for path in dependencies]))
    return rows


# The JNI fixtures run through Java, rather than a check_PROGRAMS executable.
# Allocation injection is separately conditioned inside the Java test launcher:
# its non-injection branches still execute, so do not gate the entire test on
# executable replacement-new interposition.
JNI = {
    'interfaces/Java/tests/check_jni_utf_chars.sh': 'jni_utf_chars_test.cc',
    'interfaces/Java/tests/check_native_publication.sh': 'jni_native_publication_test.cc',
}

def requirements():
    rows = inventory()
    for identity, source in JNI.items():
        rows.append(dict(id=identity, sources=['interfaces/Java/tests/' + source],
                         exception_evidence=['interfaces/Java/tests/' + source],
                         allocation_evidence=[], link_mode='JNI-conditional-injection'))
    return sorted(rows, key=lambda row: row['id'])

def manifest(rows):
    lines = ['# Test identity (relative to the source root)\tvector-unwind\tshared-new',
             '# Generated by check_test_capabilities.py --write-inventory.',
             '# Review source/include and link-mode changes; see README.configure.md.']
    for row in rows:
        lines.append('{}\t{}\t{}'.format(
            row['id'], 'yes' if row['exception_evidence'] else 'no',
            'yes' if row['allocation_evidence'] and row['link_mode'] == 'shared-possible' else 'no'))
    return '\n'.join(lines) + '\n'

def verify_scope(scope):
    text = (root / scope / 'Makefile.am').read_text()
    serial = 'AUTOMAKE_OPTIONS = serial-tests' in text
    include = 'test_capabilities.am' if serial else 'test_driver.am'
    directive = 'include $(top_srcdir)/tests/' + include
    if directive not in text.splitlines():
        raise AssertionError('capability driver missing: ' + scope)
    if not serial and 'include $(top_srcdir)/tests/test_capabilities.am' in text.splitlines():
        raise AssertionError('duplicate LOG_COMPILER gate: ' + scope)
    if serial:
        if re.search(r'^TESTS_ENVIRONMENT\s*=', text, re.M):
            raise AssertionError('serial TESTS_ENVIRONMENT overrides gate: ' + scope)
        runner = root / scope / 'run_tests.sh'
        if runner.is_file() and 'TESTS_ENVIRONMENT=' in runner.read_text():
            raise AssertionError('recursive profile overrides capability gate: ' + scope)


def verify_wiring(rows):
    for scope in sorted({str(Path(row['id']).parent) for row in rows}):
        verify_scope(scope)
    # A new native test module must acquire an explicit execution route,
    # rather than silently living outside the check_PROGRAMS inventory.
    represented = {source for row in rows for source in row['sources']}
    for makefile in sorted(root.rglob('Makefile.am')):
        values = variables(makefile)
        for library in expand(values, 'check_LTLIBRARIES').split():
            key = re.sub('[^A-Za-z0-9_]', '_', library)
            for source in expand(values, key + '_SOURCES').split():
                path = (makefile.parent / source).resolve()
                if path.is_file() and path.suffix in CXX_SUFFIXES:
                    text = clean(path.read_text(errors='replace'))
                    if re.search(r'\bcatch\s*\(|\bthrow\s+(?!\()', text):
                        if path.relative_to(root).as_posix() not in represented:
                            raise AssertionError('native module has no capability route: ' + source)
    java = (root / 'interfaces/Java/tests/Makefile.am').read_text()
    for identity in JNI:
        if Path(identity).name not in expand(variables(root / 'interfaces/Java/tests/Makefile.am'), 'TESTS').split():
            raise AssertionError('JNI fixture not in Automake TESTS: ' + identity)
    for line in java.splitlines():
        if line.startswith('check-local:') and any(name in line for name in ('check-jni-utf-chars', 'check-native-publication')):
            raise AssertionError('JNI fixture bypasses Automake result recording')
    driver = (root / 'tests/test_driver.am').read_text()
    if 'AWK="$(AWK)"' not in driver or 'AWK="$(AWK)"' not in (root/'tests/test_capabilities.am').read_text():
        raise AssertionError('configured awk was not forwarded to capability gates')
    if 'tests/ppl_capability_driver.sh' not in driver:
        raise AssertionError('common parallel driver bypasses capabilities')
    if 'tests/ppl_serial_capabilities.sh' not in (root / 'tests/test_capabilities.am').read_text():
        raise AssertionError('common serial driver bypasses capabilities')
    # This interpreter is required by OCaml; the outer LOG_DRIVER must retain it.
    ocaml = (root / 'interfaces/OCaml/tests/Makefile.am').read_text()
    if 'LOG_COMPILER = $(LIBTOOL) $(AM_V_lt) --mode=execute $(PPL_DLOPEN)' not in ocaml:
        raise AssertionError('OCaml loader command changed')


def run_regressions():
    global root
    helper = root / 'tests/ppl_test_capabilities.sh'
    adapter = root / 'tests/ppl_capability_driver.sh'
    serial = root / 'tests/ppl_serial_capabilities.sh'
    with tempfile.TemporaryDirectory(prefix='ppl capabilities ') as tmp:
        work = Path(tmp)
        table = work / 'test-capabilities.tsv'
        table.write_text('one/same yes no\ntwo/same no yes\nboth/same yes yes\nplain/same no no\n')
        child = work / 'child with spaces'
        child.write_text('#!/bin/sh\nprintf "<%s>\\n" "$@"\nexit "$1"\n')
        def call(u, a, identity, status=0, table_path=table):
            return subprocess.run(['sh', str(helper), u, a, str(table_path), identity,
                                   '--', 'sh', str(child), str(status), '', 'a b', '$(no-eval);*'],
                                  capture_output=True, text=True)
        for u, a, identity in itertools.product(('yes', 'no', 'unknown', 'not-needed'),
                                               ('yes', 'no', 'unknown', 'not-needed'),
                                               ('one/same', 'two/same', 'both/same', 'plain/same')):
            expected = 77 if ((identity in ('one/same','both/same') and u in ('no','unknown')) or
                              (identity in ('two/same','both/same') and a in ('no','unknown'))) else 0
            result = call(u, a, identity)
            assert result.returncode == expected, (u, a, identity, result)
            if expected == 77:
                assert '<0>' not in result.stdout and 'SKIP:' in result.stdout
            else:
                assert '<>\n<a b>\n<$(no-eval);*>\n' in result.stdout
        for identity in ('one/same', 'two/same', 'both/same', 'plain/same'):
            for status in (1, 77, 99, 124):
                assert call('yes', 'yes', identity, status).returncode == status
        assert call('no', 'invalid', 'one/same').returncode == 99
        assert call('invalid', 'no', 'two/same').returncode == 99
        # The runtime parser must use configure's selected awk, including a
        # path containing spaces, rather than Solaris's legacy bare awk.
        selected_awk = work/'selected awk'
        marker = work/'selected-awk-ran'
        selected_awk.write_text('#!/bin/sh\necho used > "$PPL_AWK_MARKER"\n'
                                'exec "$PPL_REAL_AWK" "$@"\n')
        selected_awk.chmod(0o755)
        configured_awk = os.environ.get('AWK') or 'awk'
        real_awk = shutil.which(configured_awk) or configured_awk
        trap_path = work/'bare-tool-trap'
        trap_path.mkdir()
        (trap_path/'awk').write_text('#!/bin/sh\nexit 66\n')
        (trap_path/'awk').chmod(0o755)
        result = subprocess.run(
            ['sh', str(helper), 'yes', 'yes', str(table), 'plain/same',
             '--', 'sh', str(child), '0'], capture_output=True, text=True,
            env=dict(os.environ, AWK=str(selected_awk), PPL_AWK_MARKER=str(marker),
                     PPL_REAL_AWK=real_awk,
                     PATH=str(trap_path)+os.pathsep+os.environ.get('PATH','')))
        assert result.returncode == 0 and marker.read_text().strip() == 'used'
        assert call('yes', 'yes', 'plain/same', table_path=work/'missing').returncode == 99
        table.write_text('plain/same no no\nplain/same no no\n')
        assert call('yes', 'yes', 'plain/same').returncode == 99
        table.write_text('plain/same maybe no\n')
        assert call('yes', 'yes', 'plain/same').returncode == 99
        table.write_text('one/same yes no\ntwo/same no yes\nboth/same yes yes\nplain/same no no\n')
        # Exercise real Automake metadata, interpreter ordering, noisy mode,
        # executable suffixes and every child result, through both adapters.
        for u, a, scope, status, xfail in itertools.product(('yes','no','unknown'),
                                                   ('yes','no','unknown'),
                                                   ('one','two','both','plain'), (0,1,77,99,124), ('no','yes')):
            expected_skip = (scope in ('one','both') and u != 'yes') or (scope in ('two','both') and a != 'yes')
            expected = ('SKIP' if expected_skip or status == 77 else 'ERROR' if status == 99
                        else ('XPASS' if xfail == 'yes' else 'PASS') if status == 0
                        else 'XFAIL' if xfail == 'yes' else 'FAIL')
            # The source-tests directory contains the production guard and
            # fixture manifest; the driver must not drop its child interpreter.
            for name in ('ppl_test_capabilities.sh','ppl_test_driver.sh'):
                (work/name).write_bytes((root/'tests'/name).read_bytes())
            command = ['sh', str(adapter), str(work), scope, u, a, '.exe',
                       'sh', str(work/'ppl_test_driver.sh'), 'sh', str(root/'test-driver'),
                       '--test-name', 'same.exe', '--log-file', str(work/'test log'),
                       '--trs-file', str(work/'test.trs'), '--expect-failure', xfail,
                       '--color-tests', 'no', '--enable-hard-errors', 'yes',
                       '--', 'sh', str(child), str(status), '', 'a b']
            result = subprocess.run(command, capture_output=True, text=True,
                                    env=dict(os.environ, PPL_NOISY_TESTS=''))
            assert result.returncode == 0, result
            assert ':test-result: '+expected in (work/'test.trs').read_text(), (command, (work/'test.trs').read_text())
            if expected_skip:
                assert '<'+str(status)+'>' not in (work/'test log').read_text()
        # The serial adapter uses the executable identity, not an interpreter
        # or make automatic variable; preserve .exe and space-containing paths.
        executable = work/'same.exe'
        executable.write_text('#!/bin/sh\nexit "$PPL_CAPABILITY_FIXTURE_STATUS"\n'); executable.chmod(0o755)
        for u in ('yes','no','unknown','not-needed'):
            for status in (0,1,77,99,124):
                result = subprocess.run(['sh',str(serial),'sh',u,'yes',str(table),'one','.exe','--','sh',str(executable)], capture_output=True, text=True, env=dict(os.environ, PPL_CAPABILITY_FIXTURE_STATUS=str(status)))
                assert result.returncode == (77 if u in ('no','unknown') else status)
        # Detection controls: adding an indirect exception dependency or
        # replacement allocator changes the derived requirements; renaming a
        # same-basename program does not borrow another directory's record.
        saved_root = root
        try:
            root = (work/'tree').resolve()
            (root/'tests/new').mkdir(parents=True)
            am = root/'tests/new/Makefile.am'
            am.write_text('include $(top_srcdir)/tests/test_driver.am\ncheck_PROGRAMS = new1\nnew1_SOURCES = new1.cc\n')
            (root/'tests/new/new1.cc').write_text('#include "indirect.hh"\nint main() {}\n')
            h = root/'tests/new/indirect.hh'
            h.write_text('inline void f() {}\n')
            before = manifest(inventory())
            h.write_text('DO_TEST_F8(expected_overflow);\n')
            assert manifest(inventory()) != before
            h.write_text('inline void f() { throw 1; }\n')
            assert manifest(inventory()) != before
            am.write_text(am.read_text()+'LDADD = $(top_builddir)/src/libppl.la\n')
            before = manifest(inventory())
            h.write_text('void* operator new(unsigned long n) { throw 1; }\n')
            assert manifest(inventory()) != before
            am.write_text(am.read_text()+'new1_LDFLAGS = -static\n')
            assert '\tyes\tno\n' in manifest(inventory())
            verify_scope('tests/new')
            am.write_text(am.read_text().replace('include $(top_srcdir)/tests/test_driver.am\n', ''))
            try:
                verify_scope('tests/new')
            except AssertionError:
                pass
            else:
                raise AssertionError('missing driver was not detected')
            am.write_text('AUTOMAKE_OPTIONS = serial-tests\n'
                          'include $(top_srcdir)/tests/test_capabilities.am\n'
                          'TESTS_ENVIRONMENT = bypass\n')
            try:
                verify_scope('tests/new')
            except AssertionError:
                pass
            else:
                raise AssertionError('serial environment override was not detected')
            am.write_text('AUTOMAKE_OPTIONS = serial-tests\n'
                          'include $(top_srcdir)/tests/test_capabilities.am\n')
            (root/'tests/new/run_tests.sh').write_text('make check TESTS_ENVIRONMENT=override\n')
            try:
                verify_scope('tests/new')
            except AssertionError:
                pass
            else:
                raise AssertionError('recursive profile bypass was not detected')


        finally:
            root = saved_root


def profile_regressions():
    """Run all four real profile drivers against an argument-recording make.

    The stub does not compile or run numerical programs. It verifies recursive
    argument routing, checker preservation and fail-fast behavior independently
    of the textual wiring check.
    """
    with tempfile.TemporaryDirectory(prefix='ppl-profile-routes-') as tmp:
        work = Path(tmp).resolve()
        launcher = work / 'fake-make'
        launcher.write_text('#!/bin/sh\nexec "$PPL_PROFILE_PYTHON" '
                            '"$PPL_PROFILE_STUB" "$@"\n')
        launcher.chmod(0o755)
        stub = work / 'make.py'
        stub.write_text('''import json, os, sys
args = sys.argv[1:]
if args[-1] == 'print_INSTANCES':
    print(os.environ['PPL_PROFILE_INSTANCES'])
elif args[-1] == 'print_check_PROGRAMS':
    print('first1 second1')
elif args[0] == 'check':
    assert not any(x.startswith('TESTS_ENVIRONMENT=') for x in args)
    expected = os.environ['PPL_PROFILE_CHECKER']
    actual = [x for x in args if x.startswith('CHECKER=')]
    assert actual == ([] if expected == 'UNSET' else ['CHECKER=' + expected])
    assert 'TESTS=first1 second1' in args
    assert any(x.startswith('TEST_CPPFLAGS=') for x in args)
    with open(os.environ['PPL_PROFILE_LOG'], 'a') as log:
        log.write(json.dumps(args) + '\\n')
    sys.exit(int(os.environ['PPL_PROFILE_STATUS']))
elif args[0] != 'clean':
    raise AssertionError(args)
if args[-1] == os.environ['PPL_PROFILE_FAIL_TARGET']:
    sys.exit(7)
''')
        scopes = ('BD_Shape', 'Box', 'Concrete_Expression', 'Octagonal_Shape')

        def run_profile(scope, status=0, checker='UNSET', fail_target='', dirty=False):
            log = work / 'calls.jsonl'
            if log.exists():
                log.unlink()
            marker = work / 'dirty_marker'
            if dirty:
                marker.touch()
            env = dict(os.environ, MAKE='./fake-make',
                       PPL_PROFILE_PYTHON=sys.executable,
                       PPL_PROFILE_STUB=str(stub), PPL_PROFILE_LOG=str(log),
                       PPL_PROFILE_STATUS=str(status), PPL_PROFILE_CHECKER=checker,
                       PPL_PROFILE_FAIL_TARGET=fail_target,
                       PPL_BD_COMPILE_EVIDENCE='0',
                       PPL_PROFILE_INSTANCES=(
                           'IEEE754_SINGLE/IEEE754_DOUBLE IEEE754_DOUBLE/IEEE754_QUAD'
                           if scope == 'Concrete_Expression' else 'mpq_class int8_t'))
            env.pop('CHECKER', None)
            if checker != 'UNSET':
                env['CHECKER'] = checker
            result = subprocess.run(['sh', str(root/'tests'/scope/'run_tests.sh')],
                                    cwd=work, env=env, capture_output=True, text=True)
            calls = log.read_text().splitlines() if log.exists() else []
            # A failed profile can leave its marker for the next actual run.
            # Each fixture starts independently.
            dirty_after = marker.exists()
            if dirty_after:
                marker.unlink()
            return result, calls, dirty_after

        for scope, status, checker in itertools.product(
                scopes, (0, 1), ('UNSET', '', 'env CHECKER_TOKEN=a b')):
            result, calls, dirty_after = run_profile(scope, status, checker)
            assert result.returncode == status, (scope, status, checker, result)
            assert len(calls) == (2 if status == 0 else 1), (scope, calls)
            assert dirty_after == (status != 0), (scope, status, dirty_after)

        # A failed query can emit a partial list. In that case no test should
        # run, even though the query produced nonempty output.
        for scope in scopes:
            for target, dirty, expected_checks, expected_dirty in (
                    ('print_INSTANCES', False, 0, False),
                    ('print_check_PROGRAMS', False, 0, False),
                    ('clean', True, 0, True),
                    ('clean', False, 1, True)):
                result, calls, dirty_after = run_profile(
                    scope, fail_target=target, dirty=dirty)
                assert result.returncode == 7, (scope, target, dirty, result)
                assert len(calls) == expected_checks, (scope, target, dirty, calls)
                assert dirty_after == expected_dirty, (scope, target, dirty, dirty_after)


def main():
    rows = requirements()
    expected = manifest(rows)
    if '--write-inventory' in sys.argv:
        (root/'tests/test-capabilities.tsv').write_text(expected)
        return
    actual = (root/'tests/test-capabilities.tsv').read_text()
    if actual != expected:
        raise AssertionError('stale test capability inventory; review dependencies and regenerate with --write-inventory')
    verify_wiring(rows)
    if '--inventory-json' in sys.argv:
        print(json.dumps(rows, indent=2))
        return
    run_regressions()
    profile_regressions()
    print('PASS: whole-tree capability inventory, driver wiring and result-preservation controls')

if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('capability regressions require Python assertions enabled')
    main()

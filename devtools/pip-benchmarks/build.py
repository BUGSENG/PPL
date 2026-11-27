#!/usr/bin/env python3
# Copyright (C) 2026 BUGSENG srl (https://bugseng.com)
# GNU Affero General Public License, version 3 only; WITHOUT ANY WARRANTY.
# See <https://www.gnu.org/licenses/>.
"""Explicit opt-in development build; never installs/downloads a dependency."""
from pathlib import Path
import argparse,datetime,hashlib,json,os,resource,signal,subprocess,sys,time
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--ppl-source',type=Path,required=True);p.add_argument('--ppl-build',type=Path,required=True)
p.add_argument('--gmp-prefix',type=Path,required=True);p.add_argument('--cxx',default='c++')
p.add_argument('--piplib-prefix',type=Path);p.add_argument('--isl-prefix',type=Path)
p.add_argument('--output',type=Path,required=True);p.add_argument('--test-source',type=Path)
a=p.parse_args();here=Path(__file__).resolve().parent
for key in ('ppl_source','ppl_build','gmp_prefix','piplib_prefix','isl_prefix','output','test_source'):
 value=getattr(a,key)
 if value is not None:setattr(a,key,value.resolve())
if a.output.exists():raise SystemExit('output exists; use a new build output')
a.output.parent.mkdir(parents=True,exist_ok=True)
source=a.test_source if a.test_source is not None else here/'phase_driver.cc'
command=[a.cxx,'-std=c++20','-O2','-g','-DNDEBUG','-DPPL_PIPS_DEMO_SOURCE="'+str(a.ppl_source/'demos/ppl_pips/ppl_pips.cc')+'"']
for directory in [a.ppl_build,a.ppl_build/'src',a.ppl_source/'src',a.ppl_source,a.ppl_source/'utils',here,a.gmp_prefix/'include']:command+=['-I'+str(directory)]
libs=[a.ppl_build/'src/.libs/libppl.a',a.ppl_build/'utils/libppl_utils.a']
for prefix,macro,library in [(a.piplib_prefix,'PIP_PHASE_HAVE_PIPLIB','libpiplib_gmp.a'),(a.isl_prefix,'PIP_PHASE_HAVE_ISL','libisl.a')]:
 if prefix is not None:
  command+=['-D'+macro,'-I'+str(prefix/'include')];libs.append(prefix/'lib'/library)
libs+=[a.gmp_prefix/'lib/libgmpxx.a',a.gmp_prefix/'lib/libgmp.a']
for lib in libs:
 if not lib.is_file():raise SystemExit('missing requested static library: '+str(lib))
if a.test_source is not None:command += ['-DPPL_TEST_ALLOCATION_HEADER=\"'+str(a.ppl_source/'tests/throw_on_allocation.hh')+'\"']
command += [str(source),*map(str,libs),'-o',str(a.output)]
record_path=a.output.with_suffix(a.output.suffix+'.build.json');stdout=a.output.with_suffix(a.output.suffix+'.build.stdout');stderr=a.output.with_suffix(a.output.suffix+'.build.stderr')
for path in [record_path,stdout,stderr]:
 if path.exists():raise SystemExit('build evidence exists; use a new output stem: '+str(path))
sha=lambda path:hashlib.sha256(Path(path).read_bytes()).hexdigest()
record={'state':'building','argv':command,'source_sha256':{str(path):sha(path)for path in [source,here/'phase_driver.cc',here/'canonical_parser.hh']},'libraries_sha256':{str(path):sha(path)for path in libs},'started_at':datetime.datetime.now(datetime.timezone.utc).isoformat(),'cpu_soft_seconds':60,'cpu_hard_seconds':61,'wall_seconds_limit':120}
def write():record_path.write_text(json.dumps(record,indent=2)+'\n')
env=os.environ.copy()
for key in ['LD_LIBRARY_PATH','LD_PRELOAD','DYLD_LIBRARY_PATH','DYLD_INSERT_LIBRARIES','LLVM_PROFILE_FILE','CPATH','CPLUS_INCLUDE_PATH','LIBRARY_PATH','CFLAGS','CXXFLAGS','CPPFLAGS','LDFLAGS','LIBS']:env.pop(key,None)
env.update(LC_ALL='C',PYTHONDONTWRITEBYTECODE='1')
def limits():resource.setrlimit(resource.RLIMIT_CPU,(60,61));resource.setrlimit(resource.RLIMIT_CORE,(0,0))
write();started=time.monotonic();proc=None
try:
 with stdout.open('wb')as so,stderr.open('wb')as se:
  proc=subprocess.Popen(command,stdout=so,stderr=se,stdin=subprocess.DEVNULL,env=env,start_new_session=True,preexec_fn=limits)
  record['pid']=proc.pid;write()
  try:status=proc.wait(timeout=120)
  except BaseException:
   try:os.killpg(proc.pid,signal.SIGKILL)
   except ProcessLookupError:pass
   proc.wait();raise
 record.update(state='complete'if status==0 else'failed',status=status,output_sha256=sha(a.output)if a.output.is_file()else None)
 if status:raise RuntimeError('adapter compile failed; see '+str(stderr))
except BaseException as error:record.update(state='failed',error=repr(error));raise
finally:
 record.update(finished_at=datetime.datetime.now(datetime.timezone.utc).isoformat(),wall_seconds=time.monotonic()-started,own_child_reaped=proc is None or proc.returncode is not None);write()
print(json.dumps({'state':record['state'],'output':str(a.output),'sha256':record['output_sha256']}))

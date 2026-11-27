#!/usr/bin/env python3
# Copyright (C) 2026 BUGSENG srl (https://bugseng.com)
# GNU Affero General Public License, version 3 only; WITHOUT ANY WARRANTY.
# See <https://www.gnu.org/licenses/>.
"""Bounded correctness/control runs for one optional adapter build; no timing rank."""
from pathlib import Path
import argparse,datetime,hashlib,json,math,os,resource,signal,subprocess,time
p=argparse.ArgumentParser(description=__doc__);p.add_argument('--driver',type=Path,required=True);p.add_argument('--output',type=Path,required=True);p.add_argument('--native-controls',type=Path);a=p.parse_args();a.driver=a.driver.resolve();a.output=a.output.resolve();a.output.mkdir();records=[];checks=0;sha=lambda p:hashlib.sha256(Path(p).read_bytes()).hexdigest()
state={'state':'running','scope':'Bounded native adapter controls only; no statistical timings or performance assertions','driver':str(a.driver),'driver_sha256':sha(a.driver),'records':records,'started_at':datetime.datetime.now(datetime.timezone.utc).isoformat()}
def save():
 q=a.output/'receipt.json';q.write_text(json.dumps(state,indent=2,allow_nan=False)+'\n')
def require(condition,message):
 global checks
 if not condition:raise AssertionError(message)
 checks+=1
def limits():resource.setrlimit(resource.RLIMIT_CPU,(4,5));resource.setrlimit(resource.RLIMIT_CORE,(0,0))
def call(args,good=True,binary=None):
 argv=[str(binary or a.driver),*map(str,args)];stem=a.output/('command-%03d'%len(records));out=stem.with_suffix('.stdout');err=stem.with_suffix('.stderr');r={'argv':argv,'expected_success':good,'cpu_soft_seconds':4,'cpu_hard_seconds':5,'wall_limit_seconds':30};records.append(r);save();env=os.environ.copy()
 for k in['LLVM_PROFILE_FILE','DYLD_LIBRARY_PATH','DYLD_INSERT_LIBRARIES','LD_LIBRARY_PATH','LD_PRELOAD']:env.pop(k,None)
 env.update(LC_ALL='C',PYTHONDONTWRITEBYTECODE='1');start=time.monotonic();proc=None
 with out.open('wb')as so,err.open('wb')as se:
  proc=subprocess.Popen(argv,stdin=subprocess.DEVNULL,stdout=so,stderr=se,env=env,start_new_session=True,preexec_fn=limits)
  try:status=proc.wait(timeout=30)
  except BaseException:
   try:os.killpg(proc.pid,signal.SIGKILL)
   except ProcessLookupError:pass
   proc.wait();raise
 residual=False
 try:os.killpg(proc.pid,0)
 except ProcessLookupError:pass
 else:residual=True;os.killpg(proc.pid,signal.SIGKILL)
 r.update(status=status,residual_group=residual,wall_seconds=time.monotonic()-start,stdout=str(out),stderr=str(err),stdout_sha256=sha(out),stderr_sha256=sha(err),own_child_reaped=proc.returncode is not None);save()
 require((status==0)==good and not residual,'unexpected bounded native outcome '+repr(r))
 return json.loads(out.read_text())if good else None

def fnv(data):
 h=14695981039346656037
 for x in data:h=((h^x)*1099511628211)&((1<<64)-1)
 return str(h)
def metric(value,name,intervals):
 m=value[name];require(all(type(m[k])is int and m[k]>=0 for k in['cpu_ns','user_us','system_us','intervals']),'bad raw metric');require(m['cpu_ns']==1000*(m['user_us']+m['system_us'])and m['intervals']==intervals,'bad RU scaling/interval count')
fixtures={'ceiling.poly':'0 3\n-1\n1 4\n1 2 -1 0\n','coupled.poly':'0 3\n-1\n1 5\n1 1 1 -1 0\n','equality.poly':'1 3\n1 1 -1\n-1\n1 4\n0 1 -1 1\n','infeasible.poly':'0 2\n-1\n1 3\n1 0 -1\n','empty-context.poly':'1 3\n1 -1 -1\n-1\n0 4\n','large-integer.poly':'0 3\n-1\n1 4\n1 123456789012345678901234567890123456789 -1 0\n','ceiling.pip':'((control) 1 1 1 0 -1 1 (#[2 0 -1]) () )\n'}
try:
 for name,text in fixtures.items():(a.output/name).write_text(text)
 engines=call(['--list-backends'])['available_backends'];require(engines[0]=='ppl' and len(engines)==len(set(engines)),'bad optional capabilities');state['available_backends']=engines
 for engine in engines:
  answers={}
  for name in fixtures:
   inp=a.output/name;fmt='pip'if name.endswith('.pip')else'poly';dest=a.output/(name+'.'+engine+'.answer');x=call(['--backend',engine,'--input',inp,'--format',fmt,'--iterations',1,'--chunk',1,'--render',dest]);body=dest.read_bytes()
   if engine=='piplib':
    prefix=b'((private native phase reference)\n';require(body.startswith(prefix)and body.endswith(b')\n'),'bad native LL wrapper');body=body[len(prefix):-2]
   require(x['preflight_solves']==1 and all(x[k]==1 for k in['constructed','solved','rendered','destroyed']),'wrong fresh counts');require(len(body)==x['output_bytes_per_solve']and fnv(body)==x['output_fnv1a64'],'output bytes/hash differs');answers[name]=body
   y=call(['--backend',engine,'--input',inp,'--format',fmt,'--iterations',65,'--chunk',64]);require(all(y[k]==65 for k in['constructed','solved','rendered','destroyed']),'N/chunk tail lost');require((y['output_bytes_per_solve'],y['output_fnv1a64'])==(x['output_bytes_per_solve'],x['output_fnv1a64']),'fresh batched answer changed')
   for k in['construction','solving','output','destruction','empty']:metric(y,k,2)
   for k in['total','setup']:metric(y,k,1)
   require(y['clock_source']=='getrusage-only'and y['cpu_ns_scaled_from_microseconds']is True and y['clock_resolution_ns']==1000,'wrong clock');require(sum(y[k]['cpu_ns']for k in['construction','solving','output','destruction'])<=y['total']['cpu_ns'],'phases exceed enclosing CPU')
  require(answers['ceiling.poly']==answers['ceiling.pip'],'format readers disagree on same integer problem')
  for mode in['construct','solve','output-repeat']:
   for n in[64,128]:
    x=call(['--backend',engine,'--input',a.output/'ceiling.poly','--format','poly','--iterations',n,'--chunk',64,'--mode',mode])
    if mode=='construct':require(x['constructed']==x['destroyed']==n and x['solved']==x['rendered']==0 and x['preflight_solves']==0 and x['solving']['intervals']==x['output']['intervals']==0,'construct mode solved/rendered')
    if mode=='solve':require(x['constructed']==x['solved']==x['destroyed']==n and x['rendered']==0 and x['preflight_solves']==1 and x['output']['intervals']==0,'solve mode counts')
    if mode=='output-repeat':require(x['constructed']==x['solved']==x['destroyed']==1 and x['rendered']==n and x['output_repeat_warmup_renders']==1 and x['output']['intervals']==n//64,'repeated output solved more than once')
  marker=a.output/('existing-'+engine);marker.write_bytes(b'preexisting evidence\n');call(['--backend',engine,'--input',a.output/'ceiling.poly','--format','poly','--iterations',1,'--chunk',1,'--render',marker],False);require(marker.read_bytes()==b'preexisting evidence\n','overwrite destroyed existing evidence')
 for engine in set(['piplib','isl'])-set(engines):call(['--backend',engine,'--input',a.output/'ceiling.poly','--format','poly','--iterations',1,'--chunk',1],False)
 for flag,value in[('--iterations','0'),('--iterations','1048577'),('--iterations','-1'),('--iterations','18446744073709551616'),('--chunk','0'),('--chunk','1025'),('--mode','nonsense'),('--format','nonsense'),('--backend','nonsense')]:call(['--backend','ppl','--input',a.output/'ceiling.poly','--format','poly','--iterations',64,'--chunk',64,flag,value],False)
 for i,text in enumerate(['(', '((unterminated comment','((c) 1 0 1 0 -1 1 (#[1 2) () )','((c) 1 0 1 0 -1 0 (#[1 2]) () )','((c) 1 1 1 0 2 1 (#[1 2 3]) () )','((c) 1000001 0 0 0 -1 1 () ())','((c) 1 0 1000000 0 -1 1 () ())']):
  bad=a.output/('malformed-%d.pip'%i);bad.write_text(text);call(['--backend','ppl','--input',bad,'--iterations',1,'--chunk',1],False)
 for i,text in enumerate(['0 1\n-1\n0 1\n','0 2\n2\n0 3\n','0 2\n-1\n1 3\n1 1\n','0 2\n-1\n1 3\n2 1 0\n','0 2\n-1\n0 3\ntrailing\n']):
  bad=a.output/('malformed-%d.poly'%i);bad.write_text(text);call(['--backend','ppl','--input',bad,'--format','poly','--iterations',1,'--chunk',1],False)
 x=call(['--timer-only','--iterations',256,'--chunk',64]);metric(x,'empty',256)
 if a.native_controls is not None:state['native_control_result']=call([],binary=a.native_controls.resolve())
 require(sha(a.driver)==state['driver_sha256'],'binary changed during controls');state.update(state='passed',checks=checks)
except BaseException as error:state.update(state='failed',checks=checks,error=repr(error));raise
finally:state.update(finished_at=datetime.datetime.now(datetime.timezone.utc).isoformat(),command_count=len(records));save()
print(json.dumps({'state':state['state'],'checks':checks,'commands':len(records),'available_backends':engines,'receipt':str(a.output/'receipt.json')}))

from pathlib import Path
import subprocess,json,hashlib,datetime,re
P=Path.cwd();h=lambda p:hashlib.sha256(Path(p).read_bytes()).hexdigest();now=lambda:datetime.datetime.now(datetime.timezone.utc).isoformat()
def save(p,o):
 assert not p.exists(),p;p.write_text(json.dumps(o,indent=2)+'\n')
designPath=P/'evidence/native/PD033-floor-plane-test-design-20261026.json';d=json.loads(designPath.read_text());before={p:h(P/p) for p in d['inputs']}
assert before==d['inputs']
runPath=P/'evidence/native/PD033-floor-plane-focused-run-20261026-a.json';logPath=P/'evidence/native/PD033-floor-plane-focused-tests-20261026-a.txt'
assert not runPath.exists() and not logPath.exists()
start=now();r=subprocess.run(d['command'],cwd=P,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT);logPath.write_text(r.stdout);after={p:h(P/p) for p in before}
# Persist subprocess status and raw output before attempting any summary parsing.
record={'schema':1,'startedUtc':start,'finishedUtc':now(),'command':d['command'],'subprocessReturnCode':r.returncode,'design':str(designPath.relative_to(P)),'designSha256':h(designPath),'wrapperSha256':h(__file__),'log':str(logPath.relative_to(P)),'logSha256':h(logPath),'inputBefore':before,'inputAfter':after,'sourceStable':before==after,'attempts':1,'reruns':0}
save(runPath,record)
summary={k:float(m[1]) if '.'in m[1] else int(m[1]) for k in ['tests','pass','fail','cancelled','skipped','todo','duration_ms'] if (m:=re.search(r'^# '+k+r' ([0-9.]+)$',r.stdout,re.M))}
summary['subprocessReturnCode']=r.returncode;summary['sourceStable']=before==after;summary['expectedChecks']=d['expectedChecks'];summary['accepted']=r.returncode==0 and before==after and summary.get('pass')==d['expectedChecks'] and summary.get('fail')==0
save(P/'evidence/native/PD033-floor-plane-focused-summary-20261026-a.json',summary)
print(json.dumps(summary));print(r.stdout)

from pathlib import Path
from datetime import datetime,timezone
import json,hashlib,subprocess,re
sha=lambda p:hashlib.sha256(Path(p).read_bytes()).hexdigest()
p=Path('evidence/native/PD032-reflection-publication-test-design-20261026.json');d=json.loads(p.read_text());log=Path('evidence/native/PD032-reflection-publication-focused-tests-20261026-a.txt');out=Path('evidence/native/PD032-reflection-publication-focused-run-20261026-a.json')
assert not log.exists()and not out.exists();assert all(sha(f)==h for f,h in d['inputs'].items())
start=datetime.now(timezone.utc).isoformat()
r=subprocess.run(d['command'],stdout=subprocess.PIPE,stderr=subprocess.STDOUT,text=True,timeout=45);log.write_text(r.stdout)
counts={key:int(re.search(r'^# '+key+r' (\d+)$',r.stdout,re.M).group(1))for key in ['tests','pass','fail','skipped']};stable={f:sha(f)==h for f,h in d['inputs'].items()}
result={'schema':1,'startedUtc':start,'finishedUtc':datetime.now(timezone.utc).isoformat(),'design':str(p),'designSha256':sha(p),'command':d['command'],'exitCode':r.returncode,'counts':counts,'inputsStable':stable,'log':{'path':str(log),'sha256':sha(log)},'status':'passed'if r.returncode==0 and counts['pass']==5 and counts['fail']==0 and all(stable.values())else'failed','originalRuns':0,'browserRuns':0,'broadSuiteRuns':0}
out.write_text(json.dumps(result,indent=2)+'\n');print(json.dumps({'path':str(out),'sha256':sha(out),'status':result['status'],'counts':counts,'exitCode':r.returncode,'logTail':r.stdout[-1200:]}))

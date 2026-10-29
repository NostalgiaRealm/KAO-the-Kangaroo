import json,hashlib,subprocess,time
from pathlib import Path
sha=lambda p:hashlib.sha256(Path(p).read_bytes()).hexdigest()
plan='evidence/native/PD028-focused-test-design-20261026.json';d=json.loads(Path(plan).read_text())
for p,h in d['inputs'].items():assert sha(p)==h,p
logs=['evidence/native/PD028-retained-selector-tests-20261026.txt','evidence/native/PD028-original-compatibility-tests-20261026.txt']
for p in logs:assert not Path(p).exists(),p
results=[]
for command,log in zip(d['commands'],logs):
 start=time.monotonic();r=subprocess.run(command,text=True,capture_output=True);Path(log).write_text(r.stdout+r.stderr)
 results.append({'command':command,'exitCode':r.returncode,'seconds':time.monotonic()-start,'log':log,'sha256':sha(log)})
 if r.returncode:break
out={'schema':1,'design':{plan:sha(plan)},'results':results,'inputsUnchanged':all(sha(p)==h for p,h in d['inputs'].items()),'initialFailures':sum(r['exitCode']!=0 for r in results),'automaticRetries':0}
p=Path('evidence/native/PD028-focused-test-run-20261026.json');assert not p.exists();p.write_text(json.dumps(out,indent=2)+'\n');print(json.dumps(out,indent=2));print('receipt',sha(p))
raise SystemExit(0 if len(results)==2 and all(r['exitCode']==0 for r in results)and out['inputsUnchanged']else 1)

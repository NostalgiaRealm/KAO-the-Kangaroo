from pathlib import Path
import hashlib,json,subprocess,datetime
sha=lambda p:hashlib.sha256(Path(p).read_bytes()).hexdigest()
expected={'src/main.js':'b3958d0e3576f37103ff62ec928069685d7ef0bca0fc38eb5f59de80d244ee91','src/shadows.js':'6983432da42e02c5aa14eef5f69ee573aba0ecf24ddf85ea86e80dc8ec3ce739','tests/hero-shadow-caller.test.js':'e1e052b09887566f2479e795ae85c43ad79e5898766efd09eefca43339c43757','evidence/native/pd031-shadow-caller-source-20261026.patch':'766ebee57c3a231a72d605b282478074c656b70fba218b5f7f848eb232f8d5a8'}
assert all(sha(p)==s for p,s in expected.items())
tracked=[*sorted(str(p) for p in Path('src').rglob('*.js')),'tests/shadows.test.js','tests/hero-shadow-caller.test.js']
before={p:sha(p)for p in tracked};rows=[]
commands=[('PD031-caller-focused-tests-20261026.txt',['node','--test','--test-reporter=tap','tests/hero-shadow-caller.test.js']),('PD031-existing-hero-fog-tests-20261026.txt',['node','--test','--test-reporter=tap','--test-name-pattern=Hero and pickup shadows inherit|hero shadow uses','tests/shadows.test.js'])]
started=datetime.datetime.now(datetime.timezone.utc).isoformat()
for name,cmd in commands:
 log=Path('evidence/native')/name;assert not log.exists()
 result=subprocess.run(cmd,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=60)
 exitcode=result.returncode
 log.write_bytes(result.stdout)
 rows.append({'command':cmd,'exitCode':exitcode,'log':str(log),'sha256':sha(log)})
 print(json.dumps(rows[-1]),flush=True)
 if exitcode:break
out=Path('evidence/native/PD031-focused-test-run-20261026.json');assert not out.exists()
after={p:sha(p)for p in tracked}
report={'schema':1,'startedUTC':started,'endedUTC':datetime.datetime.now(datetime.timezone.utc).isoformat(),'expectedImplementation':expected,'before':before,'after':after,'allSourceAndTestHashesUnchanged':before==after,'runs':rows,'status':'passed' if len(rows)==2 and all(r['exitCode']==0 for r in rows) and before==after else 'failed; retained without retry','limits':['Two focused Node commands only; no build/browser/native/campaign/full-suite.','Component caller/geometry validation, not original raster output or full model cull parity.']}
out.write_text(json.dumps(report,indent=2)+'\n');print(json.dumps({'receipt':str(out),'sha256':sha(out),'status':report['status']}))

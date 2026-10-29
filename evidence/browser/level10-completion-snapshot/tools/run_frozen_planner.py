#!/usr/bin/env python3
"""Run a current planning tool against an exact archived product source snapshot.

Copies source and tools into a unique workspace. Prepared assets and evidence
remain project-local links; no original installation or browser is accessed.
"""
import argparse,hashlib,json,os,re,shutil,subprocess,uuid
from datetime import datetime,timezone
from pathlib import Path

def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def main():
 parser=argparse.ArgumentParser(description=__doc__)
 parser.add_argument('--bundle',required=True)
 parser.add_argument('planner')
 parser.add_argument('arguments',nargs=argparse.REMAINDER)
 args=parser.parse_args()
 if not re.fullmatch(r'index-[\w-]+\.js',args.bundle):parser.error('Expected exact index-<hash>.js bundle')
 if not re.fullmatch(r'tools/plan_[a-z0-9_]+\.mjs',args.planner):parser.error('Expected tools/plan_<name>.mjs')
 root=Path(__file__).resolve().parent.parent;tag=args.bundle[6:-3]
 index_path=root/'evidence/browser'/f'{tag}-validation-index.json'
 index=json.loads(index_path.read_text())
 if index['bundle']!=args.bundle or index.get('sourceCoverage','').startswith('Built runtime only'):
  raise SystemExit('Snapshot does not supply matching archived source')
 if not (root/args.planner).is_file():raise SystemExit('Planning tool missing')
 identity=f'{tag}-{Path(args.planner).stem}-{uuid.uuid4().hex[:8]}'
 work=root/'.local/reference'/f'planner-{identity}';work.mkdir(parents=True)
 product=[]
 for item in index['files']:
  relative=Path(item['source'])
  if not relative.parts or relative.parts[0]!='src':continue
  source=root/item['archive'];destination=work/relative
  if source.is_symlink() or not source.resolve().is_relative_to(root):raise SystemExit('Unsafe archived source path')
  if sha(source)!=item['sha256']:raise SystemExit(f'Archived source changed: {source}')
  destination.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(source,destination)
  if sha(destination)!=item['sha256']:raise SystemExit(f'Source copy mismatch: {destination}')
  product.append({'path':str(relative),'sha256':item['sha256']})
 if not product:raise SystemExit('Snapshot has no product source')
 (work/'tools').mkdir();tool_files=[]
 for source in sorted((root/'tools').glob('*.mjs')):
  destination=work/'tools'/source.name;digest=sha(source);shutil.copy2(source,destination)
  if sha(destination)!=digest or sha(source)!=digest:raise SystemExit(f'Tool changed during copy: {source}')
  tool_files.append({'path':str(source.relative_to(root)),'sha256':digest})
 for name in ['public','decoded','evidence','node_modules']:
  (work/name).symlink_to(root/name,target_is_directory=True)
 (work/'tools/routes').symlink_to(root/'tools/routes',target_is_directory=True)
 (work/'package.json').write_text('{"type":"module"}\n')
 command=['node',args.planner,*args.arguments]
 manifest={'scope':'Current CPU planning tool with verified copied product source from the named archived build. Prepared assets/evidence are linked to this project. This is not an earned traversal or a native/browser comparison.',
  'bundle':args.bundle,'index':str(index_path.relative_to(root)),'indexSha256':sha(index_path),'createdAt':datetime.now(timezone.utc).isoformat(),
  'workspace':str(work),'command':command,'productSources':product,'tools':tool_files}
 manifest_path=root/'evidence/browser'/f'frozen-planner-{identity}.json'
 manifest_path.write_text(json.dumps(manifest,indent=2)+'\n')
 environment={**os.environ,'KAO_PLANNING_SOURCE_BUNDLE':args.bundle,'KAO_PLANNING_MANIFEST':str(manifest_path)}
 result=subprocess.run(command,cwd=work,env=environment)
 manifest['exitCode']=result.returncode;manifest['finishedAt']=datetime.now(timezone.utc).isoformat()
 manifest_path.write_text(json.dumps(manifest,indent=2)+'\n')
 print(json.dumps({'frozenPlanningManifest':str(manifest_path.relative_to(root)),'bundle':args.bundle,'exitCode':result.returncode}))
 return result.returncode
if __name__=='__main__':raise SystemExit(main())

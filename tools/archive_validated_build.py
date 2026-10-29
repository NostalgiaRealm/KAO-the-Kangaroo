#!/usr/bin/env python3
"""Freeze validated source/evidence and a complete runtime with copied-file hashes.

Run from the project root after validation. Evidence paths are explicit; this
tool does not infer that a build or an unlisted report passed. Existing snapshots
are never overwritten and symlinks are rejected rather than followed.
"""
import argparse,hashlib,json,re,shutil
from datetime import datetime,timezone
from pathlib import Path

def digest(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--bundle',required=True)
 p.add_argument('--runtime-only',action='store_true',help='Preserve built runtime and explicit evidence when source edits have already continued')
 p.add_argument('--scope-file',type=Path,required=True);p.add_argument('--evidence',type=Path,action='append',default=[])
 args=p.parse_args();bundle=args.bundle
 if not re.fullmatch(r'index-[\w-]+\.js',bundle):p.error('Expected the exact index-<hash>.js filename')
 tag=bundle[6:-3];root=Path.cwd();archive=Path('evidence/browser')/f'build-{tag}'
 runtime=Path('.local/reference')/f'validated-{tag}-site';index=Path('evidence/browser')/f'{tag}-validation-index.json'
 for path in [archive,runtime,index]:
  if path.exists():raise SystemExit(f'Refusing to overwrite {path}')
 if bundle not in Path('dist/index.html').read_text():raise SystemExit('Requested bundle is not the current dist document')
 sources=set()
 for directory in ([] if args.runtime_only else ['src','tests','tools','docs','evidence/native']):
  sources.update(path for path in Path(directory).rglob('*') if path.is_file() and '__pycache__' not in path.parts)
 for name in ([] if args.runtime_only else ['README.md','PLAN.md','package.json','package-lock.json','playwright.config.js','vite.config.js','index.html','kao-port-prompt.txt']):
  path=Path(name)
  if path.is_file():sources.add(path)
 sources.add(Path('dist/index.html'));sources.update(Path('dist/assets').glob('index-*'))
 for path in args.evidence:
  if not path.is_file():raise SystemExit(f'Missing requested evidence {path}')
  sources.add(path)
 runtime_sources=sorted(path for path in Path('dist').rglob('*') if path.is_file())
 for path in sorted(sources)+runtime_sources:
  if path.is_symlink() or not path.resolve().is_relative_to(root):raise SystemExit(f'Unsafe source path {path}')
 def copy(source,destination):
  destination.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(source,destination)
  sha=digest(source)
  if digest(destination)!=sha:raise RuntimeError(f'Copy hash mismatch: {source}')
  return {'source':str(source),'archive':str(destination),'bytes':source.stat().st_size,'sha256':sha}
 files=[copy(source,archive/source) for source in sorted(sources)]
 runtime_files=[copy(source,runtime/source.relative_to('dist')) for source in runtime_sources]
 report={'bundle':bundle,'createdAt':datetime.now(timezone.utc).isoformat(),'scope':args.scope_file.read_text().strip(),'sourceCoverage':'Built runtime only; development source continued after this build' if args.runtime_only else 'Development source, tests, tools, docs and native evidence',
         'files':files,'runtime':{'directory':str(runtime),'files':runtime_files,'fileCount':len(runtime_files),'bytes':sum(f['bytes'] for f in runtime_files)},
         'fileCount':len(files),'bytes':sum(f['bytes'] for f in files),'allCopiesHashVerified':True}
 index.write_text(json.dumps(report,indent=2)+'\n')
 print(json.dumps({'index':str(index),'sourceFiles':len(files),'sourceBytes':report['bytes'],
                   'runtimeFiles':len(runtime_files),'runtimeBytes':report['runtime']['bytes'],'allCopiesHashVerified':True}))
if __name__=='__main__':main()

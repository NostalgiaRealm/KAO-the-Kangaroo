#!/usr/bin/env python3
"""Owned native UI re-entry -> bounded observer -> immediate ordinary pause."""
import sys,os,time,json,traceback
from pathlib import Path
sys.path.insert(0,str(Path.cwd()))
from Xlib import X,XK
from Xlib.ext import xtest
from tools.native.capture_player_controls import OwnedWindow,process_identity
from tools.native.capture_boss01_first_cycle import sample_native,main
PID=294718;WINDOW=0x1800007;LABEL='boss01-radial32-20261024'
report={'scope':'Ordinary Return from verified Boss1 map, read-only ready check, explicit optional radial controller, immediate ordinary Escape. No memory writes.','startedUnix':time.time(),'pid':PID,'window':hex(WINDOW),'readySamples':[]}
w=None;fd=None;code=1
try:
 process_identity(PID);w=OwnedWindow(WINDOW);fd=os.open(f'/proc/{PID}/mem',os.O_RDONLY)
 def press(key):
  w.inspect();c=w.d.keysym_to_keycode(XK.string_to_keysym(key))
  try:xtest.fake_input(w.d,X.KeyPress,c);w.d.sync();time.sleep(.12)
  finally:xtest.fake_input(w.d,X.KeyRelease,c);w.d.sync()
 report['enterRequestUnix']=time.time();press('Return');deadline=time.monotonic()+12
 while time.monotonic()<deadline:
  w.inspect()
  try:
   row=sample_native(lambda size,addr:os.pread(fd,size,addr))
   compact={k:row[k] for k in ['scene','worldTick','gameplay','pendingSceneState','health','lives','hits','grounded','sourceAnimation','targetAnimation']};compact['actors']=[{'type':a['specialType'],'state':a['state']} for a in row['actors']]
   if not report['readySamples'] or compact!=report['readySamples'][-1]:report['readySamples'].append(compact)
   if row['scene']=='boss.01' and row['gameplay']==1 and row['pendingSceneState']==0 and row['grounded'] and row['sourceAnimation']==row['targetAnimation']==2:
    if row['health']!=100 or row['hits']!=0 or any(a['state'] not in (1,8) for a in row['actors']):raise RuntimeError('Fresh idle state was not reached before combat')
    report['controllerStartUnix']=time.time();code=main(['--pid',str(PID),'--window',hex(WINDOW),'--label',LABEL,'--strategy','radial','--d7vk-log','.local/reference/logs/boss01-radial32-20261024.log']);report['controllerReturnUnix']=time.time();break
  except (OSError,RuntimeError) as e:
   if 'Expected two Boss1 actors' not in str(e):raise
  time.sleep(.004)
 else:raise RuntimeError('Fresh entry ready deadline expired')
except Exception as e:report['error']=repr(e);report['traceback']=traceback.format_exc()
finally:
 if fd is not None:os.close(fd)
 if w is not None:
  try:report['pauseRequestUnix']=time.time();press('Escape');report['pauseSent']=True
  except Exception as e:report['pauseError']=repr(e)
  w.d.close()
 report['endedUnix']=time.time();report['controllerExit']=code
 Path('evidence/reference/boss01-radial32-20261024-wrapper.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps({k:v for k,v in report.items() if k!='readySamples'},indent=2))
raise SystemExit(code)

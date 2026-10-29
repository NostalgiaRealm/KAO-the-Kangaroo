from pathlib import Path
import hashlib,json,struct
root=Path.cwd();sha=lambda p:hashlib.sha256(Path(p).read_bytes()).hexdigest()
def write(path,obj):
 p=Path(path);assert not p.exists();p.write_text(json.dumps(obj,indent=2)+'\n');return {'path':str(p),'sha256':sha(p)}
exe=Path('recovered-source/inputs/installed-kao.exe/kao.exe');data=exe.read_bytes();assert sha(exe)=='cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
pe=struct.unpack_from('<I',data,60)[0];image=struct.unpack_from('<I',data,pe+52)[0];opt=struct.unpack_from('<H',data,pe+20)[0];sections=[]
for i in range(struct.unpack_from('<H',data,pe+6)[0]):
 h=pe+24+opt+40*i;vsize,rva,size,raw=struct.unpack_from('<4I',data,h+8);sections.append({'name':data[h:h+8].rstrip(b'\0').decode(),'start':image+rva,'virtualSize':vsize,'rawSize':size,'raw':raw})
def original(a,n):
 for s in sections:
  if s['start']<=a and a+n<=s['start']+s['rawSize']:return data[s['raw']+a-s['start']:s['raw']+a-s['start']+n]
 raise AssertionError(hex(a))
a=0x578d88;s=next(s for s in sections if s['start']<=a<s['start']+s['virtualSize']);assert a-s['start']>=s['rawSize']
base='recovered-source/modules/installed-kao.exe/attempt-0003/export';functions=['00406210','004019e7','0040138e'];proof=[];inputs=[str(exe),'evidence/native/PD031-hero-shadow-proposal-20261026.json','evidence/native/hero-shadow-caller-source-review-20261026.json']
for address in functions:
 asm=Path(base+'/assembly/'+address+'.asm');c=Path(base+'/functions/'+address+'.c');inputs.extend([str(asm),str(c)]);count=n=0
 for line in asm.read_text().splitlines():
  f=line.split('\t')
  if len(f)<3:continue
  at=int(f[0],16);b=bytes.fromhex(f[1]);assert original(at,len(b))==b;count+=1;n+=len(b)
 proof.append({'function':address,'instructions':count,'bytes':n,'originalBytesExact':True})
source=['src/game/player.js','src/game/collision.js','src/game/vehicles.js','src/game/reflections.js','src/scene-reflections.js','src/game/player-effects.js','src/game/player-floor-boarding.js']
for p in source:
 if not Path(p).exists():continue
 target=Path('evidence/native/hero-shadow-plane-assessment-before')/p;target.parent.mkdir(parents=True,exist_ok=True);assert not target.exists();target.write_bytes(Path(p).read_bytes());inputs.append(str(target))
sourceRefs=[]
for p in Path('src').rglob('*.js'):
 for i,line in enumerate(p.read_text().splitlines(),1):
  if 'floorPlane' in line:sourceRefs.append({'path':str(p),'line':i,'text':line})
report={'schema':1,'status':'Read-only follow-up assessment; no product edit or product/native/test execution. Separately scoped from sealed PD031 caller proposal.', 'inputs':{p:sha(p)for p in sorted(set(inputs))},'originalSupplementalBytes':proof,
 'releasedDefault':{'flag':'00578d88','section':s,'offset':a-s['start'],'initialValue':0,'basis':'The DWORD is wholly beyond rawSize within the .data virtual tail; PE loader zero initialization. Canonical source references contain only the406210 toggle and its4019e7 thunk as writers;40138e and45f4b0 read it. No supported port toggle is proposed.'},
 'completeCurrentFloorPlaneLexicalReferences':sourceRefs,
 'minimalProspectiveFollowup':{'scope':['Only presentation plane assignment returned by TriangleWorld.move and assigned by NativeVehicles.update.','For a processed NoGravity floor phase: new [0,0,0,0]. Otherwise preserve a successful floor.plane by identity; after actual normal-mode floor query returns no hit, new [0,1,0,65536].','Player constructor/reset stays null. Skipped player/floor passes retain the existing plane. Do not derive a plane during render and do not treat reset-null as a missing-floor query.'],
 'unchanged':['Do not change floorHeight, floorQueryFound, grounded, groundNormal, local floor object, surfaceFlags, floorState.plane or any world geometry.','Do not add sentinel plane to floorAt results, generic query ranking, support, physics, fall recovery, water or damage.','Vehicle banking consumes local floor.normal or floor.plane, not player.floorPlane; its inputs remain unchanged.','Generic/custom collision adapters retain their own floorPlane contract; only the actual production floor producers change.'],
 'otherConsumer':['Hero reflection requires surfaceFlags&0x2000 and plane[1]>.1. Actual miss has surfaceFlags0, so the sentinel does not enable reflection. NoGravity zero plane suppresses it independently of stale surface metadata, matching the original cleared normal.','The active vehicle shadow remains explicitly excluded by PD031, but its presentation plane may persist through a later detach and should use the same original producer convention.'],
 'limits':['The default normal mode is source-bound; debug578d88 liveY fallback is not implemented by this follow-up.','The vehicle implementation currently still performs a query under its own NoGravity path; changing that physics/control behavior is outside this proposed plane-only delta.','This is an additional source correction proposal, not generic full-cache or pixel parity. No new native missing-floor or rendered scene case was executed.']},
 'suggestedFocusedChecks':['Actual TriangleWorld.move on empty geometry yields floorHeight-Infinity and floorQueryFoundfalse as before but presentation plane[0,1,0,65536]. NoGravity skips floorAt and returns zero plane. A successful floor retains the exact plane object.','Compare all other returned movement/contact fields for these controlled cases to immutable pre-edit source; no broad suite needed.','Verify player reset remainsnull and skipped/death-mode updates retain priorcache, without fabricating a floor pass.','For vehicles exercise only the plane assignment boundary, retaining local query/height/normal/surface inputs; activevehicle shadow is already excluded.','Actual reflectionstate remainsdisabled for misssurfaceFlags0 andzeroNoGravityplane.']}
print(write('evidence/native/hero-shadow-plane-cache-assessment-20261026.json',report))
test='tests/hero-shadow-caller.test.js';design={'schema':1,'status':'Prepared four focused caller tests before product implementation notification; not executed.', 'expectedAPI':'heroShadowState(player,{position,visible=true}) -> {position,plane:player.floorPlane,scale:player.leave?.renderScale??1,visible:visible&&!player.vehicles?.active}', 'inputs':{p:sha(p)for p in [test,'evidence/native/PD031-hero-shadow-proposal-20261026.json','evidence/native/player-leave-emulated.json','evidence/native/footprint-vehicle-hidden-entry-native-20261026-b.json','tests/shadows.test.js']},'cases':4,'casesScope':['Cache identity and displayed position with throwing live-position/world getters; existing caller visibilityfalse retained.','Two supplied attachedmiss controls at156 (body255/deathmode0) suppress; detachedcontrolsvisible. Controlledstate fixture, not actual shadowrender.','Original leave samples1,.5,0 feed actual shadowgeometry at exact radii24,12,0. No replay of leavecontroller or nativekernel.','Resetnull/undefined/zeroNoGravity suppress actual shadowmesh; retrydisplayposition is kept and validcache restoresgeometry.'],'runAfterRootImplementation':['node --test tests/hero-shadow-caller.test.js','node --test --test-name-pattern="Hero and pickup shadows inherit|hero shadow uses" tests/shadows.test.js'],'limits':['No body-model cull or native demo branch implemented.','No pixel parity claim; tests exercise source-selected caller/geometry boundaries.','Normal missing-floor sentinel follow-up is excluded until separately registered.']}
print(write('evidence/native/PD031-caller-focused-test-design-20261026.json',design))

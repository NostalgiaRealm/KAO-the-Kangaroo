#!/usr/bin/env python3
"""Bounded original dispatcher replay of a frozen unchanged-player trace.

Prospective design-c controls the scope. This is a controlled query-boundary
experiment, not a supplied-world traversal or particle lifetime reproduction.
Requires a separately reviewed admission manifest before any native execution.
"""
import argparse
import hashlib
import json
import re
import struct
import traceback
from collections import Counter
from pathlib import Path

from unicorn import UC_HOOK_CODE, UC_HOOK_MEM_WRITE
from unicorn.x86_const import UC_X86_REG_EIP, UC_X86_REG_ESP, UC_X86_REG_EAX, UC_X86_REG_ESI, UC_X86_REG_FPCW
from emulate_particle_scheduler import machine

ROOT = Path(__file__).resolve().parents[2]
DESIGN = 'evidence/native/footprint-vehicle-hidden-entry-probe-design-c-20261026.json'
DESIGN_SHA = 'b2794c3eeac8a000ea88a67ffdc4a0e1ecf9488ec84cbfed98254681b83270e2'
IMAGE = 'recovered-source/inputs/installed-kao.exe/kao.exe'
IMAGE_SHA = 'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754'
sha = lambda path: hashlib.sha256(Path(path).read_bytes()).hexdigest()

# No inherited BoardingKernel hooks: these four routines MUST run normally.
REQUIRED_NATIVE = {0x45f4b0, 0x469380, 0x4695f0, 0x464b90,
                   0x46a7b0, 0x45d6f0, 0x46ba60, 0x444d60, 0x45f320}
# Explicitly absent independent subsystems. Nothing here publishes hero keys.
LEAVES = {
    0x4671c0: (0, 'No moving support owner in the synthetic floor'),
    0x467550: (0, 'No moving support owner in the synthetic floor'),
    0x4689f0: (0, 'No water selection'),
    0x4603e0: (0, 'No trigger-region owner lists'),
    0x466de0: (1, 'No ledge/pushable query winner'),
    0x46a490: (0, 'No ordinary-body world prepass'),
    0x466300: (0, 'Unrelated eye/pain presentation observer'),
    0x4668c0: (0, 'No ledge catch'),
    0x465cb0: (0, 'No attack held or attack targets'),
    0x4678f0: (0, 'No pickup objects'),
    0x4a09f0: (0, 'No sea region'),
    0x45ada0: (0, 'Animation sound observer only; no audio backend'),
    0x45b090: (0, 'Animation sound observer visibility only'),
    0x49e950: (0, 'No audio backend'),
    0x49e620: (-1, 'No audio backend'),
    0x49ea50: (0, 'No audio backend'),
    0x42ebd0: (0, 'Diagnostic text output'),
    0x4ab700: (0, 'Object explosion side effects excluded; obstacle owner/death writes remain original'),
    0x479300: (0, 'No independent particle groups'),
    0x4764e0: (-1, 'No independent particle groups'),
}
assert not REQUIRED_NATIVE.intersection(LEAVES)
PROTECTED = [(0x5660a4, 4), (0x5660ac, 4), (0x578d08, 8),
             (0x566b70, 4), (0x578d18, 4), (0x566b40, 4),
             (0x566028, 0x31), (0x578d24, 12), (0x578d1c, 6),
             (0x4daad0, 4), (0x565c64, 4), (0x578d7c, 4),
             (0x578de0, 4), (0x5661c0, 4)]


def definition(path):
    config, aliases, floors, rules = {}, {}, [], []
    for number, raw in enumerate(Path(path).read_text().splitlines(), 1):
        line = re.split(r'//|;', raw)[0].strip()
        if not line:
            continue
        if line.lower().startswith('alias '):
            _, source, target = line.split()
            aliases[source.lower()] = target.lower()
        elif line.lower().startswith('flooralias '):
            _, source, target, material = line.split()
            floors.append((source.lower(), target.lower(), int(material)))
        elif '=' in line:
            key, value = line.split('=', 1)
            config[key.strip()] = value.strip()
        else:
            fields = [x.strip() for x in line.split(',')]
            assert len(fields) == 12, (number, line)
            rules.append((number, fields))
    return config, aliases, floors, rules


class Replay:
    def __init__(self, binary, case):
        self.binary, self.case = binary, case
        self.u, self.put_raw, self.word, self.ret, _ = machine(binary)
        self.u.mem_map(0x20000000, 0x200000)
        self.initializing = True
        self.tick = -1
        self.held = set()
        self.events, self.rows, self.initializations = [], [], []
        self.protected_writes, self.code_bytes, self.substitutions = [], {}, Counter()
        self.call_counts, self.pending = Counter(), {}
        self.floor_query = None
        self.admission_enabled = False
        self.hit_delivered = False
        self.obj, self.vehicle = 0x30001000, 0x30002000
        self.flat_face, self.snow_face, self.static_owner = 0x30003000, 0x30003100, 0x30004000
        self.obstacle_owner, self.obstacle_face = 0x30005000, 0x30006000
        self.hero = json.loads((ROOT/'public/assets/models/charact/denis.win/output.bin.json').read_text())
        self.angel = json.loads((ROOT/'public/assets/models/charact/angel/output.bin.json').read_text())
        self.ids = {m['name'].lower(): i for i, m in enumerate(self.hero['motions'])}
        self.config, self.aliases, self.floors, self.rules = definition(ROOT/'public/assets/text/charact/denis.win/anim3.def')
        pe = struct.unpack_from('<I', binary, 0x3c)[0]
        base = struct.unpack_from('<I', binary, pe+52)[0]
        optional = struct.unpack_from('<H', binary, pe+20)[0]
        self.sections = []
        for index in range(struct.unpack_from('<H', binary, pe+6)[0]):
            _, rva, size, raw = struct.unpack_from('<4I', binary, pe+24+optional+40*index+8)
            self.sections.append((base+rva, size, raw))
        self.u.hook_add(UC_HOOK_CODE, self.hook)
        self.u.hook_add(UC_HOOK_MEM_WRITE, self.write_observer)

    def original(self, address, size):
        for start, length, raw in self.sections:
            if start <= address and address+size <= start+length:
                return self.binary[raw+address-start:raw+address-start+size]
        raise RuntimeError(f'Executed address outside original file mapping: {address:08x}+{size}')

    def write(self, address, fmt, *values, reason='initialization'):
        payload = struct.pack('<'+fmt, *values)
        if not self.initializing:
            assert not any(address < lo+n and lo < address+len(payload) for lo,n in PROTECTED), (hex(address), reason)
            assert reason in ('external world clock', 'controlled floor output', 'controlled contact output', 'ordinary body query output')
        else:
            self.initializations.append({'address':f'{address:08x}', 'bytes':payload.hex(), 'reason':reason})
        self.u.mem_write(address, payload)

    def put(self, address, *values, reason='initialization'):
        self.write(address, 'I'*len(values), *[x&0xffffffff for x in values], reason=reason)

    def read(self, address, fmt):
        values = struct.unpack('<'+fmt, self.u.mem_read(address, struct.calcsize('<'+fmt)))
        return values[0] if len(values)==1 else list(values)

    def cstring(self, address):
        out = bytearray()
        while len(out)<128:
            b = self.u.mem_read(address+len(out),1)[0]
            if not b: return out.decode('ascii')
            out.append(b)
        raise ValueError('Unterminated original condition name')

    def call(self, address, *args):
        stack, end = 0x100ff000, 0x30000000
        self.u.mem_write(stack, struct.pack('<'+'I'*(len(args)+1),end,*[x&0xffffffff for x in args]))
        self.u.reg_write(UC_X86_REG_ESP,stack)
        self.u.emu_start(address,end,timeout=3_000_000,count=500_000)
        if self.u.reg_read(UC_X86_REG_EIP)!=end:
            raise RuntimeError(f'Original call {address:08x} did not return within admitted bound')
        return self.u.reg_read(UC_X86_REG_EAX)

    def model(self, address, metadata, roots, model):
        self.put(address+0x38,metadata)
        self.put(address+0x4c,roots)
        offset=0
        for i,m in enumerate(model['motions']):
            self.put(metadata+i*40,m['frameCount'])
            self.put(metadata+i*40+36,offset)
            for row in m['rootMotion']:
                self.write(roots+offset*12,'3f',*row)
                offset+=1

    def initialize_graph(self):
        conditions={self.cstring(self.word(0x4dab08+i*8)).upper():self.word(0x4dab0c+i*8) for i in range(33)}
        self.condition_table=conditions
        for i,m in enumerate(self.hero['motions']):
            self.put(0x565d5c+i*4,m['frameCount'])
            self.write(0x566bcc+i,'B',self.ids[self.aliases.get(m['name'].lower(),m['name'].lower())])
            self.write(0x56624c+i*16,'16B',*([i]*16))
        for source,target,material in self.floors:
            self.write(0x566bcc+self.ids[source],'B',self.ids[target])
            self.write(0x56624c+self.ids[target]*16+material,'B',self.ids[source])
        table=[]
        for i,(line,fields) in enumerate(self.rules):
            source,at,target,frame,blend,flags,*numbers=fields
            sid=self.ids.get(source.lower(),-1);tid=self.ids[target.lower()]
            at_value={'all':-1,'same':-3,'end':self.hero['motions'][sid]['frameCount']-1}.get(at.lower())
            if at_value is None:at_value=int(at)
            yes=no=0
            for token in flags.upper().split('&'):
                if token.startswith('!'):no|=conditions[token[1:]]
                else:yes|=conditions[token]
            # 45e160 case6/7/8 => strafe/forward/backward. 60-byte records.
            strafe,forward,backward,turn,root,edge=map(float,numbers)
            record=struct.pack('<9I5fI',0,at_value&0xffffffff,0,int(frame),int(blend)&0xffffffff,yes,no,sid&0xffffffff,tid,
                               forward,backward,strafe,turn,root,int(edge))
            self.u.mem_write(0x569c98+i*60,record)
            table.append({'line':line,'record':record.hex()})
        self.put(0x565a68,len(table));self.rule_records=table
        for prop,bit in [('NoGravityAnims',1),('NoCollisionAnims',2),('NoGndXAnims',4),('NoEyesAnims',8),('GorilAnims',16),('AnimsWithDelay',32),('Turn180Anims',64)]:
            for name in self.config[prop].split(','):
                address=0x578c98+self.ids[name.strip().lower()]
                self.write(address,'B',self.read(address,'B')|bit)

    def initialize_vehicle(self):
        spec=self.case['selectedOwner'];model=spec['model'].lower()
        path=ROOT/f'public/assets/text/objects/{model}/control.def'
        cfg={}
        for raw in path.read_text().splitlines():
            text=re.split(r'//|;',raw)[0]
            if '=' in text:
                key,value=text.split('=',1);cfg[key.strip().lower()]=value.strip()
        board=json.loads((ROOT/f'public/assets/models/objects/{model}/output.bin.json').read_text())
        states=['wait','enter','leave','normal.gnd','normal.fly','speedup','slowdown']
        for kind,data,base in [('object',board,self.vehicle+0x18),('denis',self.hero,self.vehicle+0x180)]:
            ids={m['name'].lower():i for i,m in enumerate(data['motions'])}
            for i in range(15):
                name=f'{1 if i<7 else 2}.{kind}.{states[i%7]}' if i<14 else f'{kind}.fire'
                fields=cfg.get(name,'').split(',');motion=ids.get(fields[0].strip().lower(),-1)
                once=int(cfg.get(name+'.once','0')) if i<14 else 1
                fire=int(i<14 and states[i%7] in cfg.get('fire.anims','').replace(' ','').split(','))
                self.put(base+i*24,motion,int(fields[1]) if len(fields)>1 else 0,data['motions'][motion]['frameCount'] if motion>=0 else 1,once,0,fire)
        self.put(self.obj+0x34,spec['rawFlags']|0x100000)
        self.put(self.obj+0x19c,self.vehicle);self.put(self.vehicle,self.obj)
        self.write(self.obj+0x148,'3H',*spec['rotationRaw'])
        self.write(self.obj+0x178,'3f',*spec['nativePosition'])
        self.put(self.obj+0x6c,-1);self.put(self.obj+0x188,0x3f800000)
        self.put(self.vehicle+0x2ec,0,0,0,1,0,0,0);self.put(self.vehicle+0x3dc,0)
        for off,key in [(0x320,'minspeed'),(0x324,'maxspeed'),(0x328,'maxstrafe'),(0x32c,'gravity'),(0x330,'hspeed'),(0x334,'vspeed'),(0x338,'acceleration'),(0x33c,'trnx'),(0x340,'strx'),(0x344,'forw'),(0x348,'back')]:
            self.write(self.vehicle+off,'f',float(cfg['nm_'+key]))
        for off,key in [(0x310,'object.strafe.y'),(0x314,'object.strafe.z'),(0x318,'object.rotate.y'),(0x31c,'object.rotate.z')]:
            self.put(self.vehicle+off,int(float(cfg[key])*65536/360)&65535)
        self.write(self.vehicle+0x30c,'f',5)
        self.put(self.vehicle+0x3d0,int(cfg['collide.mesh'].lower()=='true'))
        self.write(self.vehicle+0x3d4,'f',float(cfg['collide.rad']))
        self.write(self.vehicle+0x40c,'f',float(cfg['banking']))
        assert self.word(self.vehicle+0x3d0)==0 and self.read(self.vehicle+0x3d4,'f')==10

    def initialize(self):
        self.model(0x5660d0,0x20000000,0x20010000,self.hero)
        self.model(0x565968,0x20100000,0x20110000,self.angel)
        self.initialize_graph();self.initialize_vehicle()
        ids=self.ids;c=self.config
        for address,prop in [(0x566a30,'GravityDelta'),(0x569c90,'GravityNOGNDMinH'),(0x566a24,'StrafeSpeed'),(0x566b60,'ForwardSpeed'),(0x565fe8,'BackwardSpeed')]:
            self.write(address,'f',float(c[prop]))
        ints={0x55b07c:1,0x578d44:1,0x557d44:1,0x55a0d8:0,0x55a7c8:0,0x55a7cc:0,0x4d2d48:2,
              0x565a9c:len(self.hero['motions']),0x566bbc:int(float(c['TurnSpeed'])*65536/360)&65535,
              0x565fe0:ids[c['StopAnim']],0x565ffc:ids[c['DeathAni']],0x565a28:int(c['DeathNumIFrames']),
              0x566190:int(c['FloorChangeIFrames']),0x566bac:int(c['IdleNumIFrames']),0x569c84:int(c['IdleCountMin']),0x578d04:int(c['IdleCountMax']),
              0x4daad4:int(c['Energy']),0x56621c:int(c['NoHurtTime']),0x569c80:int(c['JmpTimeOut'])*4,
              0x565c7c:int(c['GravityTimeGNDHI'])*4,0x565ad0:int(c['GravityTimeGNDLO'])*4,
              0x578cfc:int(c['NoGnd1Time']),0x565aa0:int(c['NoGnd2Time']),0x56619c:int(c['NoGnd3Time']),
              0x566244:ids[c['PushAni']],0x565fe4:int(c['PushNumIFrames']),0x566240:ids[c['EdgeCatchAni']],0x5661d4:ids['hang'],
              0x5661d0:ids[c['SnowbordAni']],0x5661bc:ids[c['LavaJumpAnim']],0x565934:ids[c['SplashAni']],
              0x5658fc:ids[c['LeaveAni']],0x566a14:int(c['LeaveNumIFrames']),0x566c70:ids[c['ReadyAni']],
              0x5660a8:ids[c['RunAni']],0x5669e8:ids[c['SpeedUpAni']],0x569c94:ids[c['RStrafeAni']],0x566220:ids[c['LStrafeAni']],0x565930:ids[c['BackAni']],
              0x56594c:ids[c['CloseEyes']],0x566b68:ids[c['FallAni']],0x565aa4:ids[c['PainFAni']],
              0x578d6c:self.angel['motions'][0]['frameCount'],0x578d70:int(c['AngelLoopStart']),0x578d74:int(c['AngelCameraRotTime']),
              0x566008:1,0x566b74:0,0x565acc:0,0x635730:0,0x5ccd24:12345}
        for address,value in ints.items():self.put(address,value)
        for address,prop in [(0x5669a8,'CDLoSphereRad'),(0x565940,'CDLoSphereY'),(0x565a8c,'CDHiSphereRad'),(0x56623c,'CDHiSphereY')]:self.write(address,'f',float(c[prop]))
        idle=[x.strip().split(':')[0].lower() for x in c['IdleAnims'].split(',')]
        self.put(0x566a20,len(idle))
        for i,name in enumerate(idle):self.put(0x5668c8+i*12,ids[name],0,0)
        initial=self.case['initial'];self.floor_y=initial['floorHeightNative'];self.floor_extent=initial['floorHalfExtent']
        self.initial_position=initial['positionNative']
        self.write(0x578d24,'3f',*self.initial_position);self.write(0x578d1c,'3H',0,initial['yawUnits'],0)
        self.u.mem_write(0x55a888,self.case['scene'].encode('ascii')+b'\0')
        self.put(self.flat_face+0x18,0);self.put(self.snow_face+0x18,3<<2)
        self.put(self.static_owner+0x34,0);self.put(self.obstacle_owner+0x34,0)
        self.u.reg_write(UC_X86_REG_FPCW,0x027f);self.call(0x4a56a0);self.u.reg_write(UC_X86_REG_FPCW,0x007f)
        self.call(0x460600)
        self.initial_state=self.state();self.initializing=False

    def state(self):
        def name(index):
            if index>=len(self.hero['motions']):raise ValueError(f'Invalid hero motion index {index}')
            return self.hero['motions'][index]['name']
        return {'sourceAnimation':name(self.word(0x5660a4)),'sourceFrame':self.word(0x578d08),
                'animation':name(self.word(0x5660ac)),'targetFrame':self.word(0x578d0c),'blendFrames':self.word(0x566b70),'blendProgress':self.word(0x578d18),
                'phase':self.word(0x566b40),'drawPhase':self.word(0x566028),'health':self.word(0x4daad0),'deathMode':self.word(0x578d7c),'deathTicks':self.word(0x565c64),
                'movementMode':self.word(0x5661c0),'attached':bool(self.word(0x578de0)),
                'positionNative':self.read(0x578d24,'3f'),'yawUnits':self.read(0x578d1e,'H'),'bodyAlpha':self.read(0x566058,'B'),
                'completedDraw':{'sourceAnimation':name(self.word(0x566044)),'sourceFrame':self.word(0x566040),'animation':name(self.word(0x56604c)),'targetFrame':self.word(0x566048),'blendFrames':self.word(0x566054),'blendProgress':self.word(0x566050)},
                'retainedBodyPlacement':{'positionNative':self.read(0x56602c,'3f'),'packedAnglesHex':bytes(self.u.mem_read(0x566038,6)).hex(),'anglesRaw':self.read(0x566038,'3H')},
                'grounded':bool(self.word(0x566198)),'material':self.word(0x565914),'sampledMask':self.word(0x566b44)}

    def write_observer(self,u,access,address,size,value,data):
        if any(address<lo+n and lo<address+size for lo,n in PROTECTED):
            pc=u.reg_read(UC_X86_REG_EIP)
            assert pc in self.code_bytes, f'Unobserved protected writer {pc:08x}'
            self.protected_writes.append({'tick':self.tick,'initialization':self.initializing,'pc':f'{pc:08x}','address':f'{address:08x}','size':size,'value':value})

    def hook(self,u,address,size,data):
        expected=self.original(address,size);actual=bytes(u.mem_read(address,size))
        assert actual==expected,(hex(address),'original instruction changed')
        self.code_bytes[address]=actual.hex()
        while self.pending.get(address):
            name=self.pending[address].pop()
            self.events.append({'event':name+'-return','tick':self.tick,'eax':u.reg_read(UC_X86_REG_EAX),'state':self.state()})
        sp=u.reg_read(UC_X86_REG_ESP)
        observed={0x46a7b0:'dispatcher',0x45f4b0:'floor',0x45f320:'attach',0x468e00:'vehicle-motion',0x469380:'obstacle',0x464b90:'graph',0x4695f0:'draw',0x45d6f0:'input',0x4681e0:'vehicle-control',0x467ce0:'vehicle-hero-animation'}
        if address in observed:
            name=observed[address];self.call_counts[name]+=1
            self.events.append({'event':name+'-entry','tick':self.tick,'state':self.state()})
            target=self.word(sp)
            if target!=0x30000000:self.pending.setdefault(target,[]).append(name)
        if address==0x4696f6:self.events.append({'event':'body-publication-raw-fade','tick':self.tick,'rawFade':u.reg_read(UC_X86_REG_ESI)})
        if address in LEAVES:
            result,reason=LEAVES[address];self.substitutions[f'{address:08x}']+=1
            self.ret(result&0xffffffff);return
        if address==0x42ec60:raise RuntimeError('Original fatal diagnostic reached')
        if address==0x4a5600:
            key=self.word(sp+4);value=int((key==0 and 'forward' in self.held) or (key==1 and 'backward' in self.held))
            self.events.append({'event':'key-query','tick':self.tick,'key':key,'value':value});self.ret(value);return
        if address==0x444d60:
            point,normal,mask=self.read(sp+4,'3I')
            self.floor_query={'point':point,'normal':normal,'mask':mask,'query':self.read(point,'3f'),'above':self.read(sp+16,'f'),'injected':False}
        elif address==0x444e90:
            q=self.floor_query;assert q is not None
            if not q['injected']:
                q['injected']=True;x,y,z=q['query'];ox,_,oz=self.initial_position
                found=abs(x-ox)<=self.floor_extent and abs(z-oz)<=self.floor_extent and self.floor_y<=self.read(0x54dd64,'f')
                boarding=self.admission_enabled and q['mask']==9 and not self.word(0x578de0) and self.word(0x4daad0)>0
                material=3 if q['mask']==16 or self.word(0x578de0) else 0
                owner=self.obj if boarding else self.static_owner;category=int(boarding)
                face=self.snow_face if material==3 else self.flat_face
                if found:
                    self.write(0x54dd6c,'f',self.floor_y,reason='controlled floor output')
                    self.write(q['normal'],'4f3I',0,1,0,-self.floor_y,face,category,owner,reason='controlled floor output')
                self.events.append({'event':'controlled-floor-query','tick':self.tick,**{k:v for k,v in q.items() if k not in ('point','normal','injected')},'found':found,'category':category,'selectedOwner':self.case['selectedOwner']['sourceOffset'] if boarding else 'synthetic static','material':material,'height':self.floor_y})
            self.substitutions['00444e90']+=1;self.ret(0)
        elif address==0x423820:
            self.write(self.word(sp+4),'3f',0,0,0,reason='ordinary body query output')
            self.substitutions['00423820']+=1;self.ret(1)
        elif address==0x425240:
            output,maximum,center=self.read(sp+4,'3I');radius=self.read(sp+16,'f');mask=self.word(sp+20)
            assert self.word(0x578de0)==self.obj and maximum==128 and radius==10 and mask==0x15
            hit=self.case['branch']=='hit' and not self.hit_delivered
            if hit:
                # Native sphere result is36bytes, owner at+24 (469380 reads it).
                self.write(output,'9I',0,0,0,0,self.obstacle_face,0,self.obstacle_owner,0,0,reason='controlled contact output')
                self.hit_delivered=True
            self.events.append({'event':'controlled-obstacle-query','tick':self.tick,'center':self.read(center,'3f'),'radius':radius,'mask':mask,'maximum':maximum,'contacts':int(hit),'contactBytes':bytes(u.mem_read(output,36)).hex() if hit else None})
            self.substitutions['00425240']+=1;self.ret(int(hit))

    def run(self):
        compare_keys=['sourceAnimation','sourceFrame','animation','targetFrame','blendFrames','blendProgress','phase']
        for row in self.case['rows']:
            self.tick=row['tick'];self.held=set(row['held'])
            assert self.held.issubset({'forward','backward'}) and len(self.held)<2
            self.admission_enabled=self.tick==self.case['admissionTick']
            if self.admission_enabled:
                before=self.state();assert before['phase']==4
                assert before['completedDraw']['sourceAnimation']=='run' and before['completedDraw']['sourceFrame']==7
                assert before['completedDraw']['animation']=='back' and before['completedDraw']['targetFrame']==0
            self.write(0x557d3c,'I',self.tick,reason='external world clock')
            self.events=[];self.call(0x46a7b0);after=self.state()
            result={'tick':self.tick,'held':sorted(self.held),'native':after,'events':self.events.copy()}
            self.rows.append(result)
            if self.tick<self.case['admissionTick']:
                expected=row['after'];diff={key:[expected[key],after[key]] for key in compare_keys if expected[key]!=after[key]}
                for key in compare_keys[:-1]:
                    if expected['completedDraw'][key]!=after['completedDraw'][key]:
                        diff['completedDraw.'+key]=[expected['completedDraw'][key],after['completedDraw'][key]]
                result['preAdmissionSelectorDifferences']=diff
                if diff:raise RuntimeError(f'Pre-admission original/port selector difference at tick{self.tick}: {diff}')
        assert self.call_counts['attach']==1
        final=self.state()
        if self.case['branch']=='hit':
            assert self.hit_delivered and final['health']==0 and final['deathMode']==2 and not final['attached']
            assert final['completedDraw']['sourceAnimation']=='run' and final['completedDraw']['sourceFrame']==7
            assert final['completedDraw']['animation']=='back' and final['completedDraw']['targetFrame']==0
            assert final['animation']=='falldie'
        else:
            assert final['health']==100 and not final['deathMode'] and final['attached']
            assert final['completedDraw']['animation'].startswith('decha.')
        return final

    def receipt(self):
        try:
            last_state=self.state()
        except Exception as error:
            last_state={'observationError':str(error),'pc':f'{self.u.reg_read(UC_X86_REG_EIP):08x}'}
        return {'scene':self.case['scene'],'branch':self.case['branch'],'selectedOwner':self.case['selectedOwner'],
                'initialState':getattr(self,'initial_state',None),'initializationWrites':self.initializations,
                'ruleRecords':getattr(self,'rule_records',[]),'conditionTable':getattr(self,'condition_table',{}),
                'rows':self.rows,'lastState':last_state,'callCounts':dict(self.call_counts),'substitutionCounts':dict(self.substitutions),
                'protectedNativeWrites':self.protected_writes,
                'executedOriginalInstructions':[{'address':f'{a:08x}','bytes':b} for a,b in sorted(self.code_bytes.items())]}


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--admission',required=True,type=Path)
    parser.add_argument('--trace',required=True,type=Path)
    parser.add_argument('--output',required=True,type=Path)
    args=parser.parse_args();assert not args.output.exists()
    admission=json.loads(args.admission.read_text())
    for path,digest in admission['inputs'].items():assert sha(ROOT/path)==digest,path
    assert admission['inputs'][str(Path(__file__).relative_to(ROOT))]==sha(__file__)
    assert admission['inputs'][str(args.trace)]==sha(args.trace)
    assert sha(ROOT/DESIGN)==DESIGN_SHA and sha(ROOT/IMAGE)==IMAGE_SHA
    trace=json.loads(args.trace.read_text());assert trace['status']=='complete'
    assert len(trace['cases'])==4
    binary=(ROOT/IMAGE).read_bytes();results=[]
    snapshot=args.output.with_suffix('.helper.py');assert not snapshot.exists();snapshot.write_bytes(Path(__file__).read_bytes())
    report={'schema':1,'status':'incomplete','design':{'path':DESIGN,'sha256':DESIGN_SHA},
            'admission':{'path':str(args.admission),'sha256':sha(args.admission)},'trace':{'path':str(args.trace),'sha256':sha(args.trace)},
            'helper':{'path':str(snapshot),'sha256':sha(snapshot)},'binarySha256':IMAGE_SHA,
            'worldClock':'557d3c supplied by harness from frozen tick trace;566b40 advanced only by original instructions.',
            'controlledLeaves':{f'{a:08x}':reason for a,(_,reason) in LEAVES.items()},
            'limits':['Controlled finite floor and synthetic selected-owner/contact outputs; no shipped-world route or physical boarding proof.',
                      'No particle controller/pool/expiry/reuse execution; body-retention prerequisite only.',
                      'Animation sound, particles, unrelated no-water/no-zone/no-ledge subsystems are explicitly absent.'],
            'cases':results,'failures':[]}
    design=json.loads((ROOT/DESIGN).read_text())
    owners={row['scene']:row for row in design['selectedOwners']}
    for raw_case in trace['cases']:
        assert raw_case['status']=='complete'
        owner=owners[raw_case['scene']]
        assert raw_case['owner']==owner['sourceOffset']
        initial=raw_case['initial']['state']
        case={'scene':raw_case['scene'],'branch':raw_case['branch'],'selectedOwner':owner,
              'admissionTick':trace['admissionTick'],
              'initial':{'positionNative':initial['nativePosition'],'yawUnits':initial['yaw'],
                         'floorHeightNative':initial['floorHeight'],'floorHalfExtent':2048},
              'rows':[{**row,'after':{**row['after']['live'],'phase':row['after']['phase'],'completedDraw':row['after']['completedDraw']}} for row in raw_case['rows']]}
        assert case['initial']['positionNative']==owner['nativePosition']
        assert case['initial']['floorHeightNative']==owner['nativePosition'][1]
        kernel=None
        try:
            assert len(case['rows'])<=544 and case['rows'][-1]['tick']-case['admissionTick']<=32
            kernel=Replay(binary,case);kernel.initialize();kernel.run();result=kernel.receipt();result['status']='complete';results.append(result)
        except Exception as error:
            if kernel is not None:
                result=kernel.receipt();result['status']='failed';results.append(result)
            report['failures'].append({'scene':case.get('scene'),'branch':case.get('branch'),'error':str(error),'traceback':traceback.format_exc()})
            break
    if not report['failures'] and len(results)==4:report['status']='complete'
    with args.output.open('x') as output:json.dump(report,output,indent=2,allow_nan=False);output.write('\n')
    print(json.dumps({'path':str(args.output),'sha256':sha(args.output),'status':report['status'],'cases':len(results),'failures':report['failures']}))


if __name__=='__main__':main()

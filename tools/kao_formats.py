"""Bounded parsers for supplied Kao (2000) Windows T8FM/T8LM/T83d assets.
Format leads: Flower35/ZookieWizard source/denis and KangurkoweProgramiki.
Output uses Three.js RH Y-up: maps (x,y,-z), models (x,z,-y), original units.
"""
from __future__ import annotations
import struct, math, re, hashlib
from pathlib import PurePosixPath

class FormatError(ValueError): pass
class Reader:
    def __init__(self,data,label='data'): self.data=data; self.pos=0; self.label=label
    def read(self,n):
        if n<0 or self.pos+n>len(self.data): raise FormatError(f'{self.label}: truncated at {self.pos:#x}, requested {n}')
        x=self.data[self.pos:self.pos+n]; self.pos+=n; return x
    def unpack(self,fmt): return struct.unpack('<'+fmt,self.read(struct.calcsize('<'+fmt)))
    def u32(self): return self.unpack('I')[0]
    def text(self,n): return self.read(n).split(b'\0')[0].decode('cp1252')
    def magic(self,s):
        x=self.read(len(s))
        if x!=s: raise FormatError(f'{self.label}: {self.pos-len(s):#x}: expected {s!r}, got {x!r}')
    def end(self):
        if self.pos!=len(self.data): raise FormatError(f'{self.label}: {len(self.data)-self.pos} trailing bytes')

def xyz(v): return [v[0],v[1],-v[2]]
def read_savegame(data,label='savegame.bin'):
    """Authored startup state004a4310/00429a10; camera retains native XYZ."""
    r=Reader(data,label);v=r.unpack('3f3H');result={'spawn':{'position':xyz(v[:3]),'rotationRaw':list(v[3:])}}
    if len(data)==18:return result
    result['spawn']['enabled']=r.u32()
    #004a4310 consumes five legacy DWORDs without using their values.
    r.read(20);camera={}
    for name,fmt in [('position','3f'),('angles','3H'),('enabled','I'),('smoothing','I'),('endpoint','3f'),('endpointYaw','H'),('smooth','3f'),('smoothYaw','H'),('configAngle','H'),('follow','I'),('currentYaw','H'),('currentDistance','f'),('currentHeight','f')]:
        value=r.unpack(fmt);camera[name]=list(value)if len(value)>1 else value[0]
    camera.update({'source':label,'sourceOffset':42,'sourceLength':70,'sourceSha256':hashlib.sha256(data).hexdigest(),'coordinates':'native_Y_up','evidence':['004a4310','00429a10']})
    result['authoredCamera']=camera;return result
def flat(rows): return [x for row in rows for x in row]
def safe_path(name):
    name=name.replace('\\','/')
    p=PurePosixPath(name)
    if p.is_absolute() or '..' in p.parts or ':' in name or not name or p.as_posix()=='.': raise FormatError(f'Unsafe member name {name!r}')
    return p.as_posix()
def pak_members(data):
    if len(data)<12: raise FormatError('Missing PAK footer')
    count,offset,magic=struct.unpack('<II4s',data[-12:])
    if magic!=b'T8FM' or offset+count*88!=len(data)-12: raise FormatError('Invalid T8FM table')
    result=[]; seen=set()
    for i in range(count):
        raw,pos,size=struct.unpack_from('<80sII',data,offset+i*88)
        name=safe_path(raw.split(b'\0')[0].decode('cp1252'))
        if name.lower() in seen or pos+size>offset: raise FormatError(f'Invalid PAK member {name}')
        seen.add(name.lower()); result.append((name,pos,size))
    return result

def triangle_strip(n):
    return [(i,i+1+(i%2),i+2-(i%2)) for i in range(n-2)]

def read_track(r):
    result={'header':r.unpack('4I'),'groups':[]}
    for stride in (60,88,16,8,16,16):
        n=r.u32(); result['groups'].append({'count':n,'stride':stride,'data':r.read(n*stride).hex()})
    position_mode,rotation_mode,frames,loop=result['header']
    result.update(positionMode=position_mode,rotationMode=rotation_mode,frameCount=frames,loop=bool(loop),frameTicks=4)
    group=result['groups'][0];data=bytes.fromhex(group['data']);keys=[]
    for i in range(group['count']):
        v=struct.unpack_from('<i14f',data,i*60)
        keys.append({'frame':v[0],'position':xyz(v[1:4]),'incoming':xyz(v[4:7]),'outgoing':xyz(v[7:10]),'tension':v[10],'continuity':v[11],'bias':v[12],'easeIn':v[13],'easeOut':v[14]})
    if not keys or any(k['frame']<0 or k['frame']>=frames for k in keys) or any(a['frame']>=b['frame'] for a,b in zip(keys,keys[1:])):raise FormatError('Invalid moving-object translation keys')
    prepare_position_tangents(keys,frames,bool(loop));result['positionKeys']=keys
    group=result['groups'][1];data=bytes.fromhex(group['data']);rot=[]
    for i in range(group['count']):
        v=struct.unpack_from('<i21f',data,i*88);rot.append({'frame':v[0],'axisRaw':list(v[5:8]),'angleDegrees':v[8],'tension':v[17],'continuity':v[18],'bias':v[19],'easeIn':v[20],'easeOut':v[21]})
    result['rotationKeys']=rot
    result['evidence']='native 0x4541e0 header; 0x44ef30/0x44f270 tangents; 0x44ff50/0x44fc00 evaluator; 0x451420 transform'
    return result

def prepare_position_tangents(keys,frames,loop):
    """TCB tangents from native 0x44ef30 and 0x44f270, in map output axes."""
    def interior(a,b,c):
        span=(c['frame']-a['frame'])*0.5
        left=(b['frame']-a['frame'])/span;right=(c['frame']-b['frame'])/span
        cont=b['continuity'];magnitude=abs(cont);left=magnitude+left-magnitude*left;right=magnitude+right-magnitude*right
        tension=(1-b['tension'])*0.5;minus=tension*(1-cont);plus=tension*(1+cont);bias=b['bias']
        for i in range(3):
            before=b['position'][i]-a['position'][i];after=c['position'][i]-b['position'][i]
            b['incoming'][i]=(before*minus*(1+bias)+after*plus*(1-bias))*left
            b['outgoing'][i]=(before*plus*(1+bias)+after*minus*(1-bias))*right
    n=len(keys)
    if n==1:keys[0]['incoming']=[0,0,0];keys[0]['outgoing']=[0,0,0];return
    if loop:
        interior({**keys[-1],'frame':keys[-1]['frame']-frames},keys[0],keys[1])
        for i in range(1,n-1):interior(keys[i-1],keys[i],keys[i+1])
        interior(keys[-2],keys[-1],{**keys[0],'frame':keys[0]['frame']+frames});return
    if n==2:
        for i in range(3):
            delta=keys[1]['position'][i]-keys[0]['position'][i]
            keys[0]['outgoing'][i]=(1-keys[0]['tension'])*delta;keys[1]['incoming'][i]=(1-keys[1]['tension'])*delta
        return
    for i in range(1,n-1):interior(keys[i-1],keys[i],keys[i+1])
    for a,b,c,end,field in ((keys[0],keys[1],keys[2],keys[0],'outgoing'),(keys[-1],keys[-2],keys[-3],keys[-1],'incoming')):
        dt=abs(b['frame']-a['frame']);span=abs(c['frame']-a['frame']);sign=1 if field=='outgoing' else -1
        for i in range(3):
            whole=(c['position'][i]-a['position'][i])*sign;near=(b['position'][i]-a['position'][i])*sign;half=whole*0.5
            end[field][i]=(1-end['tension'])*(half+whole*(0.25-dt/(span*2))+(near-half)*1.5)

def read_level(data,label='map-win.bin'):
    r=Reader(data,label);r.magic(b'T8LM');version=r.u32()
    if version!=70: raise FormatError(f'Unsupported T8LM version {version}')
    out={'schema':1,'source':label,'coordinates':'RH_Y_up_x_y_minus_z','units':'original','textures':[],'meshes':[],'collisions':[],'proxies':[],'zones':[],'bonuses':[],'billboards':[],'motionObjects':[],'soundObjects':[]}
    out['objectStates']=[]
    r.magic(b'TEXN');n=r.u32()
    for _ in range(n):
        name=r.text(8);w,h,alpha,kind,dummy=r.unpack('HHBBH');out['textures'].append({'name':name,'width':w,'height':h,'transparent':bool(alpha),'type':kind,'url':f'/assets/images/world/textures/8bit/{name}.bmp.png'})
    r.magic(b'smpl');out['ambientSamples']=[{'name':r.text(8),'unknown':r.u32()} for _ in range(r.u32())]
    r.magic(b'WOBJ');counts=r.unpack('5I');world=[{'name':r.text(32),'vertexCount':r.u32()} for _ in range(counts[0])];out['worldObjects']=world
    for kind,count in zip(('static','pushable','moving'),counts[1:4]):
        for _ in range(count):
            objoff=r.pos;flags,damage,nv,nf1,nf2=r.unpack('5I');name=r.text(32);sample_id,near,far=r.unpack('iff');bounds=r.unpack('6f')
            a,b=xyz(bounds[:3]),xyz(bounds[3:]);source_bounds={'min':[min(x,y) for x,y in zip(a,b)],'max':[max(x,y) for x,y in zip(a,b)]}
            out['objectStates'].append({'id':objoff,'object':('o_' if kind=='moving' else 'x_')+name.lower(),'name':name,'kind':kind,'flags':flags,'damage':damage,'bounds':source_bounds,'local':kind=='moving'})
            if sample_id>=0:
                if sample_id>=len(out['ambientSamples']):raise FormatError('Invalid object sound sample')
                center=xyz([(bounds[i]+bounds[i+3])*0.5 for i in range(3)])
                out['soundObjects'].append({'id':objoff,'object':('o_' if kind=='moving' else 'x_')+name.lower(),'name':name,'kind':kind,'flags':flags,'sample':out['ambientSamples'][sample_id]['name'].lower(),'sampleIndex':sample_id,'near':near,'far':far,'center':center,'local':kind=='moving','autoPlay':bool(flags&0x40000)})
            rows=[r.unpack('3f4B') for _ in range(nv)];positions=[xyz(x[:3]) for x in rows]; colors=[[x[5]/255,x[4]/255,x[3]/255] for x in rows]
            faces=[r.unpack('4f4H2I') for _ in range(nf1+nf2)]
            ci=[];ct=[];ct_raw=[];planes=[];polygons=[];face_indices=[]
            for f in faces:
                plane=[f[0],f[1],-f[2],f[3]]
                a,b,c,d=f[4:8];ft=f[8];face_indices.append(len(polygons));polygons.append([d,c,b,a] if ft&64 else [c,b,a]);ci.extend((c,b,a));ct.append(ft&0xbfff);ct_raw.append(ft);planes.append(plane)
                if ft&64:ci.extend((c,a,d));ct.append(ft&0xbfff);ct_raw.append(ft);planes.append(plane);face_indices.append(len(polygons)-1)
            out['collisions'].append({'name':name,'kind':kind,'flags':flags,'damage':damage,'positions':flat(positions),'indices':ci,'types':ct,'typesRaw':ct_raw,'planes':planes,'polygons':polygons,'faceIndices':face_indices,'sourceOffset':objoff,'bounds':source_bounds})
            tracks=[]
            if kind=='moving':r.magic(b'KEYS');tracks=[read_track(r) for _ in range(r.u32())]
            if tracks:
                out['motionObjects'].append({'id':objoff,'name':name,'flags':flags,'tracks':tracks,'position':tracks[0]['positionKeys'][0]['position'],'coordinates':'local mesh; world track transform'})
                out['collisions'][-1]['motionId']=objoff
            unknown_words=r.unpack(str(r.u32())+'H')
            b0,t0,u0,b1,t1,u1=r.unpack('6I');display_start=r.pos;stream=Reader(r.read(b0+b1),f'{label}:{name} display')
            for tex in range(t0+t1):
                block_offset=display_start+stream.pos;ti,info=stream.unpack('2H')
                # 46dda0/470a50: low bits select blend/culling. The two
                # counted blocks are world passes, not sidedness/opacity.
                group={'name':name,'kind':kind,'flags':flags,'texture':ti,'displayPass':int(tex>=t0),'displayOrder':tex,'blendMode':(info>>1)&3,'doubleSided':bool(info&1),'rawDisplayInfo':info,'displaySourceOffset':block_offset,'positions':[],'uvs':[],'colors':[],'alphaBytes':[],'indices':[],'strips':[],'sourceOffset':objoff}
                if flags&0x10:group['sourceIndices']=[]
                if tracks:group['tracks']=tracks;group['motionId']=objoff
                for _ in range(info//8):
                    strip_offset=display_start+stream.pos;n,alpha=stream.unpack('2B');verts=[stream.unpack('3H') for _ in range(n)];base=len(group['positions'])//3;index_start=len(group['indices'])
                    for vi,u,v in verts:
                        if vi>=nv:raise FormatError(f'{name}: vertex index {vi}>={nv}')
                        group['positions'].extend(positions[vi]);group['colors'].extend(colors[vi]);group['alphaBytes'].append(alpha);group['uvs'].extend((u/256,1-v/256))
                        if flags&0x10:group['sourceIndices'].append(vi)
                    for a,b,c in triangle_strip(n):group['indices'].extend((base+c,base+b,base+a))
                    group['strips'].append({'start':index_start,'count':len(group['indices'])-index_start,'alpha':alpha,'vertexStart':base,'vertexCount':n,'sourceOffset':strip_offset})
                out['meshes'].append(group)
            stream.end()
    for _ in range(counts[4]):
        objoff=r.pos
        name=r.text(32);idx=r.u32();position=xyz(r.unpack('3f'));scale=r.unpack('f')[0];rotation=r.unpack('3H');dummy=r.unpack('H')[0];flags,damage,sample_id,near,far=r.unpack('IIiff')
        if idx>=len(world):raise FormatError('Invalid world object index')
        colors=r.read(world[idx]['vertexCount']*4)
        out['proxies'].append({'name':name,'model':world[idx]['name'],'position':position,'scale':scale,'rotationRaw':rotation,'flags':flags,'damage':damage,'colorsBGRA':list(colors),'sourceOffset':objoff})
        out['objectStates'].append({'id':objoff,'object':'a_'+name.lower(),'name':name,'kind':'proxy','flags':flags,'damage':damage,'bounds':None,'local':False,'boundsSource':'current animated world bounds'})
        if sample_id>=0:
            if sample_id>=len(out['ambientSamples']):raise FormatError('Invalid proxy sound sample')
            out['soundObjects'].append({'object':'a_'+name.lower(),'name':name,'kind':'proxy','flags':flags,'sample':out['ambientSamples'][sample_id]['name'].lower(),'sampleIndex':sample_id,'near':near,'far':far,'center':None,'local':False,'autoPlay':bool(flags&0x40000),'positionSource':'current animated world bounds center'})
    r.magic(b'LGHT');lights=r.unpack('4I')
    if any(lights):raise FormatError('Nonempty light section unsupported')
    r.magic(b'EVNZ')
    for _ in range(r.u32()):
        name=r.text(32);low=xyz(r.unpack('3f'));high=xyz(r.unpack('3f'));sid,kind=r.unpack('iI')
        out['zones'].append({'name':name,'min':[min(a,b) for a,b in zip(low,high)],'max':[max(a,b) for a,b in zip(low,high)],'sample':sid,'type':kind})
    r.magic(b'bb2d')
    for _ in range(r.u32()):
        pos=xyz(r.unpack('3f'));difficulty=r.u32();a=r.unpack('8f');b=r.unpack('8H');texture=r.unpack('H')[0];c=r.unpack('5H');name=r.text(32);d=r.unpack('4I');out['billboards'].append({'name':name,'position':pos,'difficulty':difficulty,'texture':texture,'cornersRaw':a,'uvRaw':b,'unknown':list(c)+list(d)})
    r.magic(b'bns!')
    for _ in range(r.u32()):
        pos=xyz(r.unpack('3f'));difficulty,kind=r.unpack('2I');out['bonuses'].append({'position':pos,'difficulty':difficulty,'type':kind})
    r.magic(b'FINI');r.end();out['sourceBytesConsumed']=r.pos
    return out

def model_xyz(v): return [v[0],v[2],-v[1]]

def f32(v): return struct.unpack('<f',struct.pack('<f',v))[0]

# Native 0x401299 builds one 8192-entry sine table and appends its first
# quarter. Cosine is the same table at +2048, including its forced axes.
_MODEL_SIN=[f32(math.sin(i*0.0007669904152862728)) for i in range(8192)]
for _i,_v in ((0,0.0),(2048,1.0),(4096,0.0),(6144,-1.0)): _MODEL_SIN[_i]=_v
_MODEL_SIN+=_MODEL_SIN[:2048]

def model_key_quaternion(key):
    """Native 0x410590 packed-key quaternion, before row-vector transform."""
    ix=((-key[2])&65535)>>4;iy=key[3]>>4;iz=((-key[4])&65535)>>4
    sx,cx=_MODEL_SIN[ix],_MODEL_SIN[ix+2048];sy,cy=_MODEL_SIN[iy],_MODEL_SIN[iy+2048];sz,cz=_MODEL_SIN[iz],_MODEL_SIN[iz+2048]
    cc=f32(cx*cz);sc=f32(sx*cz);cs=f32(cx*sz);ss=f32(sx*sz)
    q=[f32(cy*sc-sy*cs),f32(-(sy*cc+cy*ss)),f32(cy*cs-sy*sc),f32(cy*cc+sy*ss)]
    # Native interpolator 0x498400 normalizes, even at a key boundary.
    norm=math.sqrt(sum(v*v for v in q))
    return [f32(v/norm) for v in q]

def pose_vertices(objects,keys):
    result=[]
    for oi,obj in enumerate(objects):
        if not obj['groups']:continue
        key=keys[oi] if keys else None
        if not key:result.extend(model_xyz(v) for v in obj['groups'][0]);continue
        low,high,rx,ry,rz,tx,ty,tz=key;vg=low|((high&127)<<8)
        if vg>=len(obj['groups']):raise FormatError(f'Invalid vertex group {vg} in {obj["name"]}')
        qx,qy,qz,qw=model_key_quaternion(key);s=-1 if high&128 else 1
        for x,y,z in obj['groups'][vg]:
            # 0x4980a0 produces a row-vector matrix; 0x494e60 applies it.
            px=x*(1-2*(qy*qy+qz*qz))+y*2*(qx*qy+qz*qw)+z*2*(qx*qz-qy*qw)
            py=x*2*(qx*qy-qz*qw)+y*(1-2*(qx*qx+qz*qz))+z*2*(qy*qz+qx*qw)
            pz=x*2*(qx*qz+qy*qw)+y*2*(qy*qz-qx*qw)+z*(1-2*(qx*qx+qy*qy))
            result.append(model_xyz((tx+s*px,ty+s*py,tz+s*pz)))
    return result

def read_model(data,label='output.bin'):
    r=Reader(data,label);r.magic(b'T83d');version=r.u32()
    if version!=12:raise FormatError(f'Unsupported model version {version}')
    unknown,nobj,nface,nmotion,ncmd1,ncmd2=r.unpack('6I');command_vertices=r.u32();bound_box=list(r.unpack('10f'));objects=[]
    for _ in range(nobj):
        nv,ng=r.unpack('2I');name=r.text(32);parent=r.unpack('i')[0];objects.append({'name':name,'vertexCount':nv,'groupCount':ng,'parentIndex':parent,'groups':[]})
    collision_faces=[r.unpack('8H') for _ in range(nface)]
    for obj in objects:
        obj['groups']=[[list(r.unpack('4f')[:3]) for _ in range(obj['vertexCount'])] for _ in range(obj['groupCount'])]
    motions=[]
    for _ in range(nmotion):
        n=r.u32();name=r.text(32);motions.append({'name':name,'frameCount':n})
    for m in motions:
        m['keys']=[[list(r.unpack('BB3H3f')) for _ in range(nobj)] for _ in range(m['frameCount'])]
        for keys in m['keys']:
            for obj,key in zip(objects,keys):
                group=key[0]|((key[1]&127)<<8)
                if obj['groups'] and group>=len(obj['groups']):raise FormatError(f'{label}: invalid group {group} in {obj["name"]}')
    for m in motions:m['rootMotion']=[list(r.unpack('3f')) for _ in range(m['frameCount'])]
    for m in motions:m['frameBoundsRaw']=[list(r.unpack('10f')) for _ in range(m['frameCount'])]
    commands=[]
    for i in range(ncmd1+ncmd2):
        n,alpha=r.unpack('bB');verts=[r.unpack('HBB') for _ in range(abs(n))];commands.append({'mode':'strip' if n<0 else 'fan','alpha':alpha,'doubleSided':i>=ncmd1,'vertices':verts})
    r.magic(b'T83d');r.end()
    positions=pose_vertices(objects,motions[0]['keys'][0] if motions else None);mesh={'positions':[],'uvs':[],'indices':[],'sourceIndices':[],'sourcePositions':flat(positions)}
    for cmd in commands:
        base=len(mesh['positions'])//3
        for vi,u,v in cmd['vertices']:
            if vi>=len(positions):raise FormatError(f'Invalid model vertex {vi}')
            mesh['positions'].extend(positions[vi]);mesh['uvs'].extend((u/256,1-v/256));mesh['sourceIndices'].append(vi)
        n=len(cmd['vertices']);tris=triangle_strip(n) if cmd['mode']=='strip' else [(0,i+1,i+2) for i in range(n-2)]
        for a,b,c in tris:mesh['indices'].extend((base+a,base+b,base+c))
    return {'schema':1,'source':label,'coordinates':'RH_Y_up_model_x_z_minus_y','units':'original','modelFlags':unknown,'boundBoxRaw':bound_box,'commandVertexCount':command_vertices,'mesh':mesh,'objects':objects,'motions':motions,'commands':commands,'facesRaw':[list(f) for f in collision_faces],'normalFaces':[[f[0],f[2],f[4]] for f in collision_faces],'lightingEvidence':'native 0x415580: equal-weight unit face normals, camera-space X lookup, byte RGB modulation','sourceBytesConsumed':r.pos}

def read_sound_events(text,motions,prefix):
    """0x45a660: proportionally remap reference frame counts; last cue wins."""
    result={};warnings=[];names={m['name'].lower():i for i,m in enumerate(motions)}
    for number,line in enumerate(text.splitlines(),1):
        line=line.split('//',1)[0].strip()
        if not line:continue
        match=re.fullmatch(r'(\S+)\s+(\d+)\s*/\s*(\d+)\s+(\S+)',line)
        if not match:warnings.append({'line':number,'reason':'unparsed','text':line});continue
        name,a,b,sample=match.groups();a,b=int(a),int(b);idx=names.get(name.lower())
        if idx is None:
            index_match=re.fullmatch(r'(?:#|mtn#)(\d+)',name,re.I)
            if index_match:idx=int(index_match[1])
        if idx is None or idx>=len(motions) or a>=b or len(sample)>8:
            warnings.append({'line':number,'reason':'invalid animation, frame ratio or sample','text':line});continue
        m=motions[idx];frame=(a*m['frameCount'])//b
        result[(idx,frame)]={'motion':m['name'],'motionIndex':idx,'frame':frame,'ratio':[a,b],'sample':prefix+sample.lower()}
    return list(result.values()),warnings

def read_wave_metadata(data):
    r=Reader(data,'WAVE');r.magic(b'RIFF');size=r.u32();r.magic(b'WAVE')
    if size+8>len(data):raise FormatError('Truncated RIFF')
    fmt=None;data_size=None;loop_start=loop_end=0
    while r.pos+8<=size+8:
        kind=r.read(4);n=r.u32();body=r.read(n)
        if n&1:r.read(1)
        if kind==b'fmt ':
            if n<16:raise FormatError('Truncated PCM format')
            tag,channels,rate,byte_rate,align,bits=struct.unpack_from('<HHIIHH',body)
            if tag!=1:raise FormatError('Only original PCM WAV is supported')
            fmt={'sampleRate':rate,'channels':channels,'bitsPerSample':bits,'blockAlign':align}
        elif kind==b'data':data_size=n
        elif kind==b'smpl' and n==60:loop_start,loop_end=struct.unpack_from('<II',body,44)
    if fmt is None or data_size is None:raise FormatError('Missing WAV format/data')
    samples=data_size//fmt.pop('blockAlign');fmt.update(samples=samples,duration=samples/fmt['sampleRate'],loop=bool(loop_start or loop_end),sourceLoopStart=loop_start,sourceLoopEnd=loop_end)
    # Native 0x49d800 retains only the boolean; 0x49db40 loops the entire buffer.
    return fmt

def decode_text(data):
    """Inverse of native 0x4a4870 loop (binary-agent disassembly evidence)."""
    previous=0x12;out=bytearray()
    for i,b in enumerate(data):out.append(((b^b'tate'[i%4])-previous)&255);previous=b
    return bytes(out)

def read_procedural(data,label='texture.pt'):
    """Native fixed-size procedural texture struct, loader 0x494050.

    Only mode 1's stateless water kernel is currently reconstructed. Original
    emission points/other fields remain preserved in the untouched PT member.
    """
    if len(data)!=0x2750:raise FormatError(f'{label}: expected 0x2750-byte procedural texture')
    width,height=struct.unpack_from('<2I',data,0x203c)
    if any(v not in (16,32,64,128,256) for v in (width,height)):raise FormatError(f'{label}: unsupported procedural dimensions')
    mode=struct.unpack_from('<I',data,0x204c)[0]
    return {'source':label,'mode':mode,'width':width,'height':height,
            'scroll':list(struct.unpack_from('<2i',data,0x30)),
            'amplitude':list(data[0x2059:0x205b]),
            'frequency':[data[0x205c],data[0x205b]],
            'speed':struct.unpack_from('<H',data,0x205d)[0],
            'paletteRGB':list(data[0x2450:0x2750]),
            'tickDivisor':8,'phaseWrap':65536,
            'supported':mode==1,'sourceBytesConsumed':len(data),
            'evidence':'native 0x494050 loader; 0x4946d0 water kernel; 0x494c00 timing'}

def read_camera(data,label='camera.bin'):
    r=Reader(data,label);r.magic(b'T8CK');version,count=r.unpack('2I')
    if version!=2:raise FormatError('Unsupported T8CK version')
    frames=r.u32();headers=[]
    for _ in range(count):
        h={'frameCount':frames,'name':r.text(32)}
        h['keysRaw']=[list(r.unpack('BB3H3f')) for _ in range(frames)]
        h['worldMatrices']=[camera_matrix(k) for k in h['keysRaw']]
        h['positions']=[m[12:15] for m in h['worldMatrices']]
        headers.append(h)
    r.magic(b'fini');r.end();return {'version':version,'tracks':headers,'source':label,'orientationStatus':'native 0x42a370 + 0x4106c0 + 0x4980a0 + axis matrix 0x4cde7c reconstructed; runtime comparison pending'}


def camera_matrix(key):
    """Three column-major world matrix from native camera pipeline.
    Native row pipeline V=inverse(M*swapYZ)*Ry(pi)*scaleX(-1).
    World and camera-view forward conversion F gives camera world M*swapYZ*F.
    """
    _,mode,rx,ry,rz,x,y,z=key
    # Native deliberately quantizes angles by shifting unsigned half-angle.
    ax=(((-rx)&65535)>>1)*math.pi/32768
    ay=(ry>>1)*math.pi/32768
    az=(((-rz)&65535)>>1)*math.pi/32768
    sx,cx=math.sin(ax),math.cos(ax);sy,cy=math.sin(ay),math.cos(ay);sz,cz=math.sin(az),math.cos(az)
    qx=cy*sx*cz-sy*sz*cx;qy=-(sy*cx*cz+cy*sx*sz);qz=cy*sz*cx-sy*sx*cz;qw=cy*cx*cz+sy*sx*sz
    m=[[1-2*(qy*qy+qz*qz),2*(qx*qy-qz*qw),2*(qx*qz+qy*qw),0],[2*(qx*qy+qz*qw),1-2*(qx*qx+qz*qz),2*(qy*qz-qx*qw),0],[2*(qx*qz-qy*qw),2*(qy*qz+qx*qw),1-2*(qx*qx+qy*qy),0],[x,y,z,1]]
    if mode&128:
        for row in m[:3]:
            for j in range(3):row[j]*=-1
    # Right swapYZ then right F. Native +Z view becomes Three -Z view.
    m=[[row[0],row[2],-row[1],row[3]] for row in m]
    return flat(m)

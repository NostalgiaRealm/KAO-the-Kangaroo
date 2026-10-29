"""Read-only original mixer observer; no COM calls, patching or state writes."""
import os,struct,math

def observe(fd):
 def unpack(a,fmt):return struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),a))
 def u(a):return unpack(a,'I')[0]
 def f(a):
  value=unpack(a,'f')[0]
  return value if math.isfinite(value) else None
 def v(a):return list(unpack(a,'fff'))
 physical=[];ids=set();raw=os.pread(fd,32*0x24,0x5ccf98)
 for i in range(32):
  b=raw[i*0x24:(i+1)*0x24];words=struct.unpack('<9I',b)
  if words[2]:
   ids.add(words[6]);physical.append({'slot':i,'playing':words[1],'allocated':words[2],'rawVolume':struct.unpack_from('<f',b,12)[0],'frequencyRatio':struct.unpack_from('<f',b,16)[0],'pan':struct.unpack_from('<f',b,20)[0],'sampleId':words[6],'paused':words[8]})
 emitters=[];raw=os.pread(fd,300*0x54,0x5e7d38)
 for i in range(300):
  b=raw[i*0x54:(i+1)*0x54]
  if struct.unpack_from('<I',b)[0]:
   sid=struct.unpack_from('<I',b,0x3c)[0];ids.add(sid)
   emitters.append({'slot':i,'position':list(struct.unpack_from('<fff',b,4)),'near':struct.unpack_from('<I',b,0x28)[0],'far':struct.unpack_from('<I',b,0x2c)[0],'flags':struct.unpack_from('<I',b,0x30)[0],'physicalSlot':struct.unpack_from('<i',b,0x38)[0],'sampleId':sid,'fade':struct.unpack_from('<f',b,0x44)[0],'userVolume':struct.unpack_from('<f',b,0x4c)[0]})
 samples=[]
 for sid in sorted(ids):
  if sid>=1024:raise RuntimeError(f'Invalid sound sample id {sid}')
  a=0x5cd418+sid*0x58
  samples.append({'id':sid,'loop':u(a+4),'allocated':u(a+8),'name':os.pread(fd,64,a+12).split(b'\0')[0].decode('ascii',errors='replace'),'decodedBytes':u(a+0x50)})
 return {'musicVolume':f(0x4d5da4),'effectsVolume':f(0x4d5da0),'musicGainHundredthsDb':f(0x50bdd0),'musicGainRawBits':u(0x50bdd0),'musicPaused':u(0x4e4c9c),'musicPlaying':u(0x4e4c98),'musicChannels':u(0x5ccf7c),'effectRate':u(0x5ccf80),'effectBits':u(0x5ccf84),'listener':v(0x5e7d20),'listenerYaw':unpack(0x5e7d18,'H')[0],'physical':physical,'emitters':emitters,'samples':samples}

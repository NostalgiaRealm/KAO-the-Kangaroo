#!/usr/bin/env python3
"""Bounded read-only actor/attachment sample from the owned native menu."""
import argparse,json,os,struct,time
from pathlib import Path
from measure_reference_enemies import FIELDS

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('--pid',type=int,required=True);p.add_argument('--samples',type=int,default=96);p.add_argument('--output',type=Path,default=Path('evidence/reference/menu-actors-32bit.json'));a=p.parse_args()
 root=Path(__file__).resolve().parents[1];expected=str(root/'.local/reference/prefix/drive_c/Program Files (x86)/KAO the Kangaroo/kao.exe').encode()
 assert Path(f'/proc/{a.pid}/cmdline').read_bytes().split(b'\0')[0]==expected
 assert 2<=a.samples<=512
 fd=os.open(f'/proc/{a.pid}/mem',os.O_RDONLY)
 def read(address,fmt):
  values=struct.unpack('<'+fmt,os.pread(fd,struct.calcsize('<'+fmt),address));return values[0]if len(values)==1 else list(values)
 rows=[];last=None;started=time.monotonic()
 try:
  while len(rows)<a.samples and time.monotonic()-started<20:
   assert read(0x55ace8,'I')!=0 and read(0x55b07c,'I')==0,'Not the ordinary disabled-Denis menu'
   count=read(0x513c30,'I');assert count==4;raw=os.pread(fd,count*0x2e0,0x513c40)
   row={'tick':read(0x557d3c,'I'),'playerPosition':read(0x578d24,'3f'),'health':read(0x4daad0,'i'),'rngState':read(0x4cd5b8,'I'),'culling':read(0x55acf8,'I'),'farClip':read(0x55b1c8,'i'),'enemies':[],'attachments':[]}
   for i in range(count):
    actor={'index':i}
    for name,offset,fmt in FIELDS:
     values=struct.unpack_from('<'+fmt,raw,i*0x2e0+offset);actor[name]=values[0]if len(values)==1 else list(values)
    index=struct.unpack_from('<I',raw,i*0x2e0+4)[0];actor['characterIndex']=index;assert index<200;row['enemies'].append(actor)
    base=0x52b2f8+index*400;kind=read(base+0x8c,'i')
    if kind!=-1:
     attachment={'actorIndex':i,'characterIndex':index,'classId':kind,'active':read(base+0x90,'I'),'pending':read(base+0x94,'I'),'handle':read(base+0x98,'i'),'position':read(base+0xb4,'3f'),'sourceFrame':read(base+0x58,'f'),'sourceMotion':read(base+0x60,'I')}
     handle=attachment['handle']
     if 0<=handle<512:
      g=0x58d5a8+handle*0xe0;attachment['group']={'active':read(g+0x18,'I'),'position':read(g+0x1c,'3f'),'count':read(g,'I'),'age':read(g+0x88,'I'),'dying':read(g+0xdc,'I')}
     row['attachments'].append(attachment)
   if last and row['tick']!=last['tick']:rows.append(last)
   last=row;time.sleep(.0005)
 finally:os.close(fd)
 a.output.parent.mkdir(parents=True,exist_ok=True);a.output.write_text(json.dumps({'pid':a.pid,'exe':str(expected.decode()),'readOnly':True,'noInput':True,'bpp':32,'scope':'Last read per observed global tick; actor array is one pread, global/attachment fields are separate reads. Non-atomic sampling windows remain explicit. No input, state writes or debugger.','samples':rows},indent=2)+'\n')
 print(json.dumps({'samples':len(rows),'ticks':[rows[0]['tick'],rows[-1]['tick']]if rows else[],'path':str(a.output)}))
if __name__=='__main__':main()

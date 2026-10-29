const f = Math.fround;
const order = { static: 0, moving: 1, pushable: 2 };
const dotYZX = (v,p) => f(f(f(f(v[1]*p[1])+f(v[2]*p[2]))+f(v[0]*p[0]))+p[3]);
const dotZXY = (v,p) => f(f(f(f(v[2]*p[2])+f(v[0]*p[0]))+f(v[1]*p[1]))+p[3]);
const intersects = (a,b) => a.min.every((v,i) => v < b.max[i] && b.min[i] < a.max[i]);

/** 00424840/00424a00/00424bb0, with the live 007f x87 arithmetic.
 * scratch is the original persistent vertex-classification buffer. Points
 * within .01 of a plane leave their previous byte untouched. */
export function nativePolyhedronOverlap(query, owners, { objectMask=1, scratch=new Uint8Array(1024) }={}) {
  const center=query.bounds.min.map((v,i)=>f(f(v+query.bounds.max[i])*.5));
  const d=center.map((v,i)=>f(v-query.bounds.min[i]));
  const radius=f(Math.sqrt(f(f(f(d[0]*d[0])+f(d[2]*d[2]))+f(d[1]*d[1]))));
  for (const owner of owners) {
    if (owner===query || owner.id===query.id || ((owner.runtimeFlags||0)&(objectMask|0x60)) || !intersects(query.bounds,owner.bounds)) continue;
    for (const face of owner.faces) {
      if (face.type&0x4000 || Math.abs(dotYZX(center,face.plane))>radius) continue;
      const vertices=face.indices.map(i=>owner.vertices[i]);
      if ([0,1,2].some(axis=>vertices.every(v=>v[axis]<query.bounds.min[axis]) || vertices.every(v=>v[axis]>query.bounds.max[axis]))) continue;
      let mask=0;
      query.vertices.forEach((v,i)=>{const distance=dotYZX(v,face.plane);if(Math.abs(distance)>=.01){const side=distance<0?1:4;scratch[i]=side;mask|=side;}});
      if(mask!==5)continue;
      for(const queryFace of query.faces) {
        // 42501f skips the face-pointer increment as well as the face. All
        // remaining iterations therefore inspect this same disabled face.
        if(queryFace.type&0x4000)break;
        if(queryFace.indices.reduce((m,i)=>m|scratch[i],0)!==5)continue;
        let other=0;
        for(const v of vertices){const distance=dotZXY(v,queryFace.plane);if(distance<-.01)other|=1;else if(distance>.01)other|=4;}
        if(other===5)return owner;
      }
    }
  }
  return null;
}

function geometry(part) {
  const vertices=[];for(let i=0;i<part.positions.length;i+=3)vertices.push(part.positions.slice(i,i+3));
  const faces=[];
  for(let i=0;i<part.indices.length;i+=3){
    const index=part.faceIndices?.[i/3]??i/3;if(faces[index])continue;
    const indices=part.polygons?.[index]?[...part.polygons[index]].reverse():part.indices.slice(i,i+3).reverse();
    let plane=part.planes?.[i/3];
    if(!plane)plane=translatedPlane(vertices,indices);
    faces[index]={indices,type:part.types?.[i/3]??(indices.length===4?0x40:0),plane};
  }
  return {vertices,faces};
}

// 004acfd0 regenerates planes from the rounded translated vertices. Prepared
// coordinates reflect native Z, so the cross product has the opposite sign.
function translatedPlane(vertices,indices) {
  const native=v=>[v[0],v[1],-v[2]];
  const a=native(vertices[indices[0]]),b=native(vertices[indices[1]]),c=native(vertices[indices[2]]);
  const u=b.map((v,i)=>f(v-a[i])),v=c.map((n,i)=>f(n-a[i]));
  let n=[f(f(v[2]*u[1])-f(v[1]*u[2])),f(f(u[2]*v[0])-f(v[2]*u[0])),f(f(v[1]*u[0])-f(v[0]*u[1]))];
  const length=f(Math.sqrt(f(f(f(n[0]*n[0])+f(n[2]*n[2]))+f(n[1]*n[1]))));
  if(length>0){const inverse=f(1/length);n=n.map(x=>f(x*inverse));}
  return [n[0],n[1],-n[2],-f(f(f(a[2]*n[2])+f(a[1]*n[1]))+f(a[0]*n[0]))];
}

/** Prepared T8LM geometry adapter. Model proxies are deliberately absent from
 * this source query; static, moving and pushable owners retain source order. */
export class NativePolyhedronWorld {
  constructor(parts) {
    this.parts=parts.filter(p=>p.kind!=='proxy').map(part=>({part,...geometry(part)}));
    this.parts.sort((a,b)=>(order[a.part.kind]??0)-(order[b.part.kind]??0)||a.part.sourceOffset-b.part.sourceOffset);
    this.scratch=new Uint8Array(1024);
  }
  owner(entry,record) {
    const {part}=entry;
    const offset=record?.appliedOffset||record?.offset;
    let vertices=entry.vertices,faces=entry.faces,bounds=record?.bounds||part.bounds;
    if(offset){vertices=vertices.map(v=>v.map((n,i)=>i===2?-f(-n-offset[i]):f(n+offset[i])));faces=faces.map(face=>({...face,plane:translatedPlane(vertices,face.indices)}));}
    else if(record?.matrix){
      const m=record.matrix.elements;
      vertices=vertices.map(v=>[0,1,2].map(i=>f(f(f(f(v[1]*m[i+4])+f(v[2]*m[i+8]))+f(v[0]*m[i]))+m[i+12])));
      faces=faces.map(face=>({...face,plane:translatedPlane(vertices,face.indices)}));bounds=null;
    }
    if(!bounds)bounds={min:[0,1,2].map(i=>Math.min(...vertices.map(v=>v[i]))),max:[0,1,2].map(i=>Math.max(...vertices.map(v=>v[i])))};
    return {id:part.sourceOffset,vertices,faces,bounds};
  }
  query(record,world,objectMask=1) {
    if(!record.part||!record.bounds)throw new Error('Native push overlap requires the original mesh and translated bounds');
    const source=this.parts.find(entry=>entry.part===record.part)||{part:record.part,...geometry(record.part)};
    const query=this.owner(source,record),owners=[];
    for(const entry of this.parts){
      const {part}=entry,state=world.objectStates?.get(part.sourceOffset);
      if(world.objectStates&&!state)continue;
      if(part.sourceOffset===record.id || ((state?.runtimeFlags||0)&(objectMask|0x60)))continue;
      const motion=world.motions.get(part.motionId??(part.kind==='pushable'?part.sourceOffset:undefined));
      if((part.kind==='moving'||part.kind==='pushable')&&!motion&&part.sourceOffset!==record.id)continue;
      const bounds=motion?.bounds||(!motion?part.bounds:null);
      if(bounds&&!intersects(query.bounds,bounds))continue;
      const owner=this.owner(entry,part.sourceOffset===record.id?record:motion);owner.runtimeFlags=state?.runtimeFlags||0;owners.push(owner);
    }
    return nativePolyhedronOverlap(query,owners,{objectMask,scratch:this.scratch});
  }
}

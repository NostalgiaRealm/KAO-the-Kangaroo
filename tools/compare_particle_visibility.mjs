import fs from 'node:fs';
import {nativeParticlePlanes,nativeParticleViewMatrix,nativeParticleViewCorners,nativeParticleBoundsVisible,nativeParticleConstructorBounds} from '../src/particle-visibility.js';
const data=JSON.parse(fs.readFileSync('evidence/native/particle-visibility-emulated.json')),errors=[];let matrix=0,planes=0,corners=0,predicates=0,bounds=0;
for(const [i,c]of data.cases.entries()){
 const m=nativeParticleViewMatrix(c.pose.position,c.pose.angles),p=nativeParticlePlanes(c.fovUnits);
 for(let k=0;k<16;k++)if(m[k]!==c.nativeView[k]){matrix++;if(errors.length<15)errors.push({kind:'matrix',i,k,actual:m[k],expected:c.nativeView[k]});}
 for(let j=0;j<4;j++)for(let k=0;k<4;k++)if(p[j][k]!==c.nativePlanes[j][k]){planes++;if(errors.length<15)errors.push({kind:'planes',i,j,k,actual:p[j][k],expected:c.nativePlanes[j][k]});}
 const transformed=nativeParticleViewCorners(c.bounds,m);for(let j=0;j<8;j++)for(let k=0;k<3;k++)if(transformed[j][k]!==c.nativeCorners[j][k]){corners++;if(errors.length<15)errors.push({kind:'corners',i,j,k,actual:transformed[j][k],expected:c.nativeCorners[j][k]});}
 const actual=nativeParticleBoundsVisible(c.bounds,m,{farClip:c.farClip,planes:p});if(actual!==c.visible){predicates++;if(errors.length<15)errors.push({kind:'visible',i,actual,expected:c.visible});}
}
for(const c of data.bounds){const actual=nativeParticleConstructorBounds(c.classId,c.record);if(JSON.stringify(actual)!==JSON.stringify(c.bounds)){bounds++;if(errors.length<30)errors.push({kind:'bounds',classId:c.classId,actual,expected:c.bounds});}}
const result={cases:data.cases.length,boundCases:data.bounds.length,matrix,planes,corners,predicates,bounds,errors};fs.writeFileSync('evidence/native/particle-visibility-comparison.json',JSON.stringify(result,null,2)+'\n');console.log(result);if(matrix||planes||corners||predicates||bounds)process.exitCode=1;

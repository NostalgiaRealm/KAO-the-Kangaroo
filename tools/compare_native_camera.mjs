import fs from 'node:fs';
import { NativeCamera, composeNativeCameraPose } from '../src/game/camera.js';
const config = { 'cma.dist':180, 'cma.target':10, 'cma.origin':250 };
const vector = a => ({ x:a[0],y:a[1],z:a[2] });
const angular = (a,b) => Math.abs(((a-b+32768)&65535)-32768);
const results = [];
for (const [name, actions] of [['close-camera-home',['cameraHome']],['look-kp0',['look']],['look-kp0-right',['look','turnRight']]]) {
  const t=JSON.parse(fs.readFileSync(`evidence/reference/${name}.json`)), first=t.samples[0];
  const p={position:vector(first.position),yawUnits:first.yaw,tick:first.tick+1,lookEligible:true};
  const c=new NativeCamera(p,config); c.smooth=vector(first.camera_smooth);c.smoothYaw=first.camera_angles[1];
  c.currentHeight=first.position[1]+250;c.currentDistance=208;
  let positionError=0,angleError=0;
  for(const s of t.samples.slice(1)) {
    while(p.tick<=s.tick) {p.position=vector(s.position);p.yawUnits=s.yaw;const tick=p.tick++;
      c.update({held:new Set(tick>t.events[0].tick&&tick<=t.events[1].tick?actions:[])},p,{tick});}
    positionError=Math.max(positionError,Math.hypot(c.position.x-s.camera_position[0],c.position.y-s.camera_position[1],c.position.z-s.camera_position[2]));
    angleError=Math.max(angleError,...c.angles.map((a,i)=>angular(a,s.camera_angles[i])));
  }
  results.push({trace:name,samples:t.samples.length-1,maxPositionError:positionError,maxAngleUnitsError:angleError});
}
const report={sourceFunctions:['0x4264b0','0x426eb0','0x4273e0','0x4262b0','0x46d5e0'],results,
  scope:'Replays feed captured native player positions/yaws into camera, seeded from first captured smooth position. Free-space candidate selection; full geometry fallback is not verified. Native input key releases can arrive in distinct four-tick samples.',
  pending:['all-candidates-failed collision fallback','scripted camera paths','vehicle/death origins']};
fs.writeFileSync('evidence/native/camera-comparison.json',JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(report,null,2));

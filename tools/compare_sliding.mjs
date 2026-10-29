import fs from 'node:fs';
import {pathToFileURL} from 'node:url';
import {NativeVehicleMotion} from '../src/game/vehicles.js';
import {NativePlayerSliding} from '../src/game/sliding.js';
import {NativePlayer} from '../src/game/player.js';
export function compareSliding(fixture){
const hero=JSON.parse(fs.readFileSync('public/assets/models/charact/denis.win/output.bin.json'));
const anim=fs.readFileSync('decoded/charact/denis.win/anim3.def','utf8');
const axes=['x','y','z'],vec=a=>Object.fromEntries(axes.map((k,i)=>[k,a[i]]));
const flagNames={forward:'FORW',backward:'BACK',left:'TRNL',right:'TRNR',strafeLeft:'STRL',strafeRight:'STRR'};
const controls=[];let maxFloatError=0,maxAngleError=0;
function differences(a,b){const out={};for(const k of ['strafe','bank']){const d=Math.abs(a[k]-b[k]);if(d)out[k]={actual:a[k],expected:b[k],error:d};maxFloatError=Math.max(maxFloatError,d);}
 for(const k of ['yaw','roll','pitch']){const d=Math.abs(((a[k]-b[k]+32768)&65535)-32768);if(d)out[k]={actual:a[k],expected:b[k],error:d};maxAngleError=Math.max(maxAngleError,d);}
 for(const key of ['velocity','position'])for(const[i,k]of axes.entries()){const v=Array.isArray(a[key])?a[key][i]:a[key][k],d=Math.abs(v-b[key][i]);if(d)out[key+'.'+k]={actual:v,expected:b[key][i],error:d};maxFloatError=Math.max(maxFloatError,d);}return out;
}
for(const c of fixture.controlCases){
 const p=new NativePlayer(hero,anim,{initialAnimation:c.enter?'stop':'snowbord'});p.coordinateZ=1;p.position=vec(c.initial.position);p.yawUnits=c.initial.yaw;p.grounded=true;p.airFrames=0;p.health=100;
 const s=new NativePlayerSliding(p);s.mode=c.mode;s.material=c.material;s.normal=vec(c.normal);s.floorPresent=true;s.steepFrames=100;s.previousSample={...p.position,x:p.position.x-2};
 s.motion.restore({...c.initial,velocity:vec(c.initial.velocity),control:{}});
 if(c.enter){
  if(c.mode===3&&c.normal[1]>=.8){controls.push({id:c.id,scope:'Raw forced-mode fixture; unreachable steady mode3 on this flat normal, excluded from adapter entry comparison.'});continue;}
  p.sampledFlags=new Set(Object.entries(c.control).filter(([,v])=>v).map(([k])=>flagNames[k]));s.advance();
 }else s.motion.advanceControls(c.control,{floorNormal:vec(c.normal)});
 const before={...s.motion.snapshot(),position:p.position},controlErrors=differences(before,c.nativeAfterControl);
 s.beforeCollision(p.position,{floorHeight:p.position.y,normal:vec(c.normal),surfaceFlags:c.material<<2});
 const after={...s.motion.snapshot(),yaw:p.yawUnits,position:p.position},movementErrors=differences(after,c.nativeAfterMovement);
 controls.push({id:c.id,controlErrors,movementErrors});
}
const selections=[];
for(const [i,c]of fixture.selectionCases.entries()){
 const p={position:{x:0,y:0,z:0},yawUnits:0,coordinateZ:1,airFrames:c.airFrames,grounded:c.grounded,health:100,sourceAnimation:'snowbord',animation:'snowbord',sourceFrame:0,targetFrame:1,config:{SnowbordAni:'snowbord',PainFAni:'painf',PainBAni:'painb',DeathAni:'falldie',FallAni:'fall',StopAnim:'stop'},motions:new Map([['snowbord',{frameCount:20}]]),sampledFlags:new Set()};
 const s=new NativePlayerSliding(p);s.mode=c.oldMode;s.material=c.material;s.floorPresent=true;s.normal={x:.6,y:c.normalY,z:0};s.steepFrames=c.steepFrames;s.previousSample={x:c.stationary?.5:2,y:0,z:0};
 s.advance();if(s.mode!==c.native.mode||s.steepFrames!==c.native.steepFrames)selections.push({index:i,input:c,actual:{mode:s.mode,steepFrames:s.steepFrames}});
}
const report={fixture:'evidence/native/sliding-emulated.json',controlCases:controls.length,comparedControlCases:controls.filter(c=>c.controlErrors).length,controlExact:controls.filter(c=>c.controlErrors&&!Object.keys(c.controlErrors).length&&!Object.keys(c.movementErrors).length).length,maxFloatError,maxAngleError,controls,selectionCases:fixture.selectionCases.length,selectionMismatches:selections,scope:'Native instruction-backed arithmetic and mode-selection branch; controlled floor/previous-motion conditions, no full sliding level or collision replay.'};
return report;
}
if(process.argv[1]&&import.meta.url===pathToFileURL(process.argv[1]).href){
const report=compareSliding(JSON.parse(fs.readFileSync('evidence/native/sliding-emulated.json')));
fs.writeFileSync('evidence/native/sliding-comparison.json',JSON.stringify(report,null,2)+'\n');
console.log(JSON.stringify({...report,controls:report.controls.filter(c=>c.controlErrors&&(Object.keys(c.controlErrors).length||Object.keys(c.movementErrors).length)).slice(0,5)},null,2));
}

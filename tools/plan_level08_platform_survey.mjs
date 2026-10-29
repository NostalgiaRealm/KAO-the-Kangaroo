/** Read-only static pillar-top survey for the later Level08 steps. Geometry
 * support only, no moving-step/controller/earned-route proof. */
import fs from 'node:fs';import crypto from 'node:crypto';
import {TriangleWorld} from '../src/game/collision.js';
const file='public/assets/scenes/level.08.json',data=JSON.parse(fs.readFileSync(file));
const world=new TriangleWorld(data.collisions.filter(p=>p.kind==='static'));
const finalbank=process.argv[2]==='finalbank';
const groups=finalbank?[{name:'central return bank',y:200,points:[[6100,9125],[6080,9250],[6180,9350],[6300,9350],[6340,9350],[6360,9350]]},{name:'middle bridge',y:200,points:[[6490,9390],[6575,9418],[6630,9430],[6680,9440],[6780,9460],[6860,9475],[6930,9490],[7020,9510],[7110,9530],[7210,9540],[7380,9580],[7510,9630]]}]:[{name:'first bank',y:-400,points:[[7060,4595],[7150,4660],[7190,4670]]},{name:'middle pillar',y:-250,points:[[7160,4830],[7160,4850],[7240,4980],[7250,4990]]},{name:'second bank',y:-200,points:[[7290,5160],[7300,5180],[7240,5300],[7200,5320]]},{name:'upper pillar',y:0,points:[[6970,5700],[6970,5750],[6970,5850],[6970,5880]]},{name:'upper mainland',y:100,points:[[6970,5940],[6970,5990],[6970,6150],[6880,6390]]}];
const rows=groups.map(g=>({...g,points:g.points.map(([x,z])=>{const h=world.floorAt({x,y:g.y,z},{above:0,objectMask:1});return {x,z,y:h?.y??null,normal:h?.normal??null,owner:h?.object??null};})}));
const steps=data.motionObjects.filter(p=>p.name.startsWith('stopien')).map(p=>({name:p.name,position:p.position,bounds:data.objectStates.find(q=>q.id===p.id).bounds,keys:p.tracks[0].positionKeys.map(k=>({frame:k.frame,position:k.position}))}));
const report={scope:'Read-only static Level08 pillar floor queries. Regions are not visibility-gated here, so this is authored geometry inventory only. No body-sweep, jump, moving-step phase, enemy or actual route success is implied.',sourceBundle:process.env.KAO_PLANNING_SOURCE_BUNDLE??null,planningManifest:process.env.KAO_PLANNING_MANIFEST??null,sources:Object.fromEntries([file,'src/game/collision.js','tools/plan_level08_platform_survey.mjs'].map(p=>[p,crypto.createHash('sha256').update(fs.readFileSync(p)).digest('hex')])),rows,steps};
fs.writeFileSync(`evidence/browser/level08-${finalbank?'final-bank':'platform'}-floor-survey.json`,JSON.stringify(report,null,2)+'\n');console.log(JSON.stringify(rows,null,2));

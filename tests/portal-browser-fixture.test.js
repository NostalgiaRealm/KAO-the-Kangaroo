import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {portalEntryFixture,portalCarriedHealthFixture,bonusHurtFixture,PORTAL_FIXTURE_SPAWN,PORTAL_FIXTURE_SETUP,PORTAL_CARRIED_HEALTH_SETUP,BONUS_HURT_FIXTURE_SETUP,BONUS_RETURN_TARGET,summarizePortalDeparture} from './fixtures/portal-transition.js';
import {parseEventProgram,NativeEvents} from '../src/game/events.js';
import {NativeObjectStates} from '../src/object-state.js';
import {TriangleWorld} from '../src/game/collision.js';
import {NativePlayer} from '../src/game/player.js';
import {NativePlayerEffects} from '../src/game/player-effects.js';

const json = name => JSON.parse(fs.readFileSync(new URL(`../public/assets/scenes/${name}.json`,import.meta.url)));
test('portal browser fixture changes only parent spawn and original zone setup, retaining bonus/return handlers',()=>{
  const original=json('level.01'), fixture=portalEntryFixture(original);
  assert.deepEqual(fixture.spawn.position,PORTAL_FIXTURE_SPAWN);
  fixture.spawn.position=[...original.spawn.position];
  assert.equal(fixture.scripts.prog_ini,original.scripts.prog_ini+PORTAL_FIXTURE_SETUP);
  fixture.scripts.prog_ini=original.scripts.prog_ini;
  assert.deepEqual(fixture,original);
  assert.notDeepEqual(original.spawn.position,PORTAL_FIXTURE_SPAWN);
  const zone=original.zones.find(z=>z.name==='zone_bonus');
  for(let i=0;i<3;i++)assert.ok(PORTAL_FIXTURE_SPAWN[i]+(i===1?64:0)>zone.min[i]&&PORTAL_FIXTURE_SPAWN[i]+(i===1?64:0)<zone.max[i]);
  const bonusRules=parseEventProgram(original.scripts.prog_run).rules.filter(r=>r.actions.some(a=>a.method==='vbonus'));
  assert.equal(bonusRules.length,1);
  assert.deepEqual(bonusRules[0].actions.find(a=>a.method==='vbonus').args,['bonus.01']);
  assert.ok(bonusRules[0].actions.some(a=>a.object==='z_zone_bonus'&&a.method==='venable'&&a.args[0]===false));
  const bonus=json('bonus.01'), exit=bonus.zones.find(z=>z.name==='zone_the_end_1');
  assert.ok(BONUS_RETURN_TARGET[0]>exit.min[0]&&BONUS_RETURN_TARGET[0]<exit.max[0]);
  assert.ok(BONUS_RETURN_TARGET[1]>exit.min[2]&&BONUS_RETURN_TARGET[1]<exit.max[2]);
  const returns=parseEventProgram(bonus.scripts.prog_run).rules.flatMap(r=>r.actions).filter(a=>a.method==='vnext');
  assert.deepEqual(returns.map(a=>a.args),[['back_to_level'],['back_to_level']]);
});

test('portal fixture distinguishes reset-phase partial departure from an established-phase floor snap',()=>{
  const source=json('level.01'),model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url))),definition=fs.readFileSync(new URL('../decoded/charact/denis.win/anim3.def',import.meta.url),'utf8');
  for(const phase of [0,4])for(const enabled of [false,true]){
    const states=new NativeObjectStates(source),world=new TriangleWorld(source.collisions,256,{objectStates:states});
    states.enableZone(states.zones.get('zone_z3'),enabled);states.enableZone(states.zones.get('zone_z4'),false);
    const p=new NativePlayer(model,definition,{position:Object.fromEntries(['x','y','z'].map((k,i)=>[k,PORTAL_FIXTURE_SPAWN[i]])),yawUnits:33051,coordinateZ:-1,initialAnimation:'enter'});
    p.phase=phase; //Explicit established-phase fixture; reset itself stays0.
    const floor=world.floorAt({x:-1420,y:32,z:3008},{above:50,objectMask:9});
    assert.equal(floor?.y??null,enabled?PORTAL_FIXTURE_SPAWN[1]:null);
    p.leave.begin(31,[{classId:38,min:[-1420,32,-3008]}]);
    for(let tick=0;tick<=125;tick++)p.update({held:new Set()},world);
    if(phase===0){
      //The first graph batch is call5. At archive126 only122 pull steps
      //have elapsed; the authored target is not yet reached or floor-snapped.
      assert.equal(p.leave.elapsed,122);assert.equal(p.leave.renderScale,Math.fround(2/124));
      assert.deepEqual(p.position,{x:-1420.3226318359375,y:31.588947296142578,z:3008});
      assert.equal(p.grounded,false);
    }else{
      assert.equal(p.leave.elapsed,124);assert.equal(p.leave.renderScale,0);
      assert.deepEqual(p.position,{x:-1420,y:enabled?PORTAL_FIXTURE_SPAWN[1]:-17.799999237060547,z:3008});
      assert.equal(p.grounded,enabled);
    }
  }
});

test('browser departure assertions use PC24 positions and do not require a sampled zero-scale frame',()=>{
  const f=Math.fround, origin={x:-1440,y:6.514678955078125,z:3008},target={x:-1420,y:32,z:3008};
  const rows=[1,5,17,42,81,120].map(elapsed=>({scene:'level.01',tick:elapsed+4,state:{animation:'leave',...Object.fromEntries(['x','y','z'].map(k=>[k,f(f(f(target[k]-origin[k])*f(f(elapsed)/f(124)))+origin[k])]))},leave:{state:2,elapsed,duration:124,origin,target,renderScale:f(f(124-elapsed)/f(124)),meshScale:Array(3).fill(f(f(124-elapsed)/f(124))),transition:{kind:'bonus',start:4,due:129}}}));
  const good=summarizePortalDeparture(rows,'level.01','bonus');
  assert.deepEqual(good.violations,[]);assert.ok(good.minimumScale<0.05);assert.equal(good.elapsedSamples,6);
  rows[3].state.x+=1;rows[4].leave.meshScale[0]=1;
  assert.deepEqual(summarizePortalDeparture(rows,'level.01','bonus').violations.map(v=>v.rule),['position.x','scale']);
});
test('hurt return fixture adds one delayed original damage command without changing bonus routes or assets',()=>{
  const original=json('bonus.01'),fixture=bonusHurtFixture(original);
  assert.equal(fixture.scripts.prog_ini,original.scripts.prog_ini+BONUS_HURT_FIXTURE_SETUP);
  const program=parseEventProgram(fixture.scripts.prog_ini);assert.deepEqual(program.diagnostics,[]);
  const command=program.rules.at(-1).actions[0];assert.equal(command.object,'c_denis');assert.equal(command.method,'vhurt');assert.deepEqual(command.args,[65]);assert.deepEqual(command.delays,[80,80,80,80]);
  fixture.scripts.prog_ini=original.scripts.prog_ini;assert.deepEqual(fixture,original);
});

test('carried-health portal fixture preserves running routes while keeping support and delaying only zone admission',()=>{
  const original=json('level.01'),before=structuredClone(original),fixture=portalCarriedHealthFixture(original);
  assert.deepEqual(original,before);assert.deepEqual(fixture.spawn.position,PORTAL_FIXTURE_SPAWN);
  assert.equal(fixture.scripts.prog_ini,original.scripts.prog_ini+PORTAL_CARRIED_HEALTH_SETUP);
  const program=parseEventProgram(PORTAL_CARRIED_HEALTH_SETUP);assert.deepEqual(program.diagnostics,[]);
  assert.deepEqual(program.rules.flatMap(r=>r.actions).map(c=>[c.object,c.method,c.args,c.delays]),[
    ['z_zone_z3','venableobjects',[true],[0,0,0,0]],['z_zone_bonus','venable',[false],[0,0,0,0]],
    ['z_zone_bonus','venable',[true],[84,84,84,84]],['c_denis','vhurt',[35],[80,80,80,80]],
  ]);
  fixture.spawn.position=[...original.spawn.position];fixture.scripts.prog_ini=original.scripts.prog_ini;
  assert.deepEqual(fixture,original);
});

test('carried-health fixture applies real damage at320 before enabling its portal predicate at336',()=>{
  const model=JSON.parse(fs.readFileSync(new URL('../public/assets/models/charact/denis.win/output.bin.json',import.meta.url))),definition=fs.readFileSync(new URL('../decoded/charact/denis.win/anim3.def',import.meta.url),'utf8');
  const player=new NativePlayer(model,definition),effects=new NativePlayerEffects(player),calls=[];let supported=false,enabled=true;
  const events=new NativeEvents(PORTAL_CARRIED_HEALTH_SETUP,'',{difficulty:2,resolve:c=>{
    if(c.object==='z_zone_z3'&&c.method==='venableobjects')return()=>{supported=c.args[0];};
    if(c.object==='z_zone_bonus'&&c.method==='venable')return()=>{enabled=c.args[0];calls.push([player.tick,enabled,player.health]);};
    return effects.resolve(c);
  }});
  events.start();assert.equal(supported,true);assert.equal(enabled,false);
  for(let tick=0;tick<=336;tick+=4){player.tick=tick;events.update(tick);assert.equal(supported,true);assert.equal(enabled,tick===336);assert.equal(player.health,tick<320?100:65);}
  assert.deepEqual(effects.events,[{type:'environment-damage',amount:35,tick:320}]);assert.deepEqual(calls,[[0,false,100],[336,true,65]]);
});

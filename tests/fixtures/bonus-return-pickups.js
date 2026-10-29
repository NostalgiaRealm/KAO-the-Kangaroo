import {portalEntryFixture} from './portal-transition.js';

export const PARENT_HEAL_INDEX=0;
//The original fallfrnt root moves about90 units after scripted damage. This
//diagonal stays on the original small portal platform until activation640.
export const PARENT_FIXTURE_SPAWN=Object.freeze([-1390,6.514678955078125,3038]);
export const PARENT_FIXTURE_YAW=24576;
export const PARENT_HEAL_POSITION=Object.freeze([PARENT_FIXTURE_SPAWN[0]+28,PARENT_FIXTURE_SPAWN[1]+32,PARENT_FIXTURE_SPAWN[2]]);
export const PARENT_SETUP='z_zone_bonus.vEnable(F)\nz_pickup_restore_fixture.vHideBonuses()\nc_Denis.vHurt(65):80\nz_pickup_restore_fixture.vShowBonuses(F):80\nz_zone_bonus.vEnable(T):160\n';
export const BONUS_FIXTURE_SPAWN=Object.freeze([430,-155.9336700439453,-2303.161865234375]);
export const PICKUP_RETURN_SCOPE='Fresh isolated browser response fixture, not earned progression. Level1 uses original portal platform owner984 at [-1390,6.514678955078125,3038], yaw24576, so native hurt root motion stays on its diagonal. Existing pickup slot0 becomes health50 at spawnX+28,Y+32; a tiny new visibility zone hides it until native script damage65 and show commands at tick320. The original bonus zone is enabled at640. Bonus01 uses a supported floor point just outside its original return zone and yaw49152; original script damage50 or200 occurs at320. Trusted forward is held toward the original return zone; native hurt root motion may also contribute to death-free departure. The retry variant must observe actual production retryDispatch and one life spent. No runtime game fields, methods, clocks or storage are written by the test observer.';

export function parentPickupReturnFixture(source){
 const data=portalEntryFixture(source);
 data.spawn.position=[...PARENT_FIXTURE_SPAWN];data.spawn.rotationRaw[1]=PARENT_FIXTURE_YAW;
 if(!data.bonuses[PARENT_HEAL_INDEX]||data.zones.some(z=>z.name==='pickup_restore_fixture'))throw Error('Unexpected parent fixture structure');
 data.bonuses[PARENT_HEAL_INDEX]={...data.bonuses[PARENT_HEAL_INDEX],type:1,difficulty:15,position:[...PARENT_HEAL_POSITION]};
 data.zones.push({name:'pickup_restore_fixture',min:PARENT_HEAL_POSITION.map(n=>n-1),max:PARENT_HEAL_POSITION.map(n=>n+1),sample:-1,type:0});
 data.scripts.prog_ini+='\n'+PARENT_SETUP;
 return data;
}
export function bonusPickupReturnFixture(source,{retry=false}={}){
 if(source.id!=='bonus.01')throw Error('Bonus pickup fixture requires bonus01');
 const data=structuredClone(source);data.spawn.position=[...BONUS_FIXTURE_SPAWN];data.spawn.rotationRaw=[0,49152,0];
 data.scripts.prog_ini+=`\nc_Denis.vHurt(${retry?200:50}):80\n`;
 return data;
}

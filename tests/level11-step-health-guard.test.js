import test from 'node:test';
import assert from 'node:assert/strict';
import {routeCompletionFailure} from '../tools/observed_route_controller.mjs';

const config={scene:'level.11',stopOnDamage:true,minimumY:-500,minimumHealth:null,requiresGrounded:false,completionOwner:null};
const observed=health=>({mode:'playing',scene:'level.11',grounded:false,state:{x:0,y:-360,z:0,yawUnits:0,health,fallTicks:0}});
test('per-tick guard catches healing followed by damage above route entry health',()=>{
  const observations=[80,100,90].map(observed);let previousHealth=80;
  const failures=observations.map(row=>{const failure=routeCompletionFailure(config,row,{previousHealth});previousHealth=row.state.health;return failure;});
  assert.deepEqual(failures,[null,null,'health decreased before route completion']);
});
test('explicit combat health floors allow configured damage but retain death and height guards',()=>{
  const combat={...config,stopOnDamage:false,minimumHealth:30};
  assert.equal(routeCompletionFailure(combat,observed(50),{previousHealth:70}),null);
  assert.equal(routeCompletionFailure(combat,observed(20),{previousHealth:50}),'below route minimumHealth before route completion');
  assert.equal(routeCompletionFailure(combat,observed(0),{previousHealth:50}),'death or fall before route completion');
  const low=observed(50);low.state.y=-501;
  assert.equal(routeCompletionFailure(combat,low,{previousHealth:50}),'below route minimumY before route completion');
});

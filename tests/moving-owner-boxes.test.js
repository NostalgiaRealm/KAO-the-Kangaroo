import test from 'node:test';
import assert from 'node:assert/strict';
import {TriangleWorld} from '../src/game/collision.js';
import {Matrix4} from 'three';
//004ad250 caches floor/ceil frame boxes; 4aa890 refreshes movers on quarter0 only.
test('mover owner boxes are integer frame-endpoint boxes held through quarters 1-3',()=>{
  const part={motionId:7,kind:'moving',sourceOffset:7,positions:[0.4,0,0, 10.2,0,0, 0,0.3,5.7],indices:[0,1,2],bounds:{min:[0,0,0],max:[10.2,0.3,5.7]}};
  const world=new TriangleWorld([part]);
  const track={frameCount:3,loop:false,positionMode:0,rotationMode:0,positionKeys:[{frame:0,position:[0,0,0],easeOut:0,easeIn:0},{frame:2,position:[100,0,0],easeOut:0,easeIn:0}],rotationKeys:[]};
  const motion={tracks:[track],track:0,frame:0},record={motion,matrix:new Matrix4(),flags:2};
  world.setMotionTransforms(new Map([[7,record]]),2,0);world.syncMotions();
  const item=world.dynamic[0];assert.deepEqual(item.ownerBox.min.toArray(),[0,0,0]);assert.deepEqual(item.ownerBox.max.toArray(),[11,1,6]);
  motion.frame=1;record.matrix.makeTranslation(50,0,0);world.setMotionTransforms(new Map([[7,record]]),2,1);world.syncMotions();
  assert.deepEqual(item.ownerBox.max.toArray(),[11,1,6],'held on quarter 1');
  world.setMotionTransforms(new Map([[7,record]]),2,4);world.syncMotions();assert.deepEqual(item.ownerBox.min.toArray(),[50,0,0]);assert.deepEqual(item.ownerBox.max.toArray(),[61,1,6]);
});

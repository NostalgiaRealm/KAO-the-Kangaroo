import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NativeTransitionMask,NativeScreenFade,NativeTransitionPresentation,nativeMaskProjectedVertices} from '../src/game/transition-presentation.js';
import {createNativeTransitionMaskOverlay,TRANSITION_MASK_MODELS,nativeMaskViewportBands} from '../src/transition-mask-overlay.js';
const fixture=JSON.parse(fs.readFileSync(new URL('../evidence/native/transition-mask-emulated.json',import.meta.url)));
const models=TRANSITION_MASK_MODELS.map(path=>JSON.parse(fs.readFileSync(new URL(`../public/assets/${path}`,import.meta.url))));
test('all3042 original mask frames match power curve, strict completion and terminal draw',()=>{
  let count=0;
  for(const c of fixture.cases){const mask=new NativeTransitionMask();mask.begin(c.mode,c.start,c);
    for(const row of c.native){const frame=mask.advance(row.tick);assert.equal(mask.mode,row.mode);assert.equal(!!frame,!!row.draws.length);
      if(frame){const s=frame.scale;assert.deepEqual([s,0,0,0,0,0,0,0,0,s,0,0,0,0,32,1],row.matrix,`${c.mode}/${c.model}/${c.duration}/${row.tick}`);
        assert.deepEqual(row.draws,[{model:c.model,reflected:0,alpha:255,passMask:3}]);assert.deepEqual(row.states,[[5,0],[1,0],[2,8]]);}
      count++;
    }
  }assert.equal(count,3042);
});
test('all1258 original plain-fade frames retain exact byte alpha, tick units and completed closing fill',()=>{
  let count=0;
  for(const c of fixture.fades){const fade=new NativeScreenFade();fade.begin(c.mode,c.color,c.duration,c.start);
    for(const row of c.native){const frame=fade.advance(row.tick);assert.equal(fade.mode,row.mode);assert.equal(frame.alpha,row.alpha);
      assert.deepEqual(frame.alpha?[{rect:[0,0,640,480],color:frame.color}]:[],row.draws);count++;}
  }assert.equal(count,1258);
});
test('source model vertices project exactly through original494f00 for both masks and inherited projections',()=>{
  let count=0;
  for(const c of fixture.geometry){const mask=new NativeTransitionMask();mask.begin(c.mode,c.start,c);
    for(const row of c.native){const frame=mask.advance(row.tick);if(!frame)continue;
      const positions=models[c.model].mesh.sourcePositions,xy=nativeMaskProjectedVertices(positions,frame.scale,{focalX:c.projection[0],focalY:c.projection[1]});
      assert.equal(xy.length,row.vertices.length*2);
      for(let i=0;i<row.vertices.length;i++){assert.deepEqual([...xy.slice(i*2,i*2+2)],row.vertices[i].slice(4,6));assert.equal(row.vertices[i][2],32);assert.equal(row.vertices[i][6],0xff000000);count++;}
    }
  }assert.equal(count,5412);
});
test('original completion gates reproduce all12 dispatcher sequences and expose render-cadence dependence',()=>{
  for(const c of fixture.lifecycle){const p=new NativeTransitionPresentation();let dispatch=-1;const calls=[];
    for(let tick=0;tick<1001;tick++){const counter=tick+1,busy=c.lives<1?p.mask.mode:p.fade.mode,window=c.fall?counter>125&&counter<135:counter>350&&counter<360;
      if(!busy&&counter>=501){dispatch=tick;break;}
      if(!busy&&window){if(c.lives===0){p.close(tick,{duration:500,model:1});calls.push({function:'00457b10',tick,duration:500,model:1});}
        const duration=c.fall&&c.lives>0?125:500;p.fadeTo(duration===125?0xff000000:0xffffffff,duration,tick);calls.push({function:'00453fb0',tick,duration});}
      if(tick%c.renderEveryTicks===0)p.advance(tick);
    }assert.equal(dispatch,c.dispatchTick,JSON.stringify(c));assert.deepEqual(calls,c.calls);
  }
});
test('presentation advances idempotently perlogical tick and replay preserves terminal output',()=>{
  const p=new NativeTransitionPresentation();p.close(100,{duration:125});p.advance(226);assert.equal(p.mask.mode,0);assert.ok(p.frame.mask);
  const snapshot=p.capture();for(let i=0;i<100;i++)assert.equal(p.advance(226),p.frame);assert.deepEqual(p.capture(),snapshot);
  p.advance(227);assert.equal(p.frame.mask,null);p.restore(snapshot);assert.deepEqual(p.capture(),snapshot);
  p.open(20);p.advance(20);assert.equal(p.frame.fade.alpha,0);assert.equal(p.frame.mask.progress,0);
  const before=p.mask.capture();assert.equal(p.mask.advance(1000,{enabled:false}),null);assert.deepEqual(p.mask.capture(),before);
  assert.equal(p.mask.advance(1000,{sceneMode:2}),null);assert.deepEqual(p.mask.capture(),before);
});
function dom(){const elements=[];return{elements,createElementNS(namespace,name){const e={name,namespace,style:{},attributes:{},children:[],parent:null,setAttribute(k,v){this.attributes[k]=String(v);},removeAttribute(k){delete this.attributes[k];},appendChild(child){this.children.push(child);child.parent=this;},remove(){if(this.parent){this.parent.children.splice(this.parent.children.indexOf(this),1);this.parent=null;}}};elements.push(e);return e;}};}
test('SVG uses actual opaque triangles aboveHUD, resizes, hides/reveals and releases its only DOM owner',async()=>{
  const document=dom(),container=document.createElementNS('','div');container.getBoundingClientRect=()=>({left:10,top:20});
  const overlay=await createNativeTransitionMaskOverlay({document,container,load:async path=>models[TRANSITION_MASK_MODELS.indexOf(path)]});
  overlay.resize({left:30,top:40,width:1280,height:720});assert.equal(overlay.element.style.left,'20px');assert.equal(overlay.element.style.top,'20px');assert.equal(overlay.element.style.width,'1280px');assert.equal(overlay.element.attributes.preserveAspectRatio,'xMidYMid meet');
  const p=new NativeTransitionPresentation();p.close(0);overlay.update(p.advance(32));const path=overlay.path.attributes.d;
  assert.equal((path.match(/M/g)||[]).length,120);assert.equal(overlay.path.attributes.fill,'#000');assert.equal(overlay.element.style.zIndex,'6');
  overlay.update({mask:null});assert.equal(overlay.element.style.display,'none');overlay.update(p.frame);assert.equal(overlay.element.style.display,'block');assert.equal(overlay.path.attributes.d,path);
  overlay.update(p.frame,{projection:{focalX:400,focalY:400}});assert.notEqual(overlay.path.attributes.d,path);
  p.close(0,{model:1});overlay.update(p.advance(32));assert.equal((overlay.path.attributes.d.match(/M/g)||[]).length,337);
  overlay.dispose();overlay.dispose();assert.equal(container.children.length,0);assert.equal(overlay.models.length,0);assert.equal(overlay.path.attributes.d,undefined);
});
test('aborted or failed mask loads never attach partial overlay DOM',async()=>{
  const document=dom(),container=document.createElementNS('','div'),abort=new AbortController();abort.abort();
  await assert.rejects(createNativeTransitionMaskOverlay({document,container,signal:abort.signal,load:async()=>models[0]}),{name:'AbortError'});
  await assert.rejects(createNativeTransitionMaskOverlay({document,container,load:async path=>{if(path.includes('gameover'))throw new Error('failed');return models[0];}}),/failed/);
  assert.equal(container.children.length,0);assert.equal(document.elements.length,1);
});
test('expanded portrait/wide viewports extend only outer black coverage and resize a frozen frame immediately',async()=>{
  const p=new NativeTransitionPresentation();p.close(0);p.advance(125);const data=models[0],xy=nativeMaskProjectedVertices(data.mesh.positions,p.frame.mask.scale);
  assert.deepEqual(nativeMaskViewportBands(xy),[],'native4:3 needs no extra geometry');
  const topBottom=nativeMaskViewportBands(xy,{width:480,height:960});assert.equal(topBottom.length,2);assert.equal(topBottom[0][1],-400);assert.equal(topBottom[1][3],880);
  const leftRight=nativeMaskViewportBands(xy,{width:3000,height:480});assert.equal(leftRight.length,2);assert.equal(leftRight[0][0],-1180);assert.equal(leftRight[1][2],1820);
  //The source boundary is a rectangle, not an inferred hull that might cover
  //transparent interior. Both originals contain each extrema corner exactly.
  for(const model of models){const source=model.mesh.sourcePositions,points=Array.from({length:source.length/3},(_,i)=>source.slice(i*3,i*3+2)),xs=points.map(v=>v[0]),ys=points.map(v=>v[1]);
    for(const x of[Math.min(...xs),Math.max(...xs)])for(const y of[Math.min(...ys),Math.max(...ys)])assert.ok(points.some(v=>v[0]===x&&v[1]===y));}
  const document=dom(),overlay=await createNativeTransitionMaskOverlay({document,load:async path=>models[TRANSITION_MASK_MODELS.indexOf(path)]});overlay.update(p.frame);const authoredPath=overlay.path.attributes.d;
  overlay.resize({left:0,top:0,width:480,height:960});assert.ok(overlay.path.attributes.d.startsWith(authoredPath));assert.equal((overlay.path.attributes.d.match(/M/g)||[]).length,122);
  overlay.resize({left:0,top:0,width:640,height:480});assert.equal(overlay.path.attributes.d,authoredPath);overlay.dispose();
});

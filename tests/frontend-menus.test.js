import test from 'node:test';
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
import {frontendRows,layoutFrontendPage,NativeMenuTransition,nativeBrightnessGamma,assignNativeBinding,nativeKeyName,NATIVE_BINDING_ACTIONS,frontendInitialSelection,keyMenuTexture} from '../src/frontend-menus.js';
const metadata=JSON.parse(readFileSync(new URL('../public/assets/frontend-menus.json',import.meta.url)));
const credits=JSON.parse(readFileSync(new URL('../public/assets/credits.json',import.meta.url)));

test('disc tables retain signed spacing, original menu actions and nine save rows',()=>{
  assert.equal(metadata.sourceSha256,'cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754');
  assert.deepEqual(metadata.options.rows.map(r=>r.text),['OPTIONS','CUSTOMIZE','RESTORE KEYS','MUSIC VOLUME','SOUND VOLUME','BRIGHTNESS','MENU']);
  assert.equal(metadata.options.rows[0].gapAfter,-16);
  assert.equal(metadata.options.rows[5].gapAfter,16);
  for(const kind of ['load','save'])assert.deepEqual(metadata[kind].rows.filter(r=>r.type===3).map(r=>r.argument),[1,2,3,4,5,6,7,8,9]);
});

test('occupied load slots remain selectable; empty load slots disabled; save permits both',()=>{
  const slots=[{slot:0,exists:true},{slot:2,exists:true},{slot:9,exists:true}];
  const load=frontendRows('load',metadata,{slots}),save=frontendRows('save',metadata,{slots});
  assert.deepEqual(load.filter(r=>r.action==='slot'&&r.enabled).map(r=>r.slot),[2,9]);
  assert.equal(load[2].text,'KAO2.SAV');assert.equal(load[1].text,'EMPTY SLOT');
  assert.equal(load[2].accessibleName,'Slot 2: KAO2.SAV');
  assert.equal(save.filter(r=>r.action==='slot'&&r.enabled).length,9);
  assert.equal(load.at(-1).action,'back');assert.equal(load.at(-1).enabled,true);
  assert.equal(load[0].enabled,false);
});

test('original options layout matches native logical positions and slider thumb limits',()=>{
  const rows=frontendRows('options',metadata,{values:{musicVolume:0,effectsVolume:1,brightness:.2}});
  const result=layoutFrontendPage(rows,metadata,credits,{selected:1});
  assert.deepEqual(result.rows.map(r=>r.lines[0].y),[185,244,279,312,345,378,420]);
  assert.equal(result.rows[3].lines[0].x,40);
  assert.equal(result.rows[3].lines[0].slider.thumbX,450);
  assert.equal(result.rows[4].lines[0].slider.thumbX,530);
  assert.equal(result.rows[5].lines[0].slider.thumbX,466);
  assert.equal(result.rows[1].lines[0].scaleX,Math.fround(metadata.options.rows[1].scale*credits.layout.selectedScale));
});

test('map menu centers around240 and disabled load rows use native grey',()=>{
  const rows=frontendRows('load',metadata),map=layoutFrontendPage(rows,metadata,credits,{centerY:240,selected:1});
  assert.equal(map.rows[0].lines[0].y,112);
  assert.deepEqual(map.rows[1].lines[0].color,[120,120,120]);
  assert.equal(map.rows[1].lines[0].scaleX,metadata.load.rows[1].scale);
});

test('ordinary page transition blocks reentry, changes at32, settles at63 and tolerates render stalls',()=>{
  const transition=new NativeMenuTransition(credits);
  assert.equal(transition.begin('main','options',100),true);
  assert.equal(transition.begin('main','load',110),false);
  assert.equal(transition.update(131).phase,0);
  assert.equal(transition.update(131).page,'main');
  assert.equal(transition.update(132).page,'options');
  assert.equal(transition.update(162).transitioning,true);
  assert.deepEqual(transition.update(163),{page:'options',transitioning:false,phase:1,completed:true});
  assert.equal(transition.begin('options','main',164),true);
  assert.equal(transition.update(1000).page,'main');
  assert.throws(()=>transition.update(999),/monotonic/);
});

test('transition collapses original text vertically and slider width using the native phase',()=>{
  const rows=frontendRows('options',metadata,{values:{musicVolume:.5}});
  const result=layoutFrontendPage(rows,metadata,credits,{phase:0});
  for(const row of result.rows){assert.equal(row.lines[0].y,330);assert.equal(row.lines[0].scaleY,0);}
  assert.equal(result.rows[3].lines[0].slider.width,0);
  assert.equal(result.rows[3].lines[0].slider.thumbWidth,0);
  assert.equal(result.rows[3].lines[0].slider.thumbX,490);
});

test('brightness source maps neutral output at slider20percent and clamps endpoints',()=>{
  assert.equal(nativeBrightnessGamma(0,metadata),.5);
  assert.equal(nativeBrightnessGamma(.2,metadata),1);
  assert.equal(nativeBrightnessGamma(1,metadata),3);
  assert.equal(nativeBrightnessGamma(8,metadata),3);
  assert.equal(nativeBrightnessGamma(-2,metadata),.5);
});


test('controls retain all14 native actions, native key names and distinct selected magnification',()=>{
  const rows=frontendRows('controls',metadata,{captureAction:'forward'});
  assert.deepEqual(rows.filter(r=>r.type===2).map(r=>r.bindingAction),NATIVE_BINDING_ACTIONS);
  assert.equal(rows[1].keyText,'UP');assert.equal(rows[6].keyText,'ENTER');
  assert.equal(rows[7].keyText,'NUMPAD0');assert.equal(rows[8].keyText,'LCONTROL');
  assert.equal(nativeKeyName('KeyZ',metadata),'Z');assert.equal(nativeKeyName('NumpadEnter',metadata),'NUMPADENTER');
  const layout=layoutFrontendPage(rows,metadata,credits,{selected:1});
  const line=layout.rows[1].lines[0];
  assert.equal(line.x,40);assert.equal(line.binding.x,380);assert.equal(line.align,'left');
  assert.equal(line.scaleX,Math.fround(rows[1].scale*metadata.controlsLayout.selectedScale));
  assert.deepEqual(line.binding.color,[255,0,0]);
  assert.deepEqual(line.color,[255,200,180]);
});

test('original key assignment removes duplicates and supports explicit unbound actions without mutating defaults',()=>{
  const before={pause:['Escape'],forward:['KeyW','ArrowUp']};
  const after=assignNativeBinding(before,'backward','ArrowUp');
  assert.deepEqual(after.backward,['ArrowUp']);assert.deepEqual(after.forward,['KeyW']);
  assert.deepEqual(before.forward,['KeyW','ArrowUp']);assert.deepEqual(after.pause,['Escape']);
  const cleared=assignNativeBinding(after,'backward',null);assert.deepEqual(cleared.backward,[]);
  const rows=frontendRows('controls',metadata,{bindings:cleared});assert.equal(rows[2].keyText,'undef');
  assert.throws(()=>assignNativeBinding({},'pause','KeyP'),/Unknown native/);
});


test('slider texture mode1 keys exact black without losing dark colored pixels or input alpha',()=>{
  const pixels=new Uint8ClampedArray([0,0,0,255, 0,1,0,255, 255,200,0,127]);
  assert.equal(keyMenuTexture(pixels),pixels);
  assert.deepEqual([...pixels],[0,0,0,0, 0,1,0,255, 255,200,0,127]);
  assert.equal(metadata.slider.textureMode,1);
});

test('pause variants retain original menu rows, hierarchy and logo-dependent centering',()=>{
  const pause=frontendRows('pause',metadata),map=frontendRows('mapPause',metadata);
  assert.deepEqual(pause.map(r=>r.text),['CONTINUE','BACK TO MAP','OPTIONS','MAIN MENU']);
  assert.deepEqual(pause.map(r=>r.action),['resume','backMap','options','mainMenu']);
  assert.deepEqual(map.map(r=>r.text),['CONTINUE','LOAD GAME','SAVE GAME','OPTIONS','MAIN MENU']);
  assert.deepEqual(map.map(r=>r.action),['resume','load','save','options','mainMenu']);
  assert.equal(metadata.pagePresentation.pause.centerY,330);
  assert.equal(metadata.pagePresentation.pause.logo,true);
  assert.equal(metadata.pagePresentation.mapPause.centerY,240);
  assert.equal(metadata.pagePresentation.mapPause.logo,false);
  assert.equal(metadata.optionsPause.escapeTarget,metadata.pause.address);
  assert.equal(metadata.optionsMap.escapeTarget,metadata.mapPause.address);
  assert.equal(metadata.controlsMap.escapeTarget,metadata.optionsMap.address);
  assert.equal(metadata.loadMap.escapeTarget,metadata.mapPause.address);
  assert.equal(metadata.save.escapeTarget,metadata.mapPause.address);
});

test('native entry selection skips key rows and disabled slots, retaining difficulty cache',()=>{
  assert.equal(frontendInitialSelection(frontendRows('controls',metadata)),15);
  assert.equal(frontendInitialSelection(frontendRows('controls',metadata),4),15);
  assert.equal(frontendInitialSelection(frontendRows('options',metadata)),1);
  assert.equal(frontendInitialSelection(frontendRows('load',metadata,{slots:[{slot:3,exists:true}]})),3);
  assert.equal(frontendInitialSelection(frontendRows('load',metadata)),10);
  assert.equal(frontendInitialSelection(frontendRows('pause',metadata)),0);
  assert.equal(metadata.difficulty.defaultIndex,1);
  assert.equal(frontendInitialSelection(frontendRows('difficulty',metadata),metadata.difficulty.defaultIndex),1);
  assert.equal(frontendInitialSelection(frontendRows('difficulty',metadata),2),2);
});

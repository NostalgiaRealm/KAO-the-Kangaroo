/** Read-only original floor grid for the unvisited final course. */
import fs from'node:fs';import{TriangleWorld}from'../src/game/collision.js';import{NativeObjectStates}from'../src/object-state.js';
const d=JSON.parse(fs.readFileSync('public/assets/scenes/level.03.json')),w=new TriangleWorld(d.collisions,256,{objectStates:new NativeObjectStates(d)}),cells=[];
for(let x=-12500;x<=-9500;x+=25)for(let z=-8900;z<=-6800;z+=25){const f=w.floorAt({x,y:1000,z},{above:0,objectMask:9});cells.push({x,z,y:f?.y??null,material:((f?.surfaceFlags||0)&60)>>2,owner:f?.object??null});}
fs.writeFileSync('evidence/browser/level03-final-ground-grid.json',JSON.stringify({scope:'Original static floor sampling only; includes upper surfaces and does not prove walkable transitions or safe passage through moving beams.',cells},null,2)+'\n');

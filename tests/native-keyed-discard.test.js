import test from 'node:test';
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {NATIVE_KEYED_ALPHA_FRAGMENT} from '../src/native-keyed-texture.js';

// Adreno 643 (Fairphone 5, Chrome 156) did not discard inside the keyed
// uniform branches, so keyed sprites such as coins drew as black squares.
test('keyed alpha test computes a kill flag in both branches and discards once, after them',()=>{
 const f=NATIVE_KEYED_ALPHA_FRAGMENT;
 assert.equal(f.match(/discard;/g).length,1);
 assert.match(f.trim(),/\}\s*if\(kaoKill>0\.5\)discard;$/);
 assert.ok(!f.includes('#include <alphatest_fragment>'),'three alphatest chunk is inlined without its discards');
 // The inlined fallback matches three's alphatest_fragment conditions.
 const chunk=fs.readFileSync(new URL('../node_modules/three/src/renderers/shaders/ShaderChunk/alphatest_fragment.glsl.js',import.meta.url),'utf8');
 assert.match(chunk,/smoothstep\( alphaTest, alphaTest \+ fwidth\( diffuseColor\.a \), diffuseColor\.a \);\s*if \( diffuseColor\.a == 0\.0 \) discard;/);
 assert.match(chunk,/if \( diffuseColor\.a < alphaTest \) discard;/);
 assert.match(f,/kaoKill=diffuseColor\.a==0\.0\?1\.0:0\.0;/);assert.match(f,/kaoKill=diffuseColor\.a<alphaTest\?1\.0:0\.0;/);
 assert.match(f,/kaoKill=kaoTestAlpha>8\.0\/255\.0\?1\.0:0\.0;/);
});

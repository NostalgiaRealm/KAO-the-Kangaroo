import test from 'node:test';
import assert from 'node:assert/strict';
import {nativeVehicleObjectFlags} from '../src/game/vehicles.js';
//45f333, 45fd60 and 45fe27-45fe43.
test('attach marks the ridden object; safe leave clears bits 1 and 0x10 outside level.03/22',()=>{
  assert.equal(nativeVehicleObjectFlags(0x100,'attach','level.10'),0x101);
  assert.equal(nativeVehicleObjectFlags(0x111,'leave','level.10'),0x100);
  assert.equal(nativeVehicleObjectFlags(0x110,'leave','level.03'),0x111);
  assert.equal(nativeVehicleObjectFlags(0x100,'leave','level.22'),0x101);
  assert.equal(nativeVehicleObjectFlags(0x100,'update','level.10'),0x100);
});

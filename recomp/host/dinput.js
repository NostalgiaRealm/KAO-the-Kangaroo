// DirectInput for kao.exe: the keyboard (256-byte DIK state, read every pass of its loop), the mouse, and one joystick.
// The joystick: kao.exe lists DIDEVTYPE_JOYSTICK devices (0x44df60, callback 0x44ea20 keeps each it can create) and
// uses the first (0x44e0b0 -> 0x44e770: c_dfDIJoystick, DIPROP_RANGE -1000..1000 on X and Y, DIPROP_DEADZONE 5000,
// QueryInterface IDirectInputDevice2, Acquire); every frame 0x44e140 calls Poll and reads the 0x50-byte DIJOYSTATE.
// One joystick is always listed (a browser shows a gamepad only after its first button press, the game lists once at
// start); without a gamepad it reports a centred stick and no buttons. Devices are told apart by the first dword of
// their GUID, as in the Spookkasteel host (source/host/dinput.js there).
//   host.input.takeMouseDelta() -> { dx, dy, dz }, host.input.mouseButtons (bit 0 left, bit 1 right)
//   host.input.joyAxis(0|1) -> -10000..10000, host.input.joyButton(k) -> bool

const S_OK = 0;
const DIERR_UNSUPPORTED = 0x80004001 | 0;
const REGDB_E_CLASSNOTREG = 0x80040154 | 0;

function slots(count, entries) {
  const out = new Array(count).fill(null);
  for (const [k, name, n, fn] of entries) out[k] = [name, n, fn];
  return out;
}

export function installDinput(m, host) {
  const { u8, u32, i32 } = m;
  const noop = () => S_OK;
  const release = (self) => Math.max(--self.refs, 0);
  const KEYBOARD = 0x6F1D2B61, MOUSE = 0x6F1D2B60, JOYSTICK = 0x4B415001;   // the joystick's own instance GUID
  const devices = { [KEYBOARD]: { kind: 'keyboard' }, [MOUSE]: { kind: 'mouse' }, [JOYSTICK]: { kind: 'joystick', min: 0, max: 65535, deadzone: 0 } };
  // a DirectInput axis: v in -10000..10000 (full deflection), the device's dead zone (in 1/10000 of the range from the
  // centre) and range applied as DirectInput does
  // host.input.deadzone(): the page's dead zone (Options, PD174) in place of the game's, 0 for the game's
  const axis = (d, v) => {
    const a = Math.abs(v), dz = (host.input && host.input.deadzone && host.input.deadzone()) || d.deadzone;
    const f = a <= dz ? 0 : Math.min(1, (a - dz) / (10000 - dz));
    const mid = (d.min + d.max) / 2, half = (d.max - d.min) / 2;
    return Math.round(mid + Math.sign(v) * f * half);
  };
  const DEV = 'IDirectInputDeviceA';

  let joyEnterReady = true;   // PD182: button 0 may act as Enter in a menu
  m.defineInterface(DEV, slots(27, [   // IDirectInputDevice2A: Poll is slot 25
    [0, 'QueryInterface', 2, (self, riid, pOut) => { self.refs++; u32[pOut >> 2] = self.addr; return S_OK; }],
    [1, 'AddRef', 0, (self) => ++self.refs],
    [2, 'Release', 0, release],
    [3, 'GetCapabilities', 1, (self, p) => {
      const size = u32[p >> 2];
      u8.fill(0, p + 4, p + size);
      u32[(p + 4) >> 2] = 1;                                   // DIDC_ATTACHED
      if (self.kind === 'mouse') { u32[(p + 8) >> 2] = 0x0112; u32[(p + 12) >> 2] = 3; u32[(p + 16) >> 2] = 3; }
      else if (self.kind === 'joystick') { u32[(p + 8) >> 2] = 0x0104; u32[(p + 12) >> 2] = 2; u32[(p + 16) >> 2] = 16; }
      else { u32[(p + 8) >> 2] = 0x0403; u32[(p + 16) >> 2] = 101; }
      return S_OK;
    }],
    [5, 'GetProperty', 2, () => DIERR_UNSUPPORTED],
    [6, 'SetProperty', 2, (self, prop, p) => {
      // DIPROPHEADER (dwSize, dwHeaderSize, dwObj, dwHow), then the value; kao.exe sets them for the whole device
      if (self.kind === 'joystick' && prop === 4) { self.min = i32[(p + 16) >> 2]; self.max = i32[(p + 20) >> 2]; }
      if (self.kind === 'joystick' && prop === 5) self.deadzone = Math.min(10000, u32[(p + 16) >> 2]);
      return S_OK;
    }],
    [7, 'Acquire', 0, (self) => { self.acquired = true; return S_OK; }],
    [8, 'Unacquire', 0, (self) => { self.acquired = false; return S_OK; }],
    [9, 'GetDeviceState', 2, (self, size, p) => {
      u8.fill(0, p, p + size);
      const input = host.input;
      // the keyboard: 256 bytes by DirectInput scancode (DIK_*), 0x80 while down (kao.exe reads it every pass of its loop)
      if (self.kind === 'keyboard' && input && input.dikDown) { for (let k = 0; k < Math.min(size, 256); k++) if (input.dikDown(k)) u8[p + k] = 0x80; }
      // A gamepad's first button confirms in the menus: kao.exe's menus take only DIK_RETURN (0x4588f0) and DIK_ESCAPE
      // (0x458a60), never a joystick button, and in play Enter is KeyDROP (checkpoint). 0x557d40 is non-zero while a
      // menu is up (main, difficulty and pause menus; 0 in films and play: headless trace, docs/recomp.md).
      // and the stick moves through them as the arrow keys do (0x4aea00 reads only DIK_LEFT/RIGHT/UP/DOWN)
      // Only a press made while a menu is up (PD182): a button held from before counts after it is let go. Held through
      // a film skip it would otherwise be a fresh Enter in the menu's first frame, choosing a row the player has not
      // seen (and, for "Continue", freezing the original: PD183).
      // the world map (0x6473cc, no menu) reads only the arrows and Enter too (0x4aea00): the same there (PD184)
      const menuUp = u32[0x557d40 >> 2] !== 0 || u32[0x6473cc >> 2] !== 0;
      if (self.kind === 'keyboard' && input && input.joyButton) {
        if (!input.joyButton(0)) joyEnterReady = true;
        else if (!menuUp) joyEnterReady = false;
      }
      if (self.kind === 'keyboard' && input && input.joyButton && menuUp) {
        if (input.joyButton(0) && joyEnterReady) u8[p + 0x1C] = 0x80;
        const x = input.joyAxis(0), y = input.joyAxis(1);
        if (x < -5000) u8[p + 0xCB] = 0x80;
        if (x > 5000) u8[p + 0xCD] = 0x80;
        if (y < -5000) u8[p + 0xC8] = 0x80;
        if (y > 5000) u8[p + 0xD0] = 0x80;
      }
      if (self.kind === 'joystick') {
        // DIJOYSTATE: lX lY lZ lRx lRy lRz rglSlider[2] (centred), rgdwPOV[4] (-1: centred), rgbButtons[32]
        for (let k = 0; k < 8 && k * 4 < size; k++) i32[(p >> 2) + k] = axis(self, 0);
        for (let k = 0; k < 4 && 0x20 + k * 4 < size; k++) u32[(p + 0x20 + k * 4) >> 2] = 0xFFFFFFFF;
        if (input && input.joyAxis) { i32[p >> 2] = axis(self, input.joyAxis(0)); i32[(p + 4) >> 2] = axis(self, input.joyAxis(1)); }
        if (input && input.joyButton) for (let k = 0; k < 32 && 0x30 + k < size; k++) u8[p + 0x30 + k] = input.joyButton(k) ? 0x80 : 0;
      }
      if (self.kind === 'mouse' && input) {
        const d = input.takeMouseDelta ? input.takeMouseDelta() : null;
        if (d) { i32[p >> 2] = d.dx | 0; i32[(p + 4) >> 2] = d.dy | 0; i32[(p + 8) >> 2] = d.dz | 0; }
        const b = input.mouseButtons | 0;
        if (size >= 16) { u8[p + 12] = b & 1 ? 0x80 : 0; u8[p + 13] = b & 2 ? 0x80 : 0; u8[p + 14] = b & 4 ? 0x80 : 0; }
      }
      return S_OK;
    }],
    [10, 'GetDeviceData', 4, (self, cb, pData, pCount) => { if (pCount) u32[pCount >> 2] = 0; return S_OK; }],
    [11, 'SetDataFormat', 1, noop],
    [12, 'SetEventNotification', 1, noop],
    [13, 'SetCooperativeLevel', 2, noop],
    [25, 'Poll', 0, noop],
  ]));
  m.defineInterface('IDirectInputA', slots(8, [
    [0, 'QueryInterface', 2, (self, riid, pOut) => { self.refs++; u32[pOut >> 2] = self.addr; return S_OK; }],
    [1, 'AddRef', 0, (self) => ++self.refs],
    [2, 'Release', 0, release],
    [3, 'CreateDevice', 3, (self, guid, pOut) => {
      const d = devices[u32[guid >> 2]];
      if (!d) { u32[pOut >> 2] = 0; return REGDB_E_CLASSNOTREG; }
      if (!d.addr) m.newObject(DEV, d); else d.refs++;
      u32[pOut >> 2] = d.addr;
      return S_OK;
    }],
    [4, 'EnumDevices', 4, (self, type, cb, ref, flags) => {
      // DIDEVICEINSTANCEA (0x244 bytes): dwSize, guidInstance, guidProduct, dwDevType, tszInstanceName[260],
      // tszProductName[260], guidFFDriver, wUsagePage, wUsage. Only the joystick is listed (kao.exe asks only for those).
      if (type !== 0 && (type & 0xFF) !== 4) return S_OK;
      const di = self.instance || (self.instance = m.lowAlloc(0x244));
      u8.fill(0, di, di + 0x244);
      u32[di >> 2] = 0x244;
      u32[(di + 4) >> 2] = JOYSTICK; u32[(di + 8) >> 2] = 0x11D0B0E4; u32[(di + 12) >> 2] = 0x00004845; u32[(di + 16) >> 2] = 0x00005345;
      u32[(di + 20) >> 2] = 0x4B415002;
      u32[(di + 36) >> 2] = 0x0104;                       // DIDEVTYPE_JOYSTICK, subtype DIDEVTYPEJOYSTICK_TRADITIONAL
      m.writeCStr(di + 40, 'Gamepad');
      m.writeCStr(di + 300, 'Gamepad');
      m.call(cb, [di, ref]);
      return S_OK;
    }],
  ]));
  host.dinput = {};
  m.newObject('IDirectInputA', host.dinput);
  m.api('DINPUT.DLL!DirectInputCreateA', 4, (hinst, ver, pOut) => {
    host.dinput.refs++;
    u32[pOut >> 2] = host.dinput.addr;
    return S_OK;
  });
}

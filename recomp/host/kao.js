// The recompiled KAO the Kangaroo (kao.exe + rdx6f.dll): one instance of the original program, from the C runtime's
// entry to ExitProcess. The program runs in a worker (recomp/web/worker.js) or headless (tools/recomp/run-headless.mjs)
// and blocks where the original blocks: GetMessageA waits for the next frame (host.waitFrame), Sleep sleeps.
// docs/recomp.md describes the host; the module layout is tools/recomp/build.py's.
import { Machine, GameExit } from './machine.js';
import { installWin32, VirtualClock } from './win32.js';
import { installKaoWin32 } from './kao-win32.js';
import { installDinput } from './dinput.js';
import { installDsound } from './dsound.js';
import { installWinmm } from './winmm.js';
import { installAvi } from './avi.js';
import { installGdi } from './gdi.js';
import { installDx6 } from './dx6.js';
import { FrameRecorder } from './recorder.js';
import { installSkip } from './skip.js';
import { installEffectRate } from './effect-rate.js';
import { installWidescreen } from './widescreen.js';
import { installMenuPointer } from './menu-pointer.js';
import { installHudShape } from './hud-shape.js';
import { installDefectFixes } from './defects.js';
import { installRumble } from './rumble.js';
import { installLanguage } from './language.js';
import { installPacing } from './pacing.js';

export { GameExit };

export class Game {
  /** host: { vfs, render, audio, input, screen, waitFrame, onMessageBox, log } */
  constructor(meta, host) {
    this.meta = meta;
    this.host = host;
    this.m = new Machine(meta);
    this.clock = new VirtualClock();
    host.clock = this.clock;
    host.log = host.log || (() => {});
    this.exitCode = null;
  }

  async instantiate(wasm, codeMap) {
    const { m, host } = this;
    await m.instantiate(wasm, codeMap);
    host.raiseException = (code) => { throw new Error('RaiseException 0x' + (code >>> 0).toString(16)); };
    host.rtlUnwind = () => 0;
    installWin32(m, host);
    // a 450 MHz processor's time stamp counter on the game's clock (kao.exe times its frames with rdtsc as well)
    // the game's microseconds (gameUs: less the time the browser host drops, worker.js PD171), as timeGetTime reads them
    m.rdtsc = () => BigInt(Math.floor(this.clock.gameUs() * 450));
    installKaoWin32(m, host, this.meta);
    installDx6(m, host);
    if (!host.frame) host.frame = new FrameRecorder(host);
    installDinput(m, host);
    installDsound(m, host);
    installWinmm(m, host);
    installAvi(m, host);
    installGdi(m, host);
    installSkip(m, host);
    installEffectRate(m, host);
    installWidescreen(m, host);
    installMenuPointer(m, host);
    installHudShape(m, host);
    installDefectFixes(m, host);
    installRumble(m, host);
    installLanguage(m, host);
    installPacing(m, host);
    if (host.installHooks) host.installHooks(m, this);
    this.unbound = Object.values(this.meta.thunks).filter((n) => !m.bound.has(n));
    return this;
  }

  /** Runs the original program from its entry until it exits (GameExit) or the host stops it (any other throw). */
  run() {
    const { m } = this;
    try {
      m.__call(this.meta.entry, m.layout.STACK_TOP - 64, 0, 0, 0);
      this.exitCode = 0;
    } catch (e) {
      if (!(e instanceof GameExit)) throw e;
      this.exitCode = e.code;
    }
    return this.exitCode;
  }
}

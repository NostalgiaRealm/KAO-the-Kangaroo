// The Win32 functions kao.exe and rdx6f.dll import beyond the shared host (win32.js, from RedCat Superkarts Recomp):
// the renderer DLL, the registry, threads and events, the window's paint-driven loop, dialogs, GDI for the
// LaserLock splash. Addresses are kao.exe's (recovered-source/modules/installed-kao.exe).

export const GAME_DIR = 'C:\\KAO';

export function installKaoWin32(m, host, meta) {
  const { u8, u32, i32 } = m;
  const heap = host.heap;
  const win = host.win;
  const K = 'KERNEL32.DLL!';
  const U = 'USER32.DLL!';
  const G = 'GDI32.DLL!';
  const A = 'ADVAPI32.DLL!';
  const log = (s) => host.log(s);

  // --- modules ------------------------------------------------------------------
  // kao.exe loads its renderer with LoadLibraryA(kao.ini RInterface + "f.dll") at 0x49936a and asks it for
  // _QueryInterface@4 (0x4993d3). rdx6f.dll is part of the recompiled image (relocated, build.py MODULES): loading it
  // runs its DllMain (the C runtime's _DllMainCRTStartup) once with DLL_PROCESS_ATTACH, as Windows does.
  const modules = new Map(meta.modules.map((mod) => [mod.file.toLowerCase(), mod]));
  const loaded = new Set();
  const byBase = new Map(meta.modules.map((mod) => [mod.base, mod]));
  m.api(K + 'GetModuleHandleA', 1, (p) => {
    if (!p) return meta.imageBase;
    const mod = modules.get(m.cstr(p).toLowerCase().replace(/^.*[\\/]/, ''));
    return mod && (mod.base === meta.imageBase || loaded.has(mod.base)) ? mod.base : 0;
  });
  m.api(K + 'GetModuleFileNameA', 3, (h, p, n) => {
    const mod = byBase.get(h || meta.imageBase);
    return m.writeCStr(p, GAME_DIR + '\\' + (mod ? mod.file : 'kao.exe'), n);
  });
  m.api(K + 'LoadLibraryA', 1, (p) => {
    const name = m.cstr(p).toLowerCase().replace(/^.*[\\/]/, '');
    const mod = modules.get(name) || modules.get(name + '.dll');
    log('LoadLibraryA ' + name + (mod ? ' -> ' + mod.base.toString(16) : ' (not available)'));
    if (!mod) return 0;
    if (mod.isDll && !loaded.has(mod.base)) {
      loaded.add(mod.base);
      if (mod.entry && !m.call(mod.entry, [mod.base, 1, 0])) return 0;
    }
    return mod.base;
  });
  m.api(K + 'FreeLibrary', 1, () => 1);
  m.api(K + 'GetProcAddress', 2, (h, p) => {
    const mod = byBase.get(h);
    if (!mod) return 0;
    const want = p < 0x10000 ? p : m.cstr(p);
    const e = mod.exports.find(([ord, name]) => (typeof want === 'number' ? ord === want : name === want));
    return e ? e[2] : 0;
  });
  m.api(K + 'GetEnvironmentVariableA', 3, () => 0);
  m.api(K + 'SetConsoleCtrlHandler', 2, () => 1);
  m.api(K + 'FatalAppExitA', 2, (a, p) => {
    host.onMessageBox('FatalAppExit', m.cstr(p));
    throw new Error('FatalAppExitA: ' + m.cstr(p));
  });
  m.api(K + 'DeleteFileA', 1, (p) => (host.vfs.remove ? (host.vfs.remove(m.cstr(p)) ? 1 : 0) : 0));

  // --- memory -------------------------------------------------------------------
  m.api(K + 'GlobalAlloc', 2, (flags, size) => heap.alloc(size, (flags & 0x40) !== 0));
  m.api(K + 'VirtualLock', 2, () => 1);
  m.api(K + 'VirtualUnlock', 2, () => 1);

  // --- one thread of execution ---------------------------------------------------
  // The program's own thread is the only one that runs code. TLS, critical sections and interlocked counters are those
  // of a single thread.
  const tls = [];
  m.api(K + 'TlsAlloc', 0, () => { tls.push(0); return tls.length - 1; });
  m.api(K + 'TlsFree', 1, () => 1);
  m.api(K + 'TlsGetValue', 1, (k) => tls[k] || 0);
  m.api(K + 'TlsSetValue', 2, (k, v) => { tls[k] = v; return 1; });
  m.api(K + 'InitializeCriticalSection', 1, () => 0);
  m.api(K + 'DeleteCriticalSection', 1, () => 0);
  m.api(K + 'EnterCriticalSection', 1, () => 0);
  m.api(K + 'LeaveCriticalSection', 1, () => 0);
  m.api(K + 'InterlockedIncrement', 1, (p) => (i32[p >> 2] = (i32[p >> 2] + 1) | 0));
  m.api(K + 'InterlockedDecrement', 1, (p) => (i32[p >> 2] = (i32[p >> 2] - 1) | 0));
  m.api(K + 'GetCurrentThread', 0, () => 0xFFFFFFFE);
  m.api(K + 'GetCurrentThreadId', 0, () => 1);
  m.api(K + 'GetThreadPriority', 1, () => 0);
  m.api(K + 'SetThreadPriority', 2, () => 1);
  m.api(K + 'GetPriorityClass', 1, () => 0x20);
  m.api(K + 'SetPriorityClass', 2, () => 1);

  // The music thread (0x4065d0 starts 0x406d70; docs/recomp.md, Threads): a loop of WaitForMultipleObjects on the
  // streaming buffer's notify event, then one refill of half the buffer. It runs cooperatively: when the event is set
  // (dsound.js, the play cursor passing a notify position) the host calls the thread procedure, whose first wait
  // returns WAIT_OBJECT_0 and whose next returns WAIT_FAILED, so one original iteration runs per signal.
  const events = new Map();   // handle -> { set, manual }
  let nextEvent = 0x7000;
  host.events = events;
  m.api(K + 'CreateEventA', 4, (sec, manual, initial) => {
    const h = nextEvent++;
    events.set(h, { set: !!initial, manual: !!manual });
    return h;
  });
  host.setEvent = (h) => { const e = events.get(h); if (e) e.set = true; };
  const threads = [];
  host.threads = threads;
  m.api(K + 'CreateThread', 6, (sec, stack, proc, param, flags, pId) => {
    const t = { handle: 0x7800 + threads.length, proc, param, waits: 0, done: false, stepping: false };
    threads.push(t);
    if (pId) u32[pId >> 2] = 2 + threads.length;
    log('CreateThread ' + proc.toString(16) + ' param ' + param.toString(16));
    return t.handle;
  });
  let current = null;   // the thread whose step is running
  m.api(K + 'WaitForMultipleObjects', 4, (n, pHandles, all, ms) => {
    if (current) {
      // first wait of a step: the signal that started it; the next ends the step (the loop's WAIT_FAILED exit)
      if (current.waits++ === 0) return 0;
      return 0xFFFFFFFF;
    }
    for (let k = 0; k < n; k++) {
      const e = events.get(u32[(pHandles + k * 4) >> 2]);
      if (e && e.set) { if (!e.manual) e.set = false; return k; }
    }
    return 0x102;   // WAIT_TIMEOUT: nothing else would ever set it on the main thread
  });
  /** Runs one step of every thread whose wait is satisfied (from the frame wait, between frames). */
  host.runThreads = () => {
    if (host.dsound && host.dsound.pollNotify) { host.dsound.pumpStreams(); host.dsound.pollNotify(); }
    for (const t of threads) {
      if (t.done || current) continue;
      // the music thread 0x406d70 waits on the event handle stored at 0x4e4888 (0x4065d0)
      if (t.waitHandle === undefined && u32[0x4e4888 >> 2]) t.waitHandle = u32[0x4e4888 >> 2];
      const h = t.waitHandle;
      const e = h !== undefined ? events.get(h) : null;
      if (h === undefined || !(e && e.set)) continue;
      if (e && !e.manual) e.set = false;
      current = t;
      t.waits = 0;
      try { m.call(t.proc, [t.param]); } finally { current = null; }
    }
  };
  m.api(K + 'Sleep', 1, (ms) => { if (host.sleep) host.sleep(ms); else host.clock.advance(ms / 1000); return 0; });

  // --- registry: HKEY_LOCAL_MACHINE\Software\Tate Developers Group\Denis (0x4a0ac5..0x4a10b2) ----------
  const reg = host.registry || new Map();   // "path\\value" -> Uint8Array
  host.registry = reg;
  const keys = new Map();
  let nextKey = 0x9000;
  const keyPath = (h, sub) => (keys.get(h) || ('HK' + h.toString(16))) + (sub ? '\\' + m.cstr(sub).toLowerCase() : '');
  m.api(A + 'RegOpenKeyExA', 5, (h, sub, opt, sam, pOut) => {
    const p = keyPath(h, sub);
    if (![...reg.keys()].some((k) => k.startsWith(p + '\\')) && !(host.registryKeys && host.registryKeys.has(p))) return 2;
    const k = nextKey++;
    keys.set(k, p);
    u32[pOut >> 2] = k;
    return 0;
  });
  m.api(A + 'RegCreateKeyExA', 9, (h, sub, res, cls, opt, sam, sec, pOut, pDisp) => {
    const p = keyPath(h, sub);
    host.registryKeys = host.registryKeys || new Set();
    const existed = host.registryKeys.has(p);
    host.registryKeys.add(p);
    const k = nextKey++;
    keys.set(k, p);
    u32[pOut >> 2] = k;
    if (pDisp) u32[pDisp >> 2] = existed ? 2 : 1;
    return 0;
  });
  m.api(A + 'RegCloseKey', 1, (k) => { keys.delete(k); return 0; });
  m.api(A + 'RegQueryValueExA', 6, (k, pName, res, pType, pData, pSize) => {
    const v = reg.get(keyPath(k, 0) + '\\' + (pName ? m.cstr(pName).toLowerCase() : ''));
    if (!v) return 2;
    if (pType) u32[pType >> 2] = v.type;
    const have = pSize ? u32[pSize >> 2] : 0;
    if (pSize) u32[pSize >> 2] = v.data.length;
    if (pData) {
      if (have < v.data.length) return 234;   // ERROR_MORE_DATA
      u8.set(v.data, pData);
    }
    return 0;
  });
  m.api(A + 'RegSetValueExA', 6, (k, pName, res, type, pData, n) => {
    reg.set(keyPath(k, 0) + '\\' + (pName ? m.cstr(pName).toLowerCase() : ''), { type, data: u8.slice(pData, pData + n) });
    if (host.onRegistryWrite) host.onRegistryWrite(reg);
    return 0;
  });

  // --- the window -----------------------------------------------------------------
  // The window procedure 0x4a6bf0 answers WM_PAINT with the frame routine [0x5ccd54] and never validates the window,
  // so on Windows GetMessageA (0x4a791f, in the loop 0x4a78f0) always has a WM_PAINT: the game runs one frame per
  // message. Here GetMessageA returns the queued messages first, then WM_PAINT. Frame pacing is at the present
  // (dx6.js Flip/Blt to the primary surface: host.waitFrame).
  const writeMsg = (p, msg, w, l) => {
    u32[p >> 2] = win.hwnd;
    u32[(p + 4) >> 2] = msg;
    u32[(p + 8) >> 2] = w;
    u32[(p + 12) >> 2] = l;
    u32[(p + 16) >> 2] = host.clock.ms();
    u32[(p + 20) >> 2] = 0;
    u32[(p + 24) >> 2] = 0;
  };
  m.api(U + 'GetMessageA', 4, (p) => {
    if (host.pumpInput) host.pumpInput();
    if (win.queue.length) {
      const e = win.queue.shift();
      writeMsg(p, e.msg, e.wParam, e.lParam);
      return e.msg === 0x12 ? 0 : 1;
    }
    if (host.onIdle) host.onIdle();
    writeMsg(p, 0x000F, 0, 0);   // WM_PAINT
    return 1;
  });
  m.api(U + 'DestroyWindow', 1, () => 1);
  m.api(U + 'EnableWindow', 2, () => 0);
  m.api(U + 'SetWindowPos', 7, () => 1);
  m.api(U + 'GetWindowRect', 2, (h, p) => {
    i32[p >> 2] = 0; i32[(p + 4) >> 2] = 0;
    i32[(p + 8) >> 2] = host.screen.width; i32[(p + 12) >> 2] = host.screen.height;
    return 1;
  });
  m.api(U + 'MessageBoxA', 4, (h, text, caption) => {
    host.onMessageBox(m.cstr(caption), m.cstr(text));
    return 1;
  });
  // The only dialog (0x4a18e3): logged, answered with IDCANCEL until a use shows which answer the game expects.
  m.api(U + 'DialogBoxParamA', 5, (hinst, tmpl, parent, proc, param) => {
    log('DialogBoxParamA template ' + (tmpl < 0x10000 ? '#' + tmpl : m.cstr(tmpl)) + ' proc ' + proc.toString(16));
    return 2;
  });
  m.api(U + 'EndDialog', 2, () => 1);
  m.api(U + 'GetDlgItem', 2, () => 0);
  m.api(U + 'SendDlgItemMessageA', 5, () => 0);
  m.api('COMCTL32.DLL!#17', 0, () => 0);   // InitCommonControls

}

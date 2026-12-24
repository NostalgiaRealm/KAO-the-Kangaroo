import { app, BrowserWindow, Menu, dialog, protocol, session } from 'electron';
import { mkdirSync } from 'node:fs';
import { assertGameRuntime, createGameProtocolHandler } from './game-protocol.mjs';
import { APP_NAME, GAME_ORIGIN, GAME_SCHEME, RENDERER_PREFERENCES, gamePaths, isGameNavigation, userDataPath } from './runtime.mjs';

// The desktop app: the packaged website (dist/site) in a window, served by the app itself and played without a
// connection (docs/building.md). The shell of RedCat SuperKarts' recompiled port, for this game.

protocol.registerSchemesAsPrivileged([{ scheme: GAME_SCHEME, privileges: { standard: true, secure: true, supportFetchAPI: true, stream: true, codeCache: true } }]);
app.setName(APP_NAME);
try {
  const profile = userDataPath(app.getPath('appData'), process.env.KAO_USER_DATA);
  mkdirSync(profile, { recursive: true });
  app.setPath('userData', profile); app.setPath('sessionData', profile);
} catch (e) { console.error(e.message); app.exit(1); }

// Under Wine only (it sets both names): Chromium's Direct3D 11 path gives no WebGL there; ANGLE's Vulkan does, or
// SwiftShader where there is no Vulkan. Windows itself keeps Chromium's defaults.
const wine = process.platform === 'win32' && !!process.env.WINELOADER && !!process.env.WINECONFIGDIR;
if (wine) {
  app.commandLine.appendSwitch('use-angle', 'vulkan');
  app.commandLine.appendSwitch('enable-unsafe-swiftshader');
}

let mainWindow = null, paths = null;
function createWindow() {
  const window = new BrowserWindow({ title: APP_NAME, icon: paths.icon, width: 1280, height: 800, minWidth: 360, minHeight: 360,
    backgroundColor: '#000000', show: false, autoHideMenuBar: true, webPreferences: { ...RENDERER_PREFERENCES } });
  mainWindow = window;
  window.once('ready-to-show', () => window.show());
  window.on('closed', () => { if (mainWindow === window) mainWindow = null; });
  window.on('page-title-updated', (e) => e.preventDefault());
  const view = window.webContents;
  view.setWindowOpenHandler(() => ({ action: 'deny' }));
  for (const name of ['will-navigate', 'will-redirect']) view.on(name, (e, url) => { if (!isGameNavigation(url)) e.preventDefault(); });
  view.on('will-attach-webview', (e) => e.preventDefault());
  view.on('before-input-event', (e, input) => {
    if (input.type !== 'keyDown' || input.key !== 'F11') return;
    e.preventDefault();
    if (!input.isAutoRepeat) window.setFullScreen(!window.isFullScreen());
  });
  window.loadURL(GAME_ORIGIN + '/').catch((e) => { dialog.showErrorBox(APP_NAME, e.message); window.destroy(); });
}

// The lock belongs to the profile: a second start shows the running game, a test with its own profile is apart.
if (!app.requestSingleInstanceLock()) app.quit();
else {
  app.on('second-instance', () => {
    if (mainWindow) { if (mainWindow.isMinimized()) mainWindow.restore(); mainWindow.show(); mainWindow.focus(); } else if (paths) createWindow();
  });
  app.whenReady().then(async () => {
    const found = gamePaths({ packaged: app.isPackaged, appPath: app.getAppPath(), resourcesPath: process.resourcesPath });
    await assertGameRuntime(found);
    protocol.handle(GAME_SCHEME, await createGameProtocolHandler(found));
    const allowed = (contents, permission) => permission === 'fullscreen' && isGameNavigation(contents?.getURL());
    session.defaultSession.setPermissionRequestHandler((contents, permission, done) => done(allowed(contents, permission)));
    session.defaultSession.setPermissionCheckHandler(allowed);
    // no menu bar over the game; macOS needs one for Quit and the window commands (its own words, in the system's language)
    Menu.setApplicationMenu(process.platform === 'darwin' ? Menu.buildFromTemplate([{ role: 'appMenu', label: APP_NAME },
      { role: 'windowMenu' }]) : null);
    paths = found;
    createWindow();
    app.on('activate', () => { if (!BrowserWindow.getAllWindows().length) createWindow(); });
  }).catch((e) => { console.error(e); dialog.showErrorBox(APP_NAME, e.message); app.quit(); });
  app.on('window-all-closed', () => app.quit());
}

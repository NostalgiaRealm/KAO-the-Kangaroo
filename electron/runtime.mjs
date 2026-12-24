import path from 'node:path';

// The desktop app's identity (as RedCat SuperKarts' shell). Saves (IndexedDB) and settings (localStorage) belong to the
// origin kao://game in the profile folder, so none of these four may change between versions.
export const APP_NAME = 'KAO the Kangaroo';
export const GAME_SCHEME = 'kao';
export const GAME_ORIGIN = 'kao://game';

/** The packaged website is the game: resources/site inside a package, dist/site in a checkout, or the absolute folder
 *  KAO_SITE names (a checkout only: a package runs what it ships). */
export function gamePaths({ packaged, appPath, resourcesPath, site = process.env.KAO_SITE }) {
  if (!packaged && site && !path.isAbsolute(site)) throw new Error('KAO_SITE must be an absolute directory path.');
  return {
    root: packaged ? path.join(resourcesPath, 'site') : site ? path.normalize(site) : path.join(appPath, 'dist', 'site'),
    icon: path.join(appPath, 'desktop/icons/icon.png'),
  };
}

export function userDataPath(appData, override) {
  if (override === undefined) return path.join(appData, APP_NAME);
  if (!path.isAbsolute(override)) throw new Error('KAO_USER_DATA must be an absolute directory path.');
  return path.normalize(override);
}

/** Only the page itself may be shown, with any query. */
export function isGameNavigation(value) {
  try {
    const url = new URL(value);
    return url.protocol === GAME_SCHEME + ':' && url.hostname === 'game' && !url.port && !url.username && !url.password
      && ['/', '/index.html'].includes(url.pathname);
  } catch { return false; }
}

export const RENDERER_PREFERENCES = Object.freeze({
  nodeIntegration: false, nodeIntegrationInWorker: false, nodeIntegrationInSubFrames: false,
  contextIsolation: true, sandbox: true, webSecurity: true, allowRunningInsecureContent: false,
  webviewTag: false, spellcheck: false, autoplayPolicy: 'no-user-gesture-required',
  // the game thread keeps its pace when the window is covered; the page itself pauses when it is hidden or loses focus
  backgroundThrottling: false,
});

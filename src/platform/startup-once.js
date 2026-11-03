/** PD158: the Titus splash and the X-Ray and Tate movies show until they have
 * finished or been skipped once in this browser. The in-engine intro is not affected.
 * Unreadable or unwritable storage keeps showing them. */
const KEY = 'startupLogos';
export function startupLogosSeen(store) {
  try { return store?.read(KEY)?.seen === true; } catch { return false; }
}
export function rememberStartupLogos(store) {
  try { store?.write(KEY, { seen: true }); return true; } catch { return false; }
}

/** PD159: the first trusted primary-button pointer release of the page load makes
 * `element` fullscreen. Later clicks never force it back after the user leaves. */
export function installClickFullscreen({ target, element, document, exclude = () => false }) {
  let used = false;
  const enter = event => {
    if (used || !event.isTrusted || event.button > 0 || exclude(event)) return;
    used = true;
    if (document.fullscreenElement || typeof element.requestFullscreen !== 'function') return;
    element.requestFullscreen().catch(() => {});
  };
  target.addEventListener('pointerup', enter, true);
  return () => target.removeEventListener('pointerup', enter, true);
}

// npm run dist:win: electron-builder --win. On Linux its NSIS step runs the uninstaller builder under `wine` with the
// default prefix (~/.wine, the user's own); tools/wine/build-bin/wine, first in PATH, gives it a prefix of its own
// (KAO_BUILD_WINEPREFIX, default ~/.cache/kao-the-kangaroo/build-wineprefix). On macOS electron-builder brings its own
// wine and prefix; on Windows it needs none. Arguments go to electron-builder.
import { spawnSync } from 'node:child_process';
import { dirname, join, delimiter } from 'node:path';
import { fileURLToPath } from 'node:url';
const ROOT = join(dirname(fileURLToPath(import.meta.url)), '..');
const env = { ...process.env };
if (process.platform === 'linux') env.PATH = join(ROOT, 'tools', 'wine', 'build-bin') + delimiter + env.PATH;
const bin = join(ROOT, 'node_modules', '.bin', process.platform === 'win32' ? 'electron-builder.cmd' : 'electron-builder');
const r = spawnSync(bin, ['--win', '--x64', '--publish', 'never', ...process.argv.slice(2)], { stdio: 'inherit', env, shell: process.platform === 'win32' });
process.exit(r.status ?? 1);

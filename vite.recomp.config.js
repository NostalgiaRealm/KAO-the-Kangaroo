import { defineConfig } from 'vite';

// The production build of the recompiled port's page only (tools/recomp/package.mjs puts it into dist/site with the
// game module and the original files). The development server stays vite.config.js.
export default defineConfig({
  base: './',
  publicDir: false,
  build: {
    outDir: 'dist/recomp-build',
    emptyOutDir: true,
    target: ['es2022', 'safari16'],
    rollupOptions: { input: { index: 'recomp.html' } },
  },
  worker: { format: 'es' },
  // the game module's folder of this build (tools/recomp/package.mjs, PD204)
  define: { __KAO_GAME__: JSON.stringify(process.env.KAO_GAME || '') },
});

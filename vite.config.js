import { defineConfig } from 'vite';

export default defineConfig({
  base: './',
  server: { strictPort: true, port: 5173, watch: { followSymlinks: false, ignored: ['**/.local/**', '**/reference/**', '**/extracted/**', '**/decoded/**', '**/evidence/**', '**/tools/**', '**/public/assets/**', '**/dist/**'] } },
  preview: { strictPort: true, port: 4173 },
  build: { target: ['es2022', 'safari16'], chunkSizeWarningLimit: 700 },
});

// Vite replaces BASE_URL for portable subdirectory deployments.
export function assetURL(path) {
  const relative = path.replace(/^\/?assets\//, '').replace(/^\//, '');
  return `${import.meta.env.BASE_URL}assets/${relative}`;
}
export async function loadJSON(path, signal) {
  const response = await fetch(assetURL(path), { signal });
  if (!response.ok) throw new Error(`Could not load ${path}: HTTP ${response.status}`);
  return response.json();
}
export function parseProperties(text = '') {
  const result = {};
  for (let line of text.split(/\r?\n/)) {
    line = line.replace(/\/\/.*$/, '').trim();
    const equals = line.indexOf('='); if (equals < 0) continue;
    result[line.slice(0, equals).trim().toLowerCase()] = line.slice(equals + 1).trim();
  }
  return result;
}
export async function loadText(path, signal) {
  const response = await fetch(assetURL(path), { signal });
  if (!response.ok) throw new Error(`Could not load ${path}: HTTP ${response.status}`);
  return response.text();
}

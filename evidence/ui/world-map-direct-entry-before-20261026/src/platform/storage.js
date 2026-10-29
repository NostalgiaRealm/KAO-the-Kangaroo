import { normalizeSettings } from './settings.js';

export class StorageFailure extends Error {
  constructor(message, cause) { super(message, { cause }); this.name = 'StorageFailure'; }
}
export class BrowserStore {
  constructor(storage, prefix = 'kao-port-v1') { this.storage = storage; this.prefix = prefix; }
  read(key) {
    try {
      const value = this.storage.getItem(`${this.prefix}:${key}`);
      if (value === null) return null;
      const envelope = JSON.parse(value);
      if (envelope?.version !== 1 || !Object.hasOwn(envelope, 'data')) throw new Error('Unsupported or corrupt storage record');
      return envelope.data;
    } catch (cause) { throw new StorageFailure('Stored data could not be read. Your browser may have blocked storage, or the record is damaged.', cause); }
  }
  write(key, data) {
    try {
      const encoded = JSON.stringify({ version: 1, data });
      this.storage.setItem(`${this.prefix}:${key}`, encoded);
      if (this.storage.getItem(`${this.prefix}:${key}`) !== encoded) throw new Error('Storage did not retain the record');
    } catch (cause) { throw new StorageFailure('Changes could not be saved. Check browser storage permissions and available space.', cause); }
  }
  settings() { return normalizeSettings(this.read('settings')); }
  saveSettings(settings) { const clean = normalizeSettings(settings); this.write('settings', clean); return clean; }
}

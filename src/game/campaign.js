/** Native campaign/map persistence. Source addresses and UI data live in
 * /assets/progression.json and evidence/native/progression-reference.json.
 * World/checkpoint snapshots remain caller-owned; native disk saves contain
 * committed campaign records, never the current in-level world archive. */
import { createNativeCampaign, parseNativeSave, writeNativeSave, completeNativeLevel } from './native-save.js';

const copy = value => structuredClone(value);
const bit = (words, index) => !!((words[index >>> 5] || 0) & (1 << (index & 31)));
const inventory = player => Object.fromEntries(['coins', 'gloves', 'lives', 'checkpoints'].map(k => [k, player[k]]));
export class CampaignError extends Error {
  constructor(message, code) { super(message); this.name = 'CampaignError'; this.code = code; }
}

export class NativeCampaign {
  constructor(store, metadata) {
    if (!store?.read || !store?.write) throw new Error('NativeCampaign requires BrowserStore');
    if (!Array.isArray(metadata?.levels) || metadata.levels.length !== 31) throw new Error('Original campaign metadata requires 31 entries');
    this.store = store; this.metadata = metadata; this.state = null; this.active = null; this.dirty = false;
    //645224 is the unsaved checkpoint stock copied into each level (4b0b60);
    //new game and every load set it to1. The unlimited flags 578d4c/50/54/58
    //are neither saved nor reset for the life of the process.
    this.checkpointStock = 1; this.unlimited = { energy: false, gloves: false, lives: false, checkpoints: false };
  }
  _slot(slot) {
    if (!Number.isInteger(slot) || slot < 0 || slot > 9) throw new CampaignError('Invalid native save slot', 'invalid-slot');
    return `campaign:${slot}`;
  }
  _decode(record) {
    if (!record || record.format !== 'kao-save-v4' || !Array.isArray(record.bytes) ||
      record.bytes.some(n => !Number.isInteger(n) || n < 0 || n > 255)) throw new CampaignError('Invalid stored campaign record', 'corrupt-save');
    return parseNativeSave(Uint8Array.from(record.bytes), this.metadata.levels.length);
  }
  _write(slot, state) {
    const bytes = writeNativeSave(state);
    this.store.write(this._slot(slot), { format: 'kao-save-v4', bytes: Array.from(bytes) });
    return bytes;
  }
  slots() {
    return Array.from({ length: 10 }, (_, slot) => {
      try {
        const record = this.store.read(this._slot(slot));
        if (record === null) return { slot, name: slot ? `kao${slot}.sav` : 'current.sav', exists: false, valid: false };
        const s = this._decode(record);
        return { slot, name: slot ? `kao${slot}.sav` : 'current.sav', exists: true, valid: true,
          difficulty: s.difficulty, selectedLevel: s.currentLevel, lives: s.lives, coins: s.coins, gloves: s.gloves };
      } catch (error) { return { slot, exists: true, valid: false, error: error.message }; }
    });
  }
  /** PD161: a stored slot as the original .sav file (current.sav, kao1.sav … kao9.sav). */
  exportSlot(slot) {
    const record = this.store.read(this._slot(slot));
    if (record === null) throw new CampaignError('The selected save slot is empty', 'empty-slot');
    this._decode(record);
    return { name: slot ? `kao${slot}.sav` : 'current.sav', bytes: Uint8Array.from(record.bytes) };
  }
  newGame(difficulty = 2) {
    const next = createNativeCampaign(this.metadata.levels.length, difficulty);
    // 00449b50 case1 saves before entering the first level.
    this._write(0, next); this.state = next; this.dirty = false; this.active = null; this.checkpointStock = 1;
    return this.enterLevel(0);
  }
  loadSlot(slot = 0) {
    const record = this.store.read(this._slot(slot));
    if (record === null) throw new CampaignError('The selected save slot is empty', 'empty-slot');
    const next = this._decode(record);
    //4aecfa sizes a written file from its records; data after them is not kept.
    delete next.trailingWords;
    // A selected named save becomes the new current campaign.
    if (slot) this._write(0, next);
    this.state = next; this.active = null; this.dirty = false; this.checkpointStock = 1;
    return this.mapState();
  }
  /**4b1683-4b17d2: a matched world-map sequence marks the campaign cheated
   * (647340, even when the effect is capped), applies its effect and writes
   * current.sav immediately (4aeca0(0)). */
  applyCheat(id) {
    this._requireMap();
    const s = this.state, levels = s.levels, flags = this.unlimited;
    s.cheated = true;
    if (id === 0) { const level = levels.find(l => !l.unlocked); if (level) level.unlocked = 1; }
    else if (id === 1) { for (const level of levels.slice(0, -1)) level.unlocked ||= 1; }
    else if (id === 2) { if (this.checkpointStock < 50) this.checkpointStock++; }
    else if (id === 3) { if (s.gloves < 99) s.gloves++; }
    else if (id === 4) { if (s.lives < 99) s.lives++; }
    else if (id === 5) flags.checkpoints = !flags.checkpoints;
    else if (id === 6) { flags.gloves = !flags.gloves; if (flags.gloves && s.gloves < 1) s.gloves = 1; }
    else if (id === 7) flags.lives = !flags.lives;
    else if (id === 8) flags.energy = !flags.energy;
    this._write(0, s); this.dirty = false;
    return this.mapState();
  }
  saveSlot(slot, { overwrite = true } = {}) {
    this._requireMap();
    if (slot === 0) return this.flushCurrent(true);
    if (this.store.read(this._slot(slot)) !== null && !overwrite) throw new CampaignError('This save slot is occupied', 'slot-occupied');
    return this._write(slot, this.state);
  }
  flushCurrent(force = false) {
    if (!this.state || (!this.dirty && !force)) return false;
    this._write(0, this.state); this.dirty = false; return true;
  }
  exportSlot(slot = 0) {
    const record = this.store.read(this._slot(slot));
    if (record === null) throw new CampaignError('The selected save slot is empty', 'empty-slot');
    return writeNativeSave(this._decode(record));
  }
  importSlot(bytes, slot = 0, { overwrite = false } = {}) {
    const next = parseNativeSave(bytes, this.metadata.levels.length);
    if (this.store.read(this._slot(slot)) !== null && !overwrite) throw new CampaignError('This save slot is occupied', 'slot-occupied');
    this._write(slot, next); return this.slots()[slot];
  }
  _requireState() { if (!this.state) throw new CampaignError('No current campaign', 'no-campaign'); }
  _requireMap() {
    this._requireState();
    if (this.active) throw new CampaignError('Return to the world map before saving or selecting a level', 'not-on-map');
  }
  select(direction) {
    this._requireMap();
    if (!['left', 'right', 'up', 'down'].includes(direction)) throw new CampaignError('Invalid map direction', 'invalid-direction');
    const next = this.metadata.levels[this.state.currentLevel].neighbors[direction];
    if (next === this.state.currentLevel || !this.state.levels[next]?.unlocked) return false;
    this.state.currentLevel = next; this.dirty = true; return true;
  }
  selectLevel(index) {
    this._requireMap();
    if (!Number.isInteger(index) || !this.state.levels[index]?.unlocked) return false;
    if (this.state.currentLevel !== index) { this.state.currentLevel = index; this.dirty = true; }
    return true;
  }
  /**44a0b4 MENU row: current.sav, or the 4af730 new-game state when it is missing or invalid. */
  previewCurrentOrNew() {
    try { const state = this.previewSlot(0); if (state) return state; } catch {}
    return this._mapState(createNativeCampaign(this.metadata.levels.length, 2));
  }
  previewSlot(slot) {
    const record=this.store.read(this._slot(slot));
    return record===null?null:this._mapState(this._decode(record));
  }
  mapState() {this._requireState();return this._mapState(this.state);}
  _mapState(state) {
    const selected = state.currentLevel, record = state.levels[selected];
    return { selected, sceneId: this.metadata.levels[selected].scene, difficulty: state.difficulty,
      unlocked: state.levels.map(l => !!l.unlocked), inventory: { coins: state.coins, gloves: state.gloves, lives: state.lives },
      collected: { coins: record.mainCoins + record.bonusCoins, gloves: record.mainGloves + record.bonusGloves, lives: record.mainLives + record.bonusLives },
      required: copy(this.metadata.levels[selected].required?.[state.difficulty] || null) };
  }
  enterLevel(index = this.state?.currentLevel) {
    this._requireMap();
    if (!Number.isInteger(index) || !this.state.levels[index]?.unlocked) throw new CampaignError('This level is locked', 'locked-level');
    if (this.state.currentLevel !== index) this.dirty = true;
    this.state.currentLevel = index;
    this.active = { index, kind: 'main', sceneId: this.metadata.levels[index].scene,
      record: copy(this.state.levels[index]), inventory: { coins: this.state.coins, gloves: this.state.gloves, lives: this.state.lives, checkpoints: this.checkpointStock, health: 100 }, archive: null };
    return this._entry();
  }
  _entry(restore = null) {
    const a = this.active, prefix = a.kind;
    return { kind: a.kind, index: a.index, sceneId: a.sceneId, difficulty: this.state.difficulty,
      inventory: copy(a.inventory), collectedWords: [...a.record[`${prefix}Collected`]], itemCount: a.record[`${prefix}ItemCount`],
      levelEntry: !restore, restore: copy(restore) };
  }
  /** Supply NativePickups and player. This stages progress only; it does not
   * write permanent save records or unlock levels. */
  snapshot({ player, pickups, vehicleTicks } = {}) {
    if (!this.active || !player || !pickups?.items) throw new CampaignError('An active level and pickup state are required', 'missing-level-state');
    const a = this.active, prefix = a.kind, items = pickups.items;
    if (items.length > 256) throw new CampaignError('Native item bitmap exceeds 256 entries', 'item-count');
    const oldCount = a.record[`${prefix}ItemCount`];
    if (oldCount && oldCount !== items.length) throw new CampaignError('Saved item count differs from this scene', 'item-count');
    const words = Array(Math.ceil(items.length / 32)).fill(0).map((_, i) => a.record[`${prefix}Collected`][i] || 0);
    for (let i = 0; i < items.length; i++) {
      const item = items[i];
      // Native tests the active byte, including difficulty-excluded items.
      if (item.active !== false || bit(words, i)) continue;
      words[i >>> 5] = (words[i >>> 5] | (1 << (i & 31))) >>> 0;
      const type = item.type === 8 ? item.resolvedType : item.type;
      if (type === 0 || type === 6) a.record[`${prefix}Coins`] += type === 0 ? 1 : 10;
      if (type === 2) a.record[`${prefix}Lives`]++;
      if (type === 5) a.record[`${prefix}Gloves`]++;
    }
    a.record[`${prefix}ItemCount`] = items.length; a.record[`${prefix}Collected`] = words;
    a.inventory = inventory(player);
    //4b08b7-4b08ca: every main-scene TempSaveBonuses (death, bonus entry and
    //completion) max-merges the ride timer into the persistent course record.
    const vehicleIndex = [2, 9, 14, 21, 26].indexOf(a.index);
    if (prefix === 'main' && vehicleIndex >= 0 && Number.isInteger(vehicleTicks) && vehicleTicks > this.state.vehicleTicks[vehicleIndex]) {
      this.state.vehicleTicks[vehicleIndex] = vehicleTicks; //4b08ca leaves 6473d0 untouched.
    }
    return this._entry();
  }
  backToMap() {
    this._requireState();
    // 00449b50 command13 clears checkpoint archives without calling
    // TempSaveBonuses/commit. Discard this unfinished level's inventory too.
    this.active = null; return this.mapState();
  }
  beginBonus(sceneId, snapshot, worldArchive) {
    if (!this.active || this.active.kind !== 'main' || this.active.archive) throw new CampaignError('Cannot nest bonus areas', 'bonus-state');
    if (!this.metadata.levels[this.active.index].bonusScenes?.includes(sceneId)) throw new CampaignError('Bonus scene is not declared by the shipped script', 'unknown-bonus');
    if (!worldArchive) throw new CampaignError('Bonus entry requires a complete caller-owned world archive', 'missing-archive');
    this.snapshot(snapshot);
    const a = this.active;
    a.archive = { sceneId: a.sceneId, world: copy(worldArchive) };
    a.bonusHadRetry = false; //44aad0 state12 clears5581ec.
    a.kind = 'bonus'; a.sceneId = sceneId;
    //State12 carries parent health after the new bonus archive is captured,
    //before its tick0 bootstrap. Health remains outside persistent inventory.
    return {...this._entry(),entryHealth:snapshot.player.health};
  }
  returnFromBonus(snapshot) {
    if (!this.active || this.active.kind !== 'bonus' || !this.active.archive) throw new CampaignError('No bonus return archive', 'bonus-state');
    this.snapshot(snapshot);
    const a = this.active, archive = a.archive, restoreCollectedState = !!a.bonusHadRetry;
    a.kind = 'main'; a.sceneId = archive.sceneId; a.archive = null;
    delete a.bonusHadRetry;
    //TempLoadBonuses carries four inventory fields. State13 separately keeps
    //the departing bonus health across reset and the restored-tick dispatch.
    //It is transient return state, never part of a committed campaign save.
    return {...this._entry(archive.world),returnHealth:snapshot.player.health,restoreCollectedState};
  }
  /**State7 sets5581ec before testing remaining lives, but only while the
   * parent archive exists. Arming/canceling a retry does not set it. */
  consumeRetry() {
    if(this.active?.kind!=='bonus'||!this.active.archive)return false;
    this.active.bonusHadRetry=true;return true;
  }
  finishScene(snapshot) {
    if (this.active?.kind === 'bonus') return this.returnFromBonus(snapshot);
    this.snapshot(snapshot);
    if (this.active.sceneId === 'boss.05') { this.active.awaitingOutro = true; return { kind: 'outro', sceneId: 'movies/outro' }; }
    return this._commitCompletion();
  }
  finishOutro() {
    if (!this.active?.awaitingOutro) throw new CampaignError('No completed boss outro is pending', 'outro-state');
    return this._commitCompletion();
  }
  _commitCompletion() {
    const a = this.active, next = copy(this.state);
    next.levels[a.index] = copy(a.record);
    // 004b0cf0 commits coins to WORD and gloves/lives to BYTE globals.
    next.coins = a.inventory.coins & 65535;
    next.gloves = a.inventory.gloves & 255;
    next.lives = a.inventory.lives & 255;
    const totals = this.metadata.levels.map(l => l.required?.[next.difficulty]?.coins);
    const extraUnlocked = completeNativeLevel(next, a.index, totals);
    // Transactional browser write: failures remain visible to the caller and
    // leave the active scene available to retry the completion.
    this._write(0, next); this.state = next; this.active = null; this.dirty = false;
    return { kind: 'map', extraUnlocked, ...this.mapState() };
  }
  gameOver() {
    this.store.write(this._slot(0), null);
    this.state = null; this.active = null; this.dirty = false;
    return { kind: 'main-menu', continueAvailable: false };
  }
}

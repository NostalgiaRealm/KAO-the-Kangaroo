import { assetURL } from './assets.js';

const f32 = Math.fround;
const integerTick = value => {
  if (!Number.isSafeInteger(value) || value < 0) throw new RangeError('Credits tick must be a nonnegative integer');
  return value;
};

/** Native linked credit menus (458a90/459e40). Call update with the real UI
 * clock, independent of paused gameplay. The browser evaluates timer predicates
 * on logical125Hz ticks; native navigation evaluates them on rendered frames. */
export class NativeCredits {
  constructor(metadata, tick = 0, { enterTransition = true } = {}) {
    if (metadata?.format !== 'kao-credits-reference-v1' || !metadata.pages?.length) throw new TypeError('Credits metadata required');
    this.metadata = metadata; this.tick = integerTick(tick); this.settledAt = tick;
    this.pageIndex = enterTransition ? null : 0; this.transition = null; this.done = false; this.events = [];
    if (enterTransition) this.begin(0, tick, 'enter');
  }
  begin(to, tick, reason) {
    this.transition = { from: this.pageIndex, to, start: tick };
    this.events.push({ type: 'transition', from: this.pageIndex, to, tick, reason });
  }
  update(tick) {
    integerTick(tick);
    if (tick < this.tick) throw new RangeError('Credits clock must be monotonic');
    this.tick = tick;
    while (!this.done) {
      if (this.transition) {
        const t = this.transition, elapsed = tick - t.start;
        if (elapsed >= this.metadata.transition.switchTick) this.pageIndex = t.to;
        if (elapsed < this.metadata.transition.completeTick) break;
        this.settledAt = t.start + this.metadata.transition.completeTick;
        this.pageIndex = t.to; this.transition = null;
        if (this.pageIndex === null) { this.done = true; break; }
      }
      const deadline = this.settledAt + this.metadata.pages[this.pageIndex].timeoutTicks + 1;
      if (tick < deadline) break;
      this.begin(this.pageIndex + 1 < this.metadata.pages.length ? this.pageIndex + 1 : null, deadline, 'timeout');
    }
    return this.view();
  }
  next(tick = this.tick) {
    this.update(tick);
    if (this.done || this.transition || this.pageIndex === null) return false;
    this.begin(this.pageIndex + 1 < this.metadata.pages.length ? this.pageIndex + 1 : null, tick, 'activate');
    return true;
  }
  escape(tick = this.tick) {
    this.update(tick);
    if (this.done || this.transition || this.pageIndex === null) return false;
    this.begin(null, tick, 'escape'); return true;
  }
  takeEvents() { return this.events.splice(0); }
  view() {
    let phase = 1;
    if (this.transition) {
      const elapsed = this.tick - this.transition.start;
      const frame = elapsed < this.metadata.transition.switchTick ? 31 - elapsed : elapsed - 31;
      phase = f32(Math.sin(frame * this.metadata.transition.sineStep * this.metadata.transition.halfPi));
    }
    const page = this.pageIndex === null ? null : this.metadata.pages[this.pageIndex];
    return { page, pageIndex: this.pageIndex, phase, transitioning: !!this.transition,
      done: this.done, tick: this.tick, layout: page ? layoutCreditsPage(page, this.metadata, phase) : null };
  }
}

/** Original640x480 menu geometry. The distinct8px measurement,5px row advance,
 * and8px glyph-line offsets are present in4594f0/457bf0 and are intentional. */
export function layoutCreditsPage(page, metadata, phase = 1) {
  const m = metadata.layout, [centerX, centerY] = m.center;
  let height = 0;
  for (const row of page.rows) {
    const count = row.text.split('|').length;
    height = Math.trunc(height + count * row.scale * m.fontHeight + row.gapAfter - m.measureMultilineSubtract * (count - 1));
  }
  let cursorY = centerY - Math.trunc(height / 2);
  const rows = page.rows.map((row, index) => {
    const scaleX = row.selectable ? f32(row.scale * m.selectedScale) : row.scale;
    const scaleY = f32(scaleX * phase);
    let y = Math.trunc(f32(centerY + (cursorY - (scaleX - 1) * (m.fontHeight / 2) - centerY) * phase));
    const color = row.selectable ? m.selectedColor : m.normalColor;
    const lines = row.text.split('|').map(text => {
      const line = { text, x: centerX, y, scaleX, scaleY, color, selected: row.selectable };
      y = Math.trunc(y + m.fontHeight * scaleY - m.fontLineSubtract);
      return line;
    });
    cursorY = Math.trunc(cursorY + lines.length * row.scale * m.fontHeight + row.gapAfter - m.cursorMultilineSubtract * (lines.length - 1));
    return { index, text: row.text, selectable: row.selectable, lines };
  });
  return { height, center: m.center, rows };
}

const glyphKey = letter => letter === '-' ? 'minus' : letter.toLowerCase();

/** Transparent overlay. The caller keeps the original menu scene, logo and
 * existing music running. Its root must fill the logical4:3 menu viewport. */
export class CreditsView {
  constructor(root, { advance = () => {} } = {}) {
    this.root = root; this.glyphs = new Map(); this.tinted = new Map();
    this.canvas = root.querySelector('canvas') || root.appendChild(document.createElement('canvas'));
    this.canvas.width = 640; this.canvas.height = 480;
    this.canvas.style.cssText = 'position:absolute;inset:0;width:100%;height:100%;pointer-events:none';
    this.canvas.setAttribute('aria-hidden', 'true'); this.context = this.canvas.getContext('2d');
    this.button = root.appendChild(document.createElement('button'));
    this.button.type = 'button'; this.button.className = 'credits-next';
    this.button.style.cssText = 'position:absolute;border:0;padding:0;margin:0;min-width:0;min-height:0;background:transparent;box-shadow:none';
    this.button.onclick = advance;
  }
  async load(fonts) {
    this.fonts = fonts;
    await Promise.all([...'abcdefghijklmnopqrstuvwxyz', 'minus'].map(async key => {
      const image = new Image(); image.src = assetURL(fonts[key].url); await image.decode(); this.glyphs.set(key, image);
    }));
  }
  glyph(key, color) {
    const id = `${key}:${color.join(',')}`;
    if (this.tinted.has(id)) return this.tinted.get(id);
    const image = this.glyphs.get(key); if (!image) return null;
    const canvas = document.createElement('canvas'); canvas.width = 48; canvas.height = 48;
    const context = canvas.getContext('2d'); context.drawImage(image, 0, 0);
    const pixels = context.getImageData(0, 0, 48, 48);
    for (let i = 0; i < pixels.data.length; i += 4) for (let ch = 0; ch < 3; ch++) pixels.data[i + ch] = Math.round(pixels.data[i + ch] * color[ch] / 255);
    context.putImageData(pixels, 0, 0); this.tinted.set(id, canvas); return canvas;
  }
  draw(view) {
    const c = this.context; c.clearRect(0, 0, 640, 480);
    this.button.hidden = !view.page; this.button.disabled = view.transitioning || view.done;
    if (!view.page || !this.fonts) return;
    this.root.setAttribute('aria-label', view.page.rows.map(row => row.text.replaceAll('|', ' ')).join('. '));
    for (const row of view.layout.rows) for (const line of row.lines) {
      const letters = Array.from(line.text);
      const advance = letter => letter === ' ' ? 14 : (this.fonts[glyphKey(letter)]?.advance ?? 14);
      const width = letters.reduce((x, letter) => Math.trunc(x + advance(letter) * line.scaleX), 0);
      let x = line.x - Math.trunc(width / 2);
      if (row.selectable) {
        this.button.setAttribute('aria-label', line.text);
        Object.assign(this.button.style, { left: `${x / 6.4}%`, top: `${line.y / 4.8}%`, width: `${width / 6.4}%`, height: `${Math.max(1, Math.trunc(48 * line.scaleY)) / 4.8}%` });
      }
      for (const letter of letters) {
        const key = glyphKey(letter), info = this.fonts[key], image = letter !== ' ' && info ? this.glyph(key, line.color) : null;
        if (image && line.scaleY > 0) c.drawImage(image, info.left, 0, info.advance + 2, 48, x, line.y, Math.trunc((info.advance + 2) * line.scaleX), Math.trunc(48 * line.scaleY));
        x = Math.trunc(x + advance(letter) * line.scaleX);
      }
    }
  }
}

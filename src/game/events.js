/** Native EventSys structure, recovered from 00441df0/004423c0 and
 * 004429a0/00443150/00443080. Handlers are supplied by scene systems;
 * parsing a command does not claim that its gameplay system is implemented. */
function splitOutside(text, separator) {
  const parts = []; let quote = false, depth = 0, start = 0;
  for (let i = 0; i < text.length; i++) {
    if (text[i] === '"') quote = !quote;
    if (quote) continue;
    if (text[i] === '(') depth++;
    if (text[i] === ')') depth--;
    if (!depth && text.startsWith(separator, i)) { parts.push(text.slice(start, i).trim()); i += separator.length - 1; start = i + 1; }
  }
  if (quote || depth) throw new Error('Unbalanced event expression');
  parts.push(text.slice(start).trim()); return parts;
}
function expand(line, defines) {
  // 00441610 substitutes whole identifiers outside quotes, repeatedly, and
  // removes ## for token concatenation. Bound recursion on malformed input.
  for (let pass = 0; pass < 128; pass++) {
    const next = line.replace(/"[^"]*"|[a-zA-Z_]\w*|##/g, token => token === '##' ? '' : defines.get(token.toLowerCase()) ?? token);
    if (next === line) return line;
    line = next;
  }
  throw new Error('Recursive event macro');
}
function argument(text) {
  text = text.trim();
  if (/^"[^"]*"$/.test(text)) return text.slice(1, -1);
  if (/^(?:T|F|TRUE|FALSE)$/i.test(text)) return /^T/i.test(text);
  if (/^-?(?:\d+(?:\.\d*)?|\.\d+)$/.test(text)) return Number(text);
  return { reference: text.toLowerCase() };
}
function command(text, condition = false) {
  let negate = false;
  if (text.startsWith('!')) { if (!condition) throw new Error('Negated action'); negate = true; text = text.slice(1).trim(); }
  const match = text.match(/^(?:(\w[\w$-]*)\s*\.\s*)?(\w+)\s*\((.*)\)\s*((?::[^()]*)?)$/);
  if (!match) throw new Error(`Invalid event command: ${text}`);
  const args = match[3].trim() ? splitOutside(match[3], ',').map(argument) : [];
  const delays = match[4] ? match[4].slice(1).split(':').map(s => {
    // The seconds suffix selects atof * 31.25, truncated to animation frames.
    if (/s\s*$/i.test(s)) return Math.trunc((Number.parseFloat(s) || 0) * 31.25);
    // 004423c0 uses the CRT atoi entry at004b31fd for ordinary delays.
    // The shipped corpus contains one unresolved token (level09 "trap3").
    return Number.parseInt(s, 10) || 0;
  }) : [0];
  if (delays.length > 4 || (condition && match[4])) throw new Error('Invalid event delay list');
  while (delays.length < 4) delays.push(delays.at(-1));
  return { object: match[1]?.toLowerCase() || null, method: match[2].toLowerCase(), args, delays, negate };
}

export function parseEventProgram(text, source = 'event program', defines = new Map()) {
  const rules = [], diagnostics = [], stack = [], platformExcluded=[];
  //00441100 selects $win when559c9c==0.00440950 returns1 for other
  //suffixes; both the condition and action parsers omit that command.
  const windowsCommand=c=>{const suffix=c.object?.indexOf('$')??-1;if(suffix>=0&&c.object.slice(suffix)!=='$win'){platformExcluded.push(c);return false;}return true;};
  const lines = text.replace(/\\\s*\r?\n/g, '').split(/\r?\n/);
  for (let index = 0; index < lines.length; index++) {
    let line = lines[index].replace(/\/\/.*$/, '').trim(); if (!line) continue;
    try {
      const define = line.match(/^#?define\s+(\w+)\s+(.*)$/i);
      if (define) { defines.set(define[1].toLowerCase(), define[2]); continue; }
      const conditional = line.match(/^#?if\s+(.*)$/i);
      if (conditional) {
        let mask = 0;
        for (const value of conditional[1].toLowerCase().split(',').map(s => s.trim())) {
          const alias = { easy: 1, medium: 2, hard: 4, nightmare: 8 }[value];
          if (alias) mask |= alias;
          else {
            if (!/^skill[0-3]+$/.test(value)) throw new Error(`Unverified difficulty alias: ${value}`);
            for (const c of value.slice(5)) mask |= 1 << Number(c);
          }
        }
        stack.push({ mask, otherwise: false }); continue;
      }
      if (/^#?(?:else|el)$/i.test(line)) {
        if (!stack.length || stack.at(-1).otherwise) throw new Error('Unexpected #else');
        stack.at(-1).mask ^= 15; stack.at(-1).otherwise = true; continue;
      }
      if (/^#?(?:fi|endif)$/i.test(line)) { if (!stack.pop()) throw new Error('Unexpected #fi'); continue; }
      if (line.startsWith('#')) throw new Error(`Unrecognized directive ${line}`);
      line = expand(line, defines);
      const sides = splitOutside(line, '->'); if (sides.length > 2) throw new Error('Multiple event arrows');
      const conditions = sides.length === 2 && sides[0] ? splitOutside(sides[0], '&').map(s => command(s, true)).filter(windowsCommand) : [];
      const branches = splitOutside(sides.at(-1), '?'); if (branches.length > 2) throw new Error('Multiple event alternatives');
      const actions = branch => branch ? splitOutside(branch, ',').filter(Boolean).map(s => command(s)).filter(windowsCommand) : [];
      rules.push({ source, line: index + 1, mask: stack.reduce((mask, scope) => mask & scope.mask, 15), conditions, actions: actions(branches[0]), otherwise: actions(branches[1]) });
    } catch (error) { diagnostics.push({ source, line: index + 1, expression: line, error: error.message }); }
  }
  if (stack.length) diagnostics.push({ source, error: 'Unclosed difficulty condition' });
  return { rules, diagnostics, platformExcluded };
}

export class NativeEvents {
  constructor(initial, running, { difficulty = 2, resolve = () => undefined } = {}) {
    const defines = new Map();
    this.initial = parseEventProgram(initial, 'prog_ini', defines); this.running = parseEventProgram(running, 'prog_run', defines);
    this.difficulty = difficulty; this.resolve = resolve; this.queue = []; this.variables = new Map(); this.unsupported = new Map(); this.tick = 0;
    this.diagnostics = [...this.initial.diagnostics, ...this.running.diagnostics];
  }
  handler(c) {
    if((!c.object||c.object.startsWith('s_'))&&c.method==='vcontinue')return()=>{this.continueRequested=true;return true;};
    if (c.object?.startsWith('b_') && ['bvalue','vset','vcopy','vxor','vand','vor','vnot'].includes(c.method)) return () => {
      const left=this.variables.get(c.object)||false;
      if(c.method==='bvalue')return left;
      //43eaa0..43eb50 take the source variable's index, so resolve its value
      //when the queued command executes, including a self-reference.
      const source=c.args[0]?.reference;
      if(!['vset','vnot'].includes(c.method)&&!source?.startsWith('b_'))throw new Error(`Boolean ${c.method} requires a Boolean variable`);
      if(c.method==='vset'&&c.args[0]!==null&&typeof c.args[0]==='object')throw new Error('Boolean vSet requires a literal; use vCopy for a variable');
      const right=source?(this.variables.get(source)||false):Boolean(c.args[0]);
      const value=c.method==='vnot'?!left:c.method==='vxor'?left!==right:c.method==='vand'?left&&right:c.method==='vor'?left||right:right;
      this.variables.set(c.object,value);return true;
    };
    return this.resolve(c, this);
  }
  invoke(c) {
    const handler = this.handler(c);
    if (!handler) { this.unsupported.set(`${c.object || ''}.${c.method}`, c); return undefined; }
    return handler();
  }
  execute(rules) {
    //4429a0 resets54c06c for each program dispatch.43ef00 stops the NEXT
    //rule, while the remaining actions of the current rule still execute.
    this.continueRequested=false;
    for (const rule of rules) {
      if(this.continueRequested)break;
      if (!(rule.mask & this.difficulty)) continue;
      let matched = true, unknown = false;
      for (const c of rule.conditions) {
        const value = this.invoke(c);
        if (value === undefined) { unknown = true; break; }
        if (Boolean(value) === c.negate) { matched = false; break; }
      }
      // Unknown predicates must not activate their false branch.
      if (unknown) continue;
      for (const c of matched ? rule.actions : rule.otherwise) {
        const delay = c.delays[Math.log2(this.difficulty)];
        if (delay > 0) {
          if (this.queue.length >= 512) throw new Error('Original EventSys queue limit exceeded');
          this.queue.push({ due: this.tick + delay * 4, command: c });
        } else this.invoke(c);
      }
    }
  }
  start(tick = 0) { this.tick = tick; this.execute(this.initial.rules); }
  update(tick) {
    if (!Number.isInteger(tick) || tick < this.tick) throw new Error('EventSys ticks must be monotonic integers');
    this.tick = tick;
    // 00443150 removes each completed entry by swapping the final queued entry
    // into its slot, which matters when several events become due together.
    for (let i = 0; i < this.queue.length;) {
      if (this.queue[i].due > tick) { i++; continue; }
      const current = this.queue[i], last = this.queue.pop();
      if (i < this.queue.length) this.queue[i] = last;
      this.invoke(current.command);
    }
    this.execute(this.running.rules);
  }
}

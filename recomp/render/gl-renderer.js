// WebGL2 replay of one frame of recorder ops (recomp/host/recorder.js) as Direct3D 6 on a TNT2-class card would draw
// them. The picture is drawn into a framebuffer of the game's screen size times `scale` (it persists between frames, as
// the back buffers' memory does), then scaled onto the canvas at 4:3.
//
// What kao.exe + rdx6f.dll use (run-headless.mjs over the boot, the films and the first 3D scenes): only pre-transformed
// vertices (D3DFVF_XYZRHW: triangle strips and fans), stage 0 only (COLOROP default MODULATE, ALPHAOP MODULATE texture x
// diffuse, linear MAG/MIN filters), render states ZENABLE, ZWRITEENABLE, ZFUNC, ALPHATESTENABLE/ALPHAREF/ALPHAFUNC,
// ALPHABLENDENABLE with SRCBLEND/DESTBLEND, CULLMODE, FOGENABLE/FOGCOLOR (vertex fog: the specular alpha), SPECULARENABLE,
// ZBIAS, DITHER, LASTPIXEL. Untransformed vertices are not drawn (none seen); stage 1 is not used.

const VS3D = `#version 300 es
in vec4 aPos; in vec4 aDiff; in vec4 aSpec; in vec2 aUV;
uniform vec2 uScreen;
uniform float uHalf;   // (0.5 - 1/16) framebuffer texel in game pixels (PD192)
uniform vec2 uStretch;  // 1, or above scale 1 half a texel more over the screen (PD192)
out vec4 vDiff; out vec4 vSpec; out vec2 vUV;
void main() {
  // Direct3D pixel centres are at integer coordinates, GL's at +0.5 (of the framebuffer's texels: at scale 1 the game's
  // own rasterisation; a shift of half a game pixel at scale s would leave the first 0.5 s texel rows and columns
  // uncovered). 1/16 texel less, so a centre on an edge is inside on the left and top and outside on the right and
  // bottom: Direct3D's top-left rule (GL's own tie-break, under the y flip, left the top row out). The game clips its
  // 3D to 0..width-0.25 and 0..height-0.25 (measured), which covers every pixel centre at scale 1; above it the
  // mapping is stretched by half a texel so the last texel row and column are covered too (PD192). rhw is 1/w, so w
  // restores perspective correction
  float rhw = abs(aPos.w) < 1e-9 ? 1e-9 : aPos.w;
  float w = 1.0 / rhw;
  vec2 p = (aPos.xy * uStretch + uHalf) / uScreen * 2.0 - 1.0;
  gl_Position = vec4(p.x * w, -p.y * w, (aPos.z * 2.0 - 1.0) * w, w);
  vDiff = aDiff.zyxw; vSpec = aSpec.zyxw; vUV = aUV;
}`;

const FS3D = `#version 300 es
precision highp float;
in vec4 vDiff; in vec4 vSpec; in vec2 vUV;
uniform sampler2D uTex;
uniform bool uHasTex, uFog, uSpecular, uKeyFade;
uniform ivec3 uColor, uAlpha;   // op, arg1, arg2 (D3DTOP_*, D3DTA_*)
uniform vec3 uFogColor;
uniform int uAlphaFunc; uniform float uAlphaRef;
uniform int uDebug;
out vec4 outColor;
vec4 arg(int a, vec4 tex) {
  int s = a & 7;
  vec4 v = s == 2 ? tex : vDiff;            // 0 DIFFUSE, 1 CURRENT (stage 0: diffuse), 2 TEXTURE
  if ((a & 0x20) != 0) v = vec4(v.a);       // ALPHAREPLICATE
  if ((a & 0x10) != 0) v = 1.0 - v;         // COMPLEMENT
  return v;
}
vec4 op(int o, vec4 a1, vec4 a2, vec4 tex) {
  if (o == 2) return a1;
  if (o == 3) return a2;
  if (o == 4) return a1 * a2;
  if (o == 5) return a1 * a2 * 2.0;
  if (o == 6) return a1 * a2 * 4.0;
  if (o == 7) return a1 + a2;
  if (o == 8) return a1 + a2 - 0.5;
  if (o == 9) return (a1 + a2 - 0.5) * 2.0;
  if (o == 10) return a1 - a2;
  if (o == 11) return a1 + a2 - a1 * a2;
  if (o == 12) return mix(a2, a1, vDiff.a);
  if (o == 13) return mix(a2, a1, tex.a);
  return vDiff;                             // 1 DISABLE (stage 0: the diffuse colour)
}
bool test(float a) {
  float r = uAlphaRef;
  if (uAlphaFunc == 1) return false;
  if (uAlphaFunc == 2) return a < r;
  if (uAlphaFunc == 3) return a == r;
  if (uAlphaFunc == 4) return a <= r;
  if (uAlphaFunc == 5) return a > r;
  if (uAlphaFunc == 6) return a != r;
  if (uAlphaFunc == 7) return a >= r;
  return true;
}
void main() {
  vec4 tex = uHasTex ? texture(uTex, vUV) : vec4(1.0);
  vec3 c = clamp(op(uColor.x, arg(uColor.y, tex), arg(uColor.z, tex), tex).rgb, 0.0, 1.0);
  float a = clamp(op(uAlpha.x, arg(uAlpha.y, tex), arg(uAlpha.z, tex), tex).a, 0.0, 1.0);
  // PD178 (1.x PD009): a keyed texture faded by its diffuse alpha: the key test on the texture alone, the blend on
  // the diffuse alpha (the original's (1 - key) x diffuse is 0 inside the texture, so the fade showed nothing)
  if (uKeyFade) { if (uAlphaFunc != 0 && !test(floor(clamp(tex.a, 0.0, 1.0) * 255.0 + 0.5) / 255.0)) discard; a = clamp(vDiff.a, 0.0, 1.0); }
  else if (uAlphaFunc != 0 && !test(floor(a * 255.0 + 0.5) / 255.0)) discard;
  if (uSpecular) c = clamp(c + vSpec.rgb, 0.0, 1.0);
  if (uFog) c = mix(uFogColor, c, vSpec.a);
  outColor = vec4(c, a);
  if (uDebug == 1) outColor = vec4(tex.rgb, 1.0);
  if (uDebug == 2) outColor = vec4(vDiff.rgb, 1.0);
  if (uDebug == 3) outColor = vec4(vec3(a), 1.0);
  if (uDebug == 4) outColor = vec4(vSpec.aaa, 1.0);
}`;

const VS2D = `#version 300 es
in vec2 aPos; in vec2 aUV;
uniform vec4 uRect; uniform vec2 uScreen;
out vec2 vUV;
void main() {
  vec2 p = mix(uRect.xy, uRect.zw, aPos) / uScreen * 2.0 - 1.0;
  gl_Position = vec4(p.x, -p.y, 0.0, 1.0);
  vUV = aUV;
}`;

const FS2D = `#version 300 es
precision highp float;
in vec2 vUV;
uniform sampler2D uTex; uniform vec4 uUV; uniform bool uKeyed; uniform vec4 uFill; uniform bool uIsFill;
out vec4 outColor;
void main() {
  if (uIsFill) { outColor = uFill; return; }
  vec4 c = texture(uTex, mix(uUV.xy, uUV.zw, vUV));
  if (uKeyed && c.a < 0.5) discard;
  outColor = vec4(c.rgb, 1.0);
}`;

// The present pass with the game's gamma ramp (IDirectDrawGammaControl::SetGammaRamp, the Brightness option): each
// channel looked up in a 256-entry table, as the display hardware applies the ramp to the primary surface.
const VSG = `#version 300 es
out vec2 vUv;
void main() {
  vec2 p = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2));
  vUv = p;
  gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);
}`;
const FSG = `#version 300 es
precision highp float;
uniform sampler2D uScreen, uRamp;
in vec2 vUv;
out vec4 outColor;
void main() {
  vec3 c = texture(uScreen, vUv).rgb;
  outColor = vec4(texture(uRamp, vec2(c.r * 255.0 / 256.0 + 0.5 / 256.0, 0.5)).r,
                  texture(uRamp, vec2(c.g * 255.0 / 256.0 + 0.5 / 256.0, 0.5)).g,
                  texture(uRamp, vec2(c.b * 255.0 / 256.0 + 0.5 / 256.0, 0.5)).b, 1.0);
}`;

const PRIM = [0, 0x0000, 0x0001, 0x0003, 0x0004, 0x0005, 0x0006];   // D3DPT_* -> POINTS, LINES, LINE_STRIP, TRIANGLES, _STRIP, _FAN
const VERTEX_FLOATS = 13;

function compile(gl, vs, fs) {
  const p = gl.createProgram();
  for (const [type, src] of [[gl.VERTEX_SHADER, vs], [gl.FRAGMENT_SHADER, fs]]) {
    const s = gl.createShader(type);
    gl.shaderSource(s, src);
    gl.compileShader(s);
    if (!gl.getShaderParameter(s, gl.COMPILE_STATUS)) throw new Error(gl.getShaderInfoLog(s));
    gl.attachShader(p, s);
  }
  gl.linkProgram(p);
  if (!gl.getProgramParameter(p, gl.LINK_STATUS)) throw new Error(gl.getProgramInfoLog(p));
  const u = {};
  const n = gl.getProgramParameter(p, gl.ACTIVE_UNIFORMS);
  for (let k = 0; k < n; k++) { const name = gl.getActiveUniform(p, k).name; u[name] = gl.getUniformLocation(p, name); }
  return { p, u, a: (name) => gl.getAttribLocation(p, name) };
}

// D3DRENDERSTATE defaults (DX6 SDK) for what the replay reads
const RS_DEFAULTS = { 7: 1, 14: 1, 15: 0, 19: 2, 20: 1, 22: 3, 23: 4, 24: 0, 25: 8, 27: 0, 28: 0, 29: 0, 34: 0, 41: 0, 47: 0 };

export class GLRenderer {
  constructor(canvas, { scale = 2 } = {}) {
    const gl = canvas.getContext('webgl2', { antialias: false, alpha: false, depth: false, stencil: false, preserveDrawingBuffer: false });
    if (!gl) throw new Error('WebGL2 is not available');
    this.gl = gl;
    this.canvas = canvas;
    this.scale = scale;
    // A lost context (PD175, the 1.x port's PD091): drawing stops until the browser gives it back, then every GL object
    // is made again and each texture uploaded again from its last upload (kept), and the game's frames go on.
    this.kept = new Map();       // texture id -> its last upload's arguments
    this.lastRamp = null;
    this.lost = false;
    this.onContext = null;       // (lost: boolean) for the page
    canvas.addEventListener('webglcontextlost', (e) => { e.preventDefault(); this.lost = true; if (this.onContext) this.onContext(true); });
    canvas.addEventListener('webglcontextrestored', () => this.restore());
    this.initGL();
    this.stats = { frames: 0, draws: 0 };
    this.debug = {};   // checks: { nodepth, nocull, noalphatest, nofog, noblend }
  }

  /** Every GL object the renderer keeps (programs, buffers, vertex arrays), made for the current context. */
  initGL() {
    const gl = this.gl;
    this.fbo = null;
    this.p3 = compile(gl, VS3D, FS3D);
    this.p2 = compile(gl, VS2D, FS2D);
    this.pg = compile(gl, VSG, FSG);
    this.vaoG = gl.createVertexArray();
    this.ramp = null;   // the gamma table texture while the game's ramp is not the identity
    this.textures = new Map();   // id -> { tex, w, h, levels, keyed }
    this.samplers = new Map();
    this.screen = { w: 0, h: 0 };
    this.vbo = gl.createBuffer();
    this.ibo = gl.createBuffer();
    this.vao3 = gl.createVertexArray();
    gl.bindVertexArray(this.vao3);
    gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo);
    gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, this.ibo);
    const S = VERTEX_FLOATS * 4;
    gl.enableVertexAttribArray(this.p3.a('aPos')); gl.vertexAttribPointer(this.p3.a('aPos'), 4, gl.FLOAT, false, S, 0);
    gl.enableVertexAttribArray(this.p3.a('aDiff')); gl.vertexAttribPointer(this.p3.a('aDiff'), 4, gl.UNSIGNED_BYTE, true, S, 16);
    gl.enableVertexAttribArray(this.p3.a('aSpec')); gl.vertexAttribPointer(this.p3.a('aSpec'), 4, gl.UNSIGNED_BYTE, true, S, 20);
    gl.enableVertexAttribArray(this.p3.a('aUV')); gl.vertexAttribPointer(this.p3.a('aUV'), 2, gl.FLOAT, false, S, 24);
    this.vao2 = gl.createVertexArray();
    gl.bindVertexArray(this.vao2);
    const quad = gl.createBuffer();
    gl.bindBuffer(gl.ARRAY_BUFFER, quad);
    gl.bufferData(gl.ARRAY_BUFFER, new Float32Array([0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 1, 1, 1, 1]), gl.STATIC_DRAW);
    gl.enableVertexAttribArray(this.p2.a('aPos')); gl.vertexAttribPointer(this.p2.a('aPos'), 2, gl.FLOAT, false, 16, 0);
    gl.enableVertexAttribArray(this.p2.a('aUV')); gl.vertexAttribPointer(this.p2.a('aUV'), 2, gl.FLOAT, false, 16, 8);
    gl.bindVertexArray(null);
    this.scratch = gl.createTexture();
    this.rs = { ...RS_DEFAULTS };
    this.tss = new Map();
    this.bound = 0;
    this.vp = null;
  }

  restore() {
    this.lost = false;
    this.initGL();
    for (const [id, a] of this.kept) this.upload(id, ...a);
    if (this.lastRamp) this.setGamma(this.lastRamp);
    if (this.onContext) this.onContext(false);
  }

  /** A new scale (Options): the framebuffer is made anew at the next frame. */
  setScale(s) {
    if (s === this.scale) return;
    this.scale = s;
    this.screen = { w: 0, h: 0 };
  }

  /** The framebuffer for a screen of w x h (made anew when the game's mode or the scale changes). */
  target(w, h) {
    const gl = this.gl;
    if (this.screen.w === w && this.screen.h === h && this.fbo) return;
    if (this.fbo) { gl.deleteFramebuffer(this.fbo); gl.deleteTexture(this.color); gl.deleteRenderbuffer(this.depth); }
    this.screen = { w, h };
    const W = w * this.scale, H = h * this.scale;
    this.color = gl.createTexture();
    gl.bindTexture(gl.TEXTURE_2D, this.color);
    gl.texStorage2D(gl.TEXTURE_2D, 1, gl.RGBA8, W, H);
    // the present pass's bilinear filter must not wrap round to the opposite edge (PD192)
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);
    gl.bindTexture(gl.TEXTURE_2D, null);
    this.depth = gl.createRenderbuffer();
    gl.bindRenderbuffer(gl.RENDERBUFFER, this.depth);
    gl.renderbufferStorage(gl.RENDERBUFFER, gl.DEPTH_COMPONENT24, W, H);
    this.fbo = gl.createFramebuffer();
    gl.bindFramebuffer(gl.FRAMEBUFFER, this.fbo);
    gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, this.color, 0);
    gl.framebufferRenderbuffer(gl.FRAMEBUFFER, gl.DEPTH_ATTACHMENT, gl.RENDERBUFFER, this.depth);
    gl.viewport(0, 0, W, H);
    gl.clearColor(0, 0, 0, 1);
    gl.clearDepth(1);
    gl.depthMask(true);
    gl.disable(gl.SCISSOR_TEST);
    gl.colorMask(true, true, true, true);
    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);
    // the game's back buffer (RGB565 / X8R8G8B8) has no alpha: destination alpha stays 1 (D3DBLEND_DESTALPHA reads 1)
    gl.colorMask(true, true, true, false);
  }

  /** A screen rect { l, t, r, b } as a GL scissor box in the framebuffer. */
  scissor(r) {
    const gl = this.gl, s = this.scale, H = this.screen.h;
    const l = Math.max(0, r.l), t = Math.max(0, r.t), rr = Math.min(this.screen.w, r.r), b = Math.min(H, r.b);
    gl.enable(gl.SCISSOR_TEST);
    gl.scissor(l * s, (H - b) * s, Math.max(0, rr - l) * s, Math.max(0, b - t) * s);
  }

  sampler(stage) {
    const gl = this.gl, st = this.tss.get(stage) || new Map();
    const mag = st.get(16) ?? 1, min = st.get(17) ?? 1, mip = st.get(18) ?? 1, au = st.get(13) ?? 1, av = st.get(14) ?? 1;
    const key = [mag, min, mip, au, av].join();
    let s = this.samplers.get(key);
    if (!s) {
      s = gl.createSampler();
      const lin = (f) => f >= 2;
      const minF = mip <= 1 ? (lin(min) ? gl.LINEAR : gl.NEAREST)
        : lin(min) ? (mip === 3 ? gl.LINEAR_MIPMAP_LINEAR : gl.LINEAR_MIPMAP_NEAREST) : (mip === 3 ? gl.NEAREST_MIPMAP_LINEAR : gl.NEAREST_MIPMAP_NEAREST);
      const wrap = (a) => (a === 2 ? gl.MIRRORED_REPEAT : a === 3 || a === 4 ? gl.CLAMP_TO_EDGE : gl.REPEAT);
      gl.samplerParameteri(s, gl.TEXTURE_MAG_FILTER, lin(mag) ? gl.LINEAR : gl.NEAREST);
      gl.samplerParameteri(s, gl.TEXTURE_MIN_FILTER, minF);
      gl.samplerParameteri(s, gl.TEXTURE_WRAP_S, wrap(au));
      gl.samplerParameteri(s, gl.TEXTURE_WRAP_T, wrap(av));
      this.samplers.set(key, s);
    }
    return s;
  }

  upload(id, w, h, rgba, keyed, levels, inv1 = false) {
    const gl = this.gl;
    this.kept.set(id, [w, h, rgba, keyed, levels, inv1]);
    if (this.lost) return;
    let t = this.textures.get(id);
    if (!t || t.w !== w || t.h !== h || t.levels !== levels.length) {
      if (t) gl.deleteTexture(t.tex);
      t = { tex: gl.createTexture(), w, h, levels: levels.length };
      gl.bindTexture(gl.TEXTURE_2D, t.tex);
      gl.texStorage2D(gl.TEXTURE_2D, levels.length + 1, gl.RGBA8, w, h);
      this.textures.set(id, t);
    } else gl.bindTexture(gl.TEXTURE_2D, t.tex);
    t.keyed = keyed;
    t.inv1 = inv1;
    gl.pixelStorei(gl.UNPACK_ALIGNMENT, 1);
    gl.texSubImage2D(gl.TEXTURE_2D, 0, 0, 0, w, h, gl.RGBA, gl.UNSIGNED_BYTE, rgba);
    levels.forEach(([lw, lh, px], k) => gl.texSubImage2D(gl.TEXTURE_2D, k + 1, 0, 0, lw, lh, gl.RGBA, gl.UNSIGNED_BYTE, px));
  }

  /** Render and blend state from the render states, for a 3D draw. */
  apply3d() {
    const gl = this.gl, rs = this.rs, u = this.p3.u;
    const zfunc = [gl.ALWAYS, gl.NEVER, gl.LESS, gl.EQUAL, gl.LEQUAL, gl.GREATER, gl.NOTEQUAL, gl.GEQUAL, gl.ALWAYS];
    const dbg = this.debug;
    if (rs[7] && !dbg.nodepth) { gl.enable(gl.DEPTH_TEST); gl.depthFunc(zfunc[rs[23]] ?? gl.LEQUAL); } else gl.disable(gl.DEPTH_TEST);
    gl.depthMask(!!rs[7] && !!rs[14]);
    if (rs[47]) { gl.enable(gl.POLYGON_OFFSET_FILL); gl.polygonOffset(0, -rs[47]); } else gl.disable(gl.POLYGON_OFFSET_FILL);
    if (rs[22] === 1 || dbg.nocull) gl.disable(gl.CULL_FACE);
    // the picture keeps its winding (y is flipped once, screen to GL): D3DCULL_CCW (3) culls what winds counter-clockwise
    // on screen, which GL with frontFace(CCW) calls front faces; D3DCULL_CW (2) the others
    else { gl.enable(gl.CULL_FACE); gl.frontFace(gl.CCW); gl.cullFace(rs[22] === 2 ? gl.BACK : gl.FRONT); }
    if (rs[27] && !dbg.noblend) {
      const f = [gl.ONE, gl.ZERO, gl.ONE, gl.SRC_COLOR, gl.ONE_MINUS_SRC_COLOR, gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA, gl.DST_ALPHA, gl.ONE_MINUS_DST_ALPHA,
        gl.DST_COLOR, gl.ONE_MINUS_DST_COLOR, gl.SRC_ALPHA_SATURATE];
      let src = f[rs[19]] ?? gl.ONE, dst = f[rs[20]] ?? gl.ZERO;
      if (rs[19] === 12) { src = gl.SRC_ALPHA; dst = gl.ONE_MINUS_SRC_ALPHA; }       // BOTHSRCALPHA
      if (rs[19] === 13) { src = gl.ONE_MINUS_SRC_ALPHA; dst = gl.SRC_ALPHA; }       // BOTHINVSRCALPHA
      gl.enable(gl.BLEND); gl.blendFunc(src, dst);
    } else gl.disable(gl.BLEND);
    gl.uniform1i(u.uAlphaFunc, rs[15] && !dbg.noalphatest ? rs[25] : 0);
    gl.uniform1f(u.uAlphaRef, (rs[24] & 0xFF) / 255);
    gl.uniform1i(u.uFog, rs[28] && !dbg.nofog ? 1 : 0);
    gl.uniform1i(u.uSpecular, rs[29] ? 1 : 0);
    gl.uniform1i(u.uDebug, dbg.output | 0);
    const fc = rs[34] >>> 0;
    gl.uniform3f(u.uFogColor, ((fc >> 16) & 0xFF) / 255, ((fc >> 8) & 0xFF) / 255, (fc & 0xFF) / 255);
    const st = this.tss.get(0) || new Map();
    const t = this.bound ? this.textures.get(this.bound) : null;
    gl.uniform3i(u.uColor, st.get(1) ?? 4, st.get(2) ?? 2, st.get(3) ?? 1);
    gl.uniform3i(u.uAlpha, st.get(4) ?? 2, st.get(5) ?? 2, st.get(6) ?? 1);
    gl.uniform1i(u.uHasTex, t ? 1 : 0);
    // PD178: rdx6's keyed format (mode 1, alpha 1 = key) with its key test (LESSEQUAL), SRCALPHA blending and stage 0
    // alpha MODULATE of texture and diffuse (or current): the distance fade of a keyed texture
    const aa1 = st.get(5) ?? 2, aa2 = st.get(6) ?? 1;
    const keyFade = !!(t && t.inv1 && rs[15] && rs[25] === 4 && rs[27] && rs[19] === 5 && rs[20] === 6 && (st.get(4) ?? 2) === 4
      && ((aa1 === 2 && (aa2 === 0 || aa2 === 1)) || (aa2 === 2 && (aa1 === 0 || aa1 === 1))));
    gl.uniform1i(u.uKeyFade, keyFade ? 1 : 0);
    gl.activeTexture(gl.TEXTURE0);
    gl.bindTexture(gl.TEXTURE_2D, t ? t.tex : null);
    gl.bindSampler(0, t ? this.sampler(0) : null);
    if (this.vp) this.scissor({ l: this.vp[1], t: this.vp[2], r: this.vp[1] + this.vp[3], b: this.vp[2] + this.vp[4] });
    else gl.disable(gl.SCISSOR_TEST);
  }

  /** A 2D quad (a fill, the game's pixels, a surface blit) on the screen: no depth, no blend. */
  quad(rect, { tex = null, uv = [0, 0, 1, 1], keyed = false, fill = null } = {}) {
    const gl = this.gl, u = this.p2.u;
    gl.useProgram(this.p2.p);
    gl.bindVertexArray(this.vao2);
    gl.disable(gl.DEPTH_TEST); gl.depthMask(false); gl.disable(gl.BLEND); gl.disable(gl.CULL_FACE); gl.disable(gl.POLYGON_OFFSET_FILL);
    gl.disable(gl.SCISSOR_TEST);
    gl.uniform2f(u.uScreen, this.screen.w, this.screen.h);
    gl.uniform4f(u.uRect, rect.l, rect.t, rect.r, rect.b);
    gl.uniform1i(u.uIsFill, fill ? 1 : 0);
    if (fill) { gl.uniform4f(u.uFill, fill[0], fill[1], fill[2], 1); gl.activeTexture(gl.TEXTURE0); gl.bindTexture(gl.TEXTURE_2D, this.scratch); }
    else {
      gl.activeTexture(gl.TEXTURE0);
      gl.bindTexture(gl.TEXTURE_2D, tex);
      gl.bindSampler(0, null);
      gl.uniform4f(u.uUV, uv[0], uv[1], uv[2], uv[3]);
      gl.uniform1i(u.uKeyed, keyed ? 1 : 0);
    }
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);
  }

  /** One frame: ops in order into the framebuffer, then the framebuffer onto the canvas. */
  frame(ops, width, height) {
    const gl = this.gl;
    if (this.lost) {
      for (const o of ops) if (o[0] === 'upload') this.kept.set(o[1], [o[2], o[3], o[4], o[5], o[6], o[7]]); else if (o[0] === 'free') this.kept.delete(o[1]);
      return;
    }
    if (this.capture) { this.captured = ops; this.capture = false; }
    this.target(width, height);
    gl.bindFramebuffer(gl.FRAMEBUFFER, this.fbo);
    gl.viewport(0, 0, width * this.scale, height * this.scale);
    // every vertex and index of the frame in one upload; indices made absolute (WebGL2 has no base vertex)
    let nv = 0, ni = 0;
    for (const o of ops) if (o[0] === 'draw' && o[2]) { nv += o[4]; ni += o[5] ? o[5].length : 0; }
    const verts = new Float32Array(nv * VERTEX_FLOATS), idx = new Uint32Array(ni);
    const at = new Map();
    nv = 0; ni = 0;
    for (const o of ops) {
      if (o[0] !== 'draw' || !o[2]) continue;
      verts.set(o[3].subarray(0, o[4] * VERTEX_FLOATS), nv * VERTEX_FLOATS);
      if (o[5]) { for (let k = 0; k < o[5].length; k++) idx[ni + k] = o[5][k] + nv; }
      at.set(o, [nv, ni]);
      nv += o[4]; ni += o[5] ? o[5].length : 0;
    }
    gl.bindVertexArray(this.vao3);
    gl.bindBuffer(gl.ARRAY_BUFFER, this.vbo);
    gl.bufferData(gl.ARRAY_BUFFER, verts, gl.STREAM_DRAW);
    gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, this.ibo);
    gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, idx, gl.STREAM_DRAW);
    for (const o of ops) {
      switch (o[0]) {
        case 'rs': this.rs[o[1]] = o[2]; break;
        case 'tss': { if (!this.tss.has(o[1])) this.tss.set(o[1], new Map()); this.tss.get(o[1]).set(o[2], o[3]); break; }
        case 'tex': if (o[1] === 0) this.bound = o[2]; break;
        case 'upload': this.upload(o[1], o[2], o[3], o[4], o[5], o[6], o[7]); break;
        case 'free': { this.kept.delete(o[1]); const t = this.textures.get(o[1]); if (t) { gl.deleteTexture(t.tex); this.textures.delete(o[1]); } break; }
        case 'vp': this.vp = o; break;
        case 'xf': break;
        case 'clear': {
          const rects = o[4] || [{ l: 0, t: 0, r: width, b: height }];
          let bits = 0;
          if (o[1] & 1) { const c = o[2]; gl.clearColor(((c >> 16) & 0xFF) / 255, ((c >> 8) & 0xFF) / 255, (c & 0xFF) / 255, 1); bits |= gl.COLOR_BUFFER_BIT; }
          if (o[1] & 2) { gl.clearDepth(o[3]); gl.depthMask(true); bits |= gl.DEPTH_BUFFER_BIT; }
          if (!bits) break;
          for (const r of rects) { this.scissor(r); gl.clear(bits); }
          break;
        }
        case 'fill': {
          const c = o[2];
          this.quad(o[1], { fill: [(c & 0xFF) / 255, ((c >> 8) & 0xFF) / 255, ((c >> 16) & 0xFF) / 255] });
          break;
        }
        case 'pixels': {
          const r = o[1];
          gl.bindTexture(gl.TEXTURE_2D, this.scratch);
          gl.pixelStorei(gl.UNPACK_ALIGNMENT, 1);
          gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA8, r.r - r.l, r.b - r.t, 0, gl.RGBA, gl.UNSIGNED_BYTE, o[2]);
          gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.NEAREST);
          gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.NEAREST);
          this.quad(r, { tex: this.scratch });
          break;
        }
        case 'blit': {
          const t = this.textures.get(o[1]);
          if (!t) break;
          const dr = o[2], sr = o[3];
          this.quad(dr, { tex: t.tex, uv: [sr.l / t.w, sr.t / t.h, sr.r / t.w, sr.b / t.h], keyed: o[4] });
          break;
        }
        case 'draw': {
          if (!o[2]) break;   // untransformed vertices: not used by the game
          const [v0, i0] = at.get(o);
          gl.useProgram(this.p3.p);
          gl.bindVertexArray(this.vao3);
          gl.uniform2f(this.p3.u.uScreen, width, height);
          gl.uniform1f(this.p3.u.uHalf, (0.5 - 1 / 16) / this.scale);
          if (this.scale > 1) gl.uniform2f(this.p3.u.uStretch, 1 + 0.5 / (this.scale * width), 1 + 0.5 / (this.scale * height));
          else gl.uniform2f(this.p3.u.uStretch, 1, 1);
          this.apply3d();
          const mode = PRIM[o[1]];
          if (o[5]) gl.drawElements(mode, o[5].length, gl.UNSIGNED_INT, i0 * 4);
          else gl.drawArrays(mode, v0, o[4]);
          this.stats.draws++;
          break;
        }
        default: break;
      }
    }
    this.stats.frames++;
    this.show();
  }

  /** For checks: the picture as the game drew it (RGBA rows, top first), at w x h by nearest sampling. */
  snapshot(w = this.screen.w, h = this.screen.h) {
    const gl = this.gl, W = this.screen.w * this.scale, H = this.screen.h * this.scale;
    const all = new Uint8Array(W * H * 4);
    gl.bindFramebuffer(gl.READ_FRAMEBUFFER, this.fbo);
    gl.readPixels(0, 0, W, H, gl.RGBA, gl.UNSIGNED_BYTE, all);
    const out = new Uint8ClampedArray(w * h * 4);
    for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) {
      const sx = Math.floor((x + 0.5) * W / w), sy = H - 1 - Math.floor((y + 0.5) * H / h);
      out.set(all.subarray((sy * W + sx) * 4, (sy * W + sx) * 4 + 4), (y * w + x) * 4);
      out[(y * w + x) * 4 + 3] = 255;
    }
    return out;
  }

  /** The game's gamma ramp: 768 16-bit entries, red, green, blue. */
  setGamma(ramp) {
    this.lastRamp = ramp;
    if (this.lost) return;
    const gl = this.gl, lut = new Uint8Array(256 * 4);
    let identity = true;
    for (let k = 0; k < 256; k++) {
      for (let c = 0; c < 3; c++) {
        const v = ramp[c * 256 + k] >> 8;
        lut[k * 4 + c] = v;
        if (Math.abs(v - k) > 1) identity = false;
      }
      lut[k * 4 + 3] = 255;
    }
    if (identity) { if (this.ramp) gl.deleteTexture(this.ramp); this.ramp = null; this.show(); return; }
    if (!this.ramp) {
      this.ramp = gl.createTexture();
      gl.bindTexture(gl.TEXTURE_2D, this.ramp);
      gl.texStorage2D(gl.TEXTURE_2D, 1, gl.RGBA8, 256, 1);
      for (const [k, v] of [[gl.TEXTURE_MIN_FILTER, gl.NEAREST], [gl.TEXTURE_MAG_FILTER, gl.NEAREST], [gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE], [gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE]]) gl.texParameteri(gl.TEXTURE_2D, k, v);
    }
    gl.bindTexture(gl.TEXTURE_2D, this.ramp);
    gl.texSubImage2D(gl.TEXTURE_2D, 0, 0, 0, 256, 1, gl.RGBA, gl.UNSIGNED_BYTE, lut);
    gl.bindTexture(gl.TEXTURE_2D, null);
    this.show();
  }

  /** The framebuffer onto the canvas at 4:3, black bars around it. */
  show() {
    const gl = this.gl, c = this.canvas;
    if (!this.fbo || this.lost) return;
    gl.bindFramebuffer(gl.READ_FRAMEBUFFER, this.fbo);
    gl.bindFramebuffer(gl.DRAW_FRAMEBUFFER, null);
    gl.disable(gl.SCISSOR_TEST);
    gl.viewport(0, 0, c.width, c.height);
    gl.clearColor(0, 0, 0, 1);
    gl.colorMask(true, true, true, true);
    gl.clear(gl.COLOR_BUFFER_BIT);
    const a = this.screen.w / this.screen.h || 4 / 3;   // the game's mode: 4:3, or a wide one (PD173)
    let w = c.width, h = Math.round(w / a);
    if (h > c.height) { h = c.height; w = Math.round(h * a); }
    const x = (c.width - w) >> 1, y = (c.height - h) >> 1;
    if (this.ramp) {
      gl.bindFramebuffer(gl.FRAMEBUFFER, null);
      gl.viewport(x, y, w, h);
      for (const cap of [gl.DEPTH_TEST, gl.BLEND, gl.CULL_FACE, gl.POLYGON_OFFSET_FILL]) gl.disable(cap);
      gl.useProgram(this.pg.p);
      gl.bindVertexArray(this.vaoG);
      gl.activeTexture(gl.TEXTURE1); gl.bindTexture(gl.TEXTURE_2D, this.ramp);
      gl.activeTexture(gl.TEXTURE0); gl.bindTexture(gl.TEXTURE_2D, this.color);
      gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
      gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
      gl.uniform1i(this.pg.u.uScreen, 0);
      gl.uniform1i(this.pg.u.uRamp, 1);
      gl.drawArrays(gl.TRIANGLES, 0, 3);
      gl.bindTexture(gl.TEXTURE_2D, null);
      gl.bindVertexArray(null);
      gl.viewport(0, 0, this.screen.w * this.scale, this.screen.h * this.scale);
    } else gl.blitFramebuffer(0, 0, this.screen.w * this.scale, this.screen.h * this.scale, x, y, x + w, y + h, gl.COLOR_BUFFER_BIT, gl.LINEAR);
    gl.bindFramebuffer(gl.FRAMEBUFFER, this.fbo);
    gl.colorMask(true, true, true, false);
  }
}

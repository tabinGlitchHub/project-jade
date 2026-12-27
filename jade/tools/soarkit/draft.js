/* The mechanical first draft: it carries every real map's edge outward, wanders the borders, lays the in-between
 * bands and repairs what the audit finds. Legal, but nobody designed it. It is the starting point and a worked example of
 * the helpers in soarkit.js. */
(function (root) {
'use strict';
function draft(kit, o) {
  const {W, H, real, wall, land} = o, T = o.terrain, Z = o.height, id = kit.id, S = 100;
  const fam = t => kit.family[t];
  // nearest map-edge cell of each kind: any, and one that can fill land (woods or rock)
  function nearest(ok) {
    const src = new Int32Array(W * H).fill(-1), d = new Uint16Array(W * H).fill(65535); let q = [];
    for (let y = 1; y < H - 1; y++) for (let x = 1; x < W - 1; x++) { const i = y * W + x;
      if (real[i] && T[i] !== kit.NONE && ok(T[i]) && (!real[i - 1] || !real[i + 1] || !real[i - W] || !real[i + W])) { src[i] = i; d[i] = 0; q.push(i); } }
    while (q.length) { const n = [];
      for (const i of q) { const x = i % W; for (const j of [x ? i - 1 : -1, x + 1 < W ? i + 1 : -1, i - W, i + W])
        if (j >= 0 && j < W * H && src[j] < 0 && !real[j]) { src[j] = src[i]; d[j] = d[i] + 1; n.push(j); } }
      q = n; }
    return {src, d};
  }
  const any = nearest(() => true), fill = nearest(t => fam(t) === 'forest' || fam(t) === 'rock');
  const base = T.slice(), at = (x, y) => Math.max(0, Math.min(H - 1, y)) * W + Math.max(0, Math.min(W - 1, x));
  const wet = new Uint8Array(W * H);
  for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
    const i = y * W + x; if (real[i]) { wet[i] = T[i] !== kit.NONE && kit.isWater[T[i]] ? 1 : 0; continue; }
    const far = at(Math.round(x + 9 * kit.noise(x, y, 34, S)), Math.round(y + 9 * kit.noise(x, y, 34, S + 1)));
    const near = any.src[i] >= 0 && any.d[i] < 4 + 3 * kit.noise(x, y, 11, S + 2);
    wet[i] = near ? (kit.isWater[base[any.src[i]]] ? 1 : 0) : real[far] ? (land[i] ? 0 : 1) : land[far] ? 0 : 1;
    if (Math.min(x, y, W - 1 - x, H - 1 - y) < 16 + 12 * kit.noise(x, y, 25, S + 3) && any.d[i] > 8) wet[i] = 1;     // the world ends in open sea
  }
  for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
    const i = y * W + x; if (real[i]) continue;
    if (wet[i]) { T[i] = id.sea; continue; }
    const k = Math.min(1, fill.d[i] / 12) * 16;
    const j = at(Math.round(x + k * kit.noise(x, y, 40, S + 5)), Math.round(y + k * kit.noise(x, y, 40, S + 6)));
    const f = fill.src[real[j] ? i : j]; T[i] = f < 0 ? id.jungle : base[f];
  }
  kit.smooth(o, 3); kit.despeck(o, 60);
  // distance to the nearest coast, both ways
  function coast(test) { const d = new Uint16Array(W * H).fill(999); let q = [];
    for (let i = 0; i < W * H; i++) if (T[i] === kit.NONE ? false : test(T[i])) { d[i] = 0; q.push(i); }
    while (q.length) { const n = []; for (const i of q) { const x = i % W; for (const j of [x ? i - 1 : -1, x + 1 < W ? i + 1 : -1, i - W, i + W])
      if (j >= 0 && j < W * H && d[j] === 999) { d[j] = d[i] + 1; n.push(j); } } q = n; } return d; }
  const toLand = coast(t => !kit.isWater[t]), toSea = coast(t => kit.isWater[t]);
  const edge = any.d;
  for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
    const i = y * W + x, t = T[i]; if (real[i]) continue;
    const n = kit.noise(x, y, 22, S + 10), m = kit.noise(x, y, 30, S + 14);
    if (t === id.sea) {
      if (toLand[i] > 26 + 14 * n && edge[i] > 7) T[i] = id.deep;
      else if (toLand[i] <= 3 + 3 * m && n > .12 && edge[i] > 2) T[i] = id.shoal;
    } else if (fam(t) === 'forest') {
      if (toSea[i] <= 3 + 2 * m && n > .12) T[i] = id.sand;
      else if (n > .42 && edge[i] > 5 && toSea[i] > 6) T[i] = t === id.ashwood ? id.ashgrass : m > .2 ? id.meadow : id.grass;
    }
  }
  const solid = () => { kit.barrier(o); kit.despeck(o, 14); kit.bridge(o, 2, 5); };
  kit.wobble(o, 2, 9, 31); kit.smooth(o, 1); solid(); kit.smooth(o, 1); solid();
  // raise the rock: a first step well inside, a second further in
  const inRock = coast(t => !kit.isRock[t]);
  for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
    const i = y * W + x; if (real[i] || !kit.isRock[T[i]]) { Z[i] = 0; continue; }
    const n = kit.noise(x, y, 12, S + 20), d = Math.min(inRock[i], edge[i] + 2);
    Z[i] = d > 10 + 4 * n ? 2 : d > 3 + 2.5 * n ? 1 : 0;
  }
  // round the steps off the same way as terrain
  for (let k = 0; k < 2; k++) { const s = Z.slice(); for (let y = 1; y < H - 1; y++) for (let x = 1; x < W - 1; x++) { const i = y * W + x; if (real[i]) continue;
    const c = [0, 0, 0]; for (let b = -1; b <= 1; b++) for (let a = -1; a <= 1; a++) { const j = i + b * W + a; if (!real[j]) c[s[j]]++; } Z[i] = c.indexOf(Math.max(...c)); if (!kit.isRock[T[i]]) Z[i] = 0; } }
  kit.settle(o);
  let r;
  for (let k = 0; k < 20; k++) {
    r = kit.audit(kit.world(o), {visible: o.visible});
    if (r.ok) break;
    kit.loosen(o, r.found.STRAIGHT, 40 + k * 11); if (k < 3) kit.despeck(o, 6); kit.barrier(o); kit.mend(o, 24, k * 9 + 1);
    kit.settle(o);
  }
  return r;
}
if (typeof module !== 'undefined' && module.exports) module.exports = draft; else root.soarDraft = draft;
})(typeof window !== 'undefined' ? window : globalThis);

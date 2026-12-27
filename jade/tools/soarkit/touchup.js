/* Touch-ups on top of draft.js (user, 2026-12-27: "do the touch-ups"): carry the ground across real maps' edges, mix the
 * two woods, and give the plain areas clearings, lakes, ridges and islets. */
'use strict';
module.exports = function (kit, o) {
  const {W, H, real, wall, terrain: T, height: Z, visible} = o, id = kit.id, n = W * H, fam = t => t === kit.NONE ? 'none' : kit.family[t];
  const N4 = i => { const x = i % W, l = []; if (x) l.push(i - 1); if (x + 1 < W) l.push(i + 1); if (i >= W) l.push(i - W); if (i + W < n) l.push(i + W); return l; };
  const dist = test => { const d = new Uint16Array(n).fill(999); let q = []; for (let i = 0; i < n; i++) if (test(i)) { d[i] = 0; q.push(i); }
    while (q.length) { const m = []; for (const i of q) for (const j of N4(i)) if (d[j] === 999) { d[j] = d[i] + 1; m.push(j); } q = m; } return d; };

  // 1. where the audit says ground stops along a map's edge, carry the map's own terrain out by an uneven amount
  const carry = seed => {
    const src = new Int32Array(n).fill(-1), depth = new Uint8Array(n); let q = [];
    for (const [dx, dy] of [[1, 0], [-1, 0], [0, 1], [0, -1]]) for (let u = 0; u < (dx ? W : H); u++) {
      let run = [];
      for (let v = 0; v <= (dx ? H : W); v++) {
        const x = dx ? u : v, y = dx ? v : u, X = x + dx, Y = y + dy, i = y * W + x, j = Y * W + X;
        if (v < (dx ? H : W) && X >= 0 && Y >= 0 && X < W && Y < H && !real[i] && real[j] && T[j] !== kit.NONE && !wall[i] && fam(T[i]) !== fam(T[j])) run.push([i, j]);
        else { if (run.length >= 5) for (let k = 0; k < run.length; k++) {
            const c = {}; for (let m = Math.max(0, k - 3); m <= Math.min(run.length - 1, k + 3); m++) c[T[run[m][1]]] = (c[T[run[m][1]]] || 0) + 1;
            const t = +Object.entries(c).sort((a, b) => b[1] - a[1])[0][0], i0 = run[k][0]; if (src[i0] < 0) { src[i0] = t; depth[i0] = 1; q.push(i0); } }
          run = []; }
      }
    }
    while (q.length) { const m = []; for (const i of q) { const x = i % W, y = i / W | 0; T[i] = src[i]; Z[i] = 0;
      if (depth[i] < 6 + 5 * kit.noise(x, y, 8, seed)) for (const j of N4(i)) if (!real[j] && !wall[j] && src[j] < 0) { src[j] = src[i]; depth[j] = depth[i] + 1; m.push(j); } } q = m; }
  };
  carry(301);

  // 2. forest and jungle: share within ~16 cells decides, noise breaks the line into fingers and groves
  const R = 16, sum = k => { const s = new Float32Array((W + 1) * (H + 1)); for (let y = 0; y < H; y++) { let r = 0; for (let x = 0; x < W; x++) { r += T[y * W + x] === k ? 1 : 0; s[(y + 1) * (W + 1) + x + 1] = s[y * (W + 1) + x + 1] + r; } } return s; };
  const box = (s, x, y) => { const a = Math.max(0, x - R), b = Math.min(W, x + R + 1), c = Math.max(0, y - R), d = Math.min(H, y + R + 1), w = W + 1; return s[d * w + b] - s[c * w + b] - s[d * w + a] + s[c * w + a]; };
  const sf = sum(id.forest), sj = sum(id.jungle), edge = dist(i => real[i]);
  for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) { const i = y * W + x; if (real[i] || T[i] !== id.forest && T[i] !== id.jungle || edge[i] < 3) continue;
    const f = box(sf, x, y), j = box(sj, x, y), share = j / (f + j); if (share > .02 && share < .98) T[i] = share + .62 * kit.noise(x, y, 11, 311) > .5 ? id.jungle : id.forest; }

  // 3. features, spaced apart, kept off real maps
  const placed = [], clear = (x, y, r) => placed.every(p => Math.hypot(p[0] - x, p[1] - y) > r + p[2]);
  const tries = (count, seed, room, ok, make) => { let k = 0; for (let a = 0; a < 6000 && k < count; a++) { const x = kit.rnd(a, seed, 1) * W | 0, y = kit.rnd(a, seed, 2) * H | 0, i = y * W + x;
    if (visible[i] && !real[i] && ok(i, x, y) && clear(x, y, room)) { make(x, y, seed + a, k); placed.push([x, y, room]); k++; } } return k; };
  const inWood = dist(i => real[i] || !['forest'].includes(fam(T[i]))), inSea = dist(i => real[i] || !kit.isWater[T[i]]);
  const S = (k, a, b, s) => a + (b - a) * kit.rnd(k, s, 7);
  const made = {
    lakes: tries(6, 401, 15, i => inWood[i] > 12, (x, y, s, k) => { const r = S(k, 5, 7.5, 1); kit.blob(o, 'meadow', x + 2, y + 1, r + 5, r + 2, .5, s); kit.blob(o, 'pond', x, y, r, r * .62, .55, s + 1); }),
    ridges: tries(6, 402, 17, i => inWood[i] > 13, (x, y, s, k) => { for (let m = -2; m <= 2; m++) kit.blob(o, 'scree', x + m * 5, y + m * (k % 2 ? 2 : -2), 7, 6, .5, s + m);
      for (let m = -2; m <= 2; m++) kit.blob(o, 'rock', x + m * 5, y + m * (k % 2 ? 2 : -2), 5.5, 4.4, .45, s + m + 9); }),
    glades: tries(16, 403, 10, i => inWood[i] > 8, (x, y, s, k) => { const r = S(k, 4, 8, 3); kit.blob(o, 'grass', x, y, r * 1.4, r, .7, s); if (k % 2) kit.blob(o, 'meadow', x, y, r * .8, r * .55, .6, s + 5); }),
    islets: tries(13, 404, 17, i => inSea[i] > 10 && (!o.fly || o.fly[i]),     // only where the rider can go
       (x, y, s, k) => { const r = S(k, 5, 8, 4); kit.blob(o, 'sea', x, y, r + 11, r + 9, .4, s + 3); kit.blob(o, 'shoal', x - 1, y + 1, r + 4, r + 2.5, .6, s + 1);
      if (k % 3 === 1) kit.blob(o, 'rock', x, y, r, r * .8, .5, s); else { kit.blob(o, 'sand', x, y, r, r * .8, .5, s); kit.blob(o, k % 3 ? 'grass' : 'palmwood', x, y - 1, r * .62, r * .45, .5, s + 2); } }),
  };

  // height for rock that has none yet: one step up inside it
  const lift = () => { const d = dist(i => !real[i] && !kit.isRock[T[i]]); for (let i = 0; i < n; i++) if (!real[i] && kit.isRock[T[i]] && !Z[i] && edge[i] > 2 && d[i] > 2 + kit.noise(i % W, i / W | 0, 7, 321)) Z[i] = 1; };
  const tidy = () => { kit.despeck(o, 12); kit.barrier(o); kit.bridge(o, 2, 5, 331); kit.settle(o); };
  kit.smooth(o, 1); tidy(); lift(); carry(302);
  // not bridge() here: it would lay a step along the map's edge again, which is the line being removed
  kit.despeck(o, 12); kit.barrier(o); kit.mend(o, 24, 77); kit.despeck(o, 5); kit.mend(o, 24, 78); kit.settle(o);
  let r;
  for (let k = 0; k < 24; k++) { r = kit.audit(kit.world(o), {visible}); if (r.ok) break;
    if (k > 5) for (const [x, y, note] of r.found.CONTACT) {        // a clash mend() can't settle: put the missing step there
      const t = id[(note.split('needs ')[1] || '').split(', ')[0]], q = 1 + k % 2; if (t === undefined) continue;
      for (let b = -q; b <= q; b++) for (let a = -q; a <= q; a++) { const X = x + a, Y = y + b, i = Y * W + X; if (X >= 0 && Y >= 0 && X < W && Y < H && !real[i] && !wall[i]) T[i] = t; }
    }
    kit.loosen(o, r.found.STRAIGHT, 500 + k * 11); kit.barrier(o); kit.mend(o, 24, k * 9 + 3); kit.settle(o); }
  r.made = made; return r;
};

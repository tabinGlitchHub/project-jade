/* Soar kit engine. Turns two small pictures (terrain and height, 1 value per 16x16 cell) into tiles, and checks them for
 * seams. Runs in a browser (window.SoarKit) and in node (jade/tools/soarkit/cli.js); the game's importer uses this same
 * file, so what you see is what the game gets.
 *
 *   const kit = SoarKit(index)                      // index = kit/atlas.json
 *   const world = kit.world({W, H, terrain, height, real, wall, treePhase, decor})
 *   world.tiles(x, y)  -> atlas tile numbers to draw at that cell, bottom first ([] on a real map's cell)
 *   kit.audit(world)   -> {errors, warnings, marks}
 *   kit.wobble / smooth / bridge / blob             // helpers that edit a terrain array in place, gap cells only
 */
(function (root) {
'use strict';
const TL = 1, TR = 2, BL = 4, BR = 8, NONE = 255;        // terrain 255 on a real map = a building or road: matches anything

function hash(x, y, s) {                                  // 0 .. 2^32-1, the same everywhere
  let h = Math.imul(x, 374761393) + Math.imul(y, 668265263) + Math.imul(s, 2147483647 - 1640531) | 0;
  h = Math.imul(h ^ h >>> 13, 1274126177);
  h = Math.imul(h ^ h >>> 16, 2246822519);
  return (h ^ h >>> 15) >>> 0;
}
const rnd = (x, y, s) => hash(x, y, s) / 4294967296;
function noise1(x, y, cell, s) {                           // smooth 0..1 noise with features about `cell` wide
  const gx = Math.floor(x / cell), gy = Math.floor(y / cell);
  let fx = x / cell - gx, fy = y / cell - gy;
  fx = fx * fx * (3 - 2 * fx); fy = fy * fy * (3 - 2 * fy);
  const a = rnd(gx, gy, s), b = rnd(gx + 1, gy, s), c = rnd(gx, gy + 1, s), d = rnd(gx + 1, gy + 1, s);
  return (a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy;
}
// three sizes added together: the shape of a natural border. Returns -1..1
const noise = (x, y, cell, s) =>
  (noise1(x, y, cell, s) * 4 + noise1(x, y, cell / 2.3, s + 1) * 2 + noise1(x, y, cell / 5, s + 2)) / 3.5 - 1;

function SoarKit(ix) {
  const names = ix.terrains.map(t => t.name), id = {}, N = names.length;
  names.forEach((n, i) => { id[n] = i; });
  const family = ix.terrains.map(t => t.family);
  const base = names.map(n => ix.terrain[n]);
  const isWater = names.map((n, i) => family[i] === 'water');
  const isRock = names.map((n, i) => family[i] === 'rock');
  const isForest = names.map((n, i) => family[i] === 'forest');
  const rockOf = names.map((n, i) => isRock[i] ? i : id[ix.rock_of[n] || 'rock']);
  const beachy = new Set(['sand', 'scrubsand', 'palmwood'].map(n => id[n]));

  // who may touch whom, and the shortest way round for those who may not
  const touch = Array.from({length: N}, (_, i) => new Uint8Array(N).fill(0).map((_, j) => i === j ? 1 : 0));
  for (const [a, b] of ix.touch) { touch[id[a]][id[b]] = 1; touch[id[b]][id[a]] = 1; }
  const step = Array.from({length: N}, () => new Int16Array(N).fill(-1));   // step[a][b]: next terrain from a toward b
  for (let b = 0; b < N; b++) {
    const q = [b]; step[b][b] = b;
    while (q.length) { const c = q.shift(); const wet = c !== b && isWater[c] && !isWater[b];   // water is never a step between two lands
      for (let a = 0; a < N; a++) if (touch[c][a] && step[a][b] < 0 && !(wet && !isWater[a])) { step[a][b] = c; q.push(a); } }
  }
  const path = (a, b) => { const p = [a]; while (a !== b) { a = step[a][b]; p.push(a); } return p; };

  function crossings(m) {
    const a = m & 1, b = m >> 1 & 1, c = m >> 2 & 1, d = m >> 3 & 1;
    return [a !== b, b !== d, c !== d, a !== c];            // top, right, bottom, left
  }
  // tile offset for corner mask m at cell (x, y): which of the two crossing places each side uses is a property of that
  // side, so the neighbour that shares it picks the same one
  function code(m, x, y) {
    if (m === 15) return hash(x, y, 5) % ix.fills;
    const c = crossings(m), side = [() => hash(x, y, 1) & 1, () => hash(x + 1, y, 2) & 1, () => hash(x, y + 1, 1) & 1, () => hash(x, y, 2) & 1];
    let v = 0, bit = 0;
    for (let i = 0; i < 4; i++) if (c[i]) v |= side[i]() << bit++;
    return ix.codes[m] + v;
  }

  function world(o) {
    const W = o.W, H = o.H, T = o.terrain, Z = o.height || new Uint8Array(W * H);
    const real = o.real || new Uint8Array(W * H);          // 1 = a real map's cell: never drawn, its terrain is a fact
    const w = {W, H, terrain: T, height: Z, real, wall: o.wall, phase: o.treePhase, decor: new Map()};
    for (const [x, y, name] of o.decor || []) w.decor.set(y * W + x, ix.object[name]);
    const CW = W + 1, ct = new Uint8Array(CW * (H + 1)), cz = new Uint8Array(CW * (H + 1));
    w.corner = ct; w.cornerHeight = cz; w.CW = CW;
    const cnt = new Uint8Array(256);
    for (let y = 0; y <= H; y++) for (let x = 0; x <= W; x++) {
      const gap = [], fixed = [], hs = []; let ground = false;
      for (const [dx, dy] of [[-1, -1], [0, -1], [-1, 0], [0, 0]]) {
        const cx = Math.min(W - 1, Math.max(0, x + dx)), cy = Math.min(H - 1, Math.max(0, y + dy)), i = cy * W + cx;
        if (real[i]) { if (T[i] !== NONE) { fixed.push(T[i]); if (!isRock[T[i]]) ground = true; } } else { gap.push(T[i]); hs.push(Z[i]); }
      }
      const from = fixed.length ? fixed : gap;             // the real map always wins on its own edge
      let best = from.length ? from[0] : id.grass, n = 0;
      for (const t of from) { cnt[t]++; if (cnt[t] > n || cnt[t] === n && t > best) { best = t; n = cnt[t]; } }
      for (const t of from) cnt[t] = 0;
      ct[y * CW + x] = best;
      hs.sort((a, b) => b - a);                            // two of four raised: raised. One: not
      cz[y * CW + x] = ground || !hs.length ? 0 : hs[hs.length - 1 >> 1];
    }
    // a cliff's lip is always rock
    for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
      const k = [y * CW + x, y * CW + x + 1, (y + 1) * CW + x, (y + 1) * CW + x + 1];
      const lo = Math.min(...k.map(c => cz[c]));
      for (const c of k) if (cz[c] > lo && !isRock[ct[c]]) ct[c] = isWater[ct[c]] ? id.rock : rockOf[ct[c]];
    }
    // steps to the nearest forest / rock corner, for lone trees and boulders round their edges
    const spread = (test, max) => {
      const d = new Uint8Array(W * H).fill(max), kind = new Uint8Array(W * H).fill(NONE); let q = [];
      for (let i = 0; i < W * H; i++) if (T[i] !== NONE && test[T[i]]) { d[i] = 0; kind[i] = T[i]; q.push(i); }
      for (let r = 1; r < max; r++) {
        const nq = [];
        for (const i of q) { const x = i % W, y = i / W | 0;
          for (const [a, b] of [[1, 0], [-1, 0], [0, 1], [0, -1]]) { const nx = x + a, ny = y + b, j = ny * W + nx;
            if (nx >= 0 && ny >= 0 && nx < W && ny < H && d[j] === max) { d[j] = r; kind[j] = kind[i]; nq.push(j); } } }
        q = nq;
      }
      return {d, kind};
    };
    let nearTree = null, nearRock = null;                  // made when the first tile is asked for
    const phase = w.phase || new Uint8Array(W * H);
    const wood = i => T[i] !== NONE && isForest[T[i]];

    function bigTree(x, y, t) {                            // which quarter of a 2x2 tree sits here, or -1 when it can't be whole
      const p = phase[y * W + x], bits = t === id.ashwood ? p >> 2 : p;
      const X = x - ((x ^ bits) & 1), Y = y - ((y ^ bits >> 1) & 1);
      if (X < 0 || Y < 0 || X + 1 >= W || Y + 1 >= H) return -1;
      for (const j of [Y * W + X, Y * W + X + 1, (Y + 1) * W + X, (Y + 1) * W + X + 1]) {
        if (T[j] !== t || (((phase[j] >> (t === id.ashwood ? 2 : 0)) ^ bits) & 3)) return -1;
        if (!real[j] && !full(j % W, j / W | 0)) return -1;
      }
      return (y - Y) * 2 + (x - X);
    }
    function full(x, y) {                                  // every corner wooded and level
      const a = y * CW + x, z = cz[a];
      for (const c of [a, a + 1, a + CW, a + CW + 1]) if (!isForest[ct[c]] || cz[c] !== z) return false;
      return true;
    }

    w.tiles = function (x, y) {
      const i = y * W + x, out = [];
      if (real[i]) return out;
      if (!nearTree) { nearTree = spread(isForest, 6); nearRock = spread(isRock, 4); }
      const a = y * CW + x, c = [ct[a], ct[a + 1], ct[a + CW], ct[a + CW + 1]], z = [cz[a], cz[a + 1], cz[a + CW], cz[a + CW + 1]];
      const kinds = [...new Set(c)].sort((p, q) => p - q);
      out.push(base[kinds[0]] + code(15, x, y));
      for (let k = 1; k < kinds.length; k++) {
        const m = c.reduce((s, t, j) => s | (t >= kinds[k] ? 1 << j : 0), 0);
        out.push(base[kinds[k]] + code(m, x, y));
      }
      if (isWater[kinds[0]] && !isWater[kinds[kinds.length - 1]]) {
        const m = c.reduce((s, t, j) => s | (isWater[t] ? 0 : 1 << j), 0);
        out.push(ix.rim[c.some(t => beachy.has(t)) ? 'beach' : 'bank'] + code(m, x, y));
      }
      const lo = Math.min(...z), hi = Math.max(...z);
      for (let l = lo + 1; l <= hi; l++) {
        const m = z.reduce((s, v, j) => s | (v >= l ? 1 << j : 0), 0);
        let rock = -1; c.forEach((t, j) => { if (z[j] >= l && isRock[t] && t > rock) rock = t; });
        out.push(ix.cliff[names[rock < 0 ? id.rock : rock]] + m);
      }
      if (hi > lo) return out;
      if (w.decor.has(i)) { out.push(w.decor.get(i)); return out; }
      const t = T[i], n = names[t];
      if (wood(i) && full(x, y)) {
        if (ix.big[n] !== undefined) {
          const q = bigTree(x, y, t);
          if (q >= 0) out.push(ix.big[n] + q);
          else if (rnd(x, y, 9) < 0.8) out.push(ix.object[t === id.ashwood ? 'tree_ash' : 'tree_green']);
        } else out.push(ix.tree[n] + ((x + y) & 1));
        return out;
      }
      // the soft fringe: lone trees thinning out from a wood, stones thinning out from rock
      if (kinds.length === 1 && family[t] === 'ground') {
        const dt = nearTree.d[i], dr = nearRock.d[i], r = rnd(x, y, 11);
        if (dt < 6 && r < [0, .42, .26, .15, .08, .04][dt] && t !== id.sand && t !== id.cinder) {
          const k = names[nearTree.kind[i]];
          out.push(ix.object[k === 'ashwood' || k === 'ashpine' ? 'tree_ash' : k === 'emberwood' ? 'tree_ember' : 'tree_green']);
        } else if (dr < 4 && r > 1 - [0, .12, .07, .03][dr]) {
          const k = names[nearRock.kind[i]];
          out.push(ix.object[k === 'rock_lava' || k === 'rock_rust' ? 'boulder_lava' : k === 'rock_ash' || k === 'rock_dust' || k === 'rock_cinder' ? 'boulder_ash' : 'boulder']);
        } else if ((n === 'grass' || n === 'meadow') && noise(x, y, 9, 21) > .35 && r < .5) {
          out.push(ix.object[noise(x, y, 14, 23) > 0 ? 'flowers' : 'tallgrass']);
        }
      }
      return out;
    };
    return w;
  }

  // ---------------------------------------------------------------- helpers: all edit T in place, gap cells only
  /* Push every border about so none runs straight. amp: how far, in cells. scale: size of the bends. */
  function wobble(o, amp = 4, scale = 14, seed = 1) {
    const {W, H, terrain: T, real} = o, src = T.slice();
    for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
      const i = y * W + x; if (real && real[i]) continue;
      const a = Math.round(x + amp * 1.6 * noise(x, y, scale, seed)), b = Math.round(y + amp * 1.6 * noise(x, y, scale, seed + 50));
      if (a < 0 || b < 0 || a >= W || b >= H) continue;
      const j = b * W + a; if (!(real && real[j])) T[i] = src[j];
    }
  }
  /* Majority of the 3x3 round each cell: rounds stair-steps, removes specks. */
  function smooth(o, passes = 1) {
    const {W, H, terrain: T, real} = o, cnt = new Uint8Array(256);
    for (let p = 0; p < passes; p++) {
      const src = T.slice();
      for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
        const i = y * W + x; if (real && real[i]) continue;
        let best = src[i], n = 0;
        for (let b = -1; b <= 1; b++) for (let a = -1; a <= 1; a++) {
          const X = x + a, Y = y + b; if (X < 0 || Y < 0 || X >= W || Y >= H) continue;
          const t = src[Y * W + X]; if (t !== NONE) cnt[t]++;
        }
        for (let b = -1; b <= 1; b++) for (let a = -1; a <= 1; a++) {
          const X = x + a, Y = y + b; if (X < 0 || Y < 0 || X >= W || Y >= H) continue;
          const t = src[Y * W + X]; if (t !== NONE) { if (cnt[t] > n || cnt[t] === n && t === src[i]) { n = cnt[t]; best = t; } cnt[t] = 0; }
        }
        T[i] = best;
      }
    }
  }
  /* Lay the in-between terrains wherever two that may not touch are close. Each band is lo..hi cells wide and wanders. */
  function bridge(o, lo = 2, hi = 5, seed = 7) {
    const {W, H, terrain: T, real} = o; let left = 0;
    for (let pass = 0; pass < 8; pass++) {
      const src = T.slice(); left = 0;
      for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
        const i = y * W + x; if (real && real[i]) continue;
        const a = src[i], want = lo + (hi - lo) * (noise(x, y, 9, seed) + 1) / 2, r = pass < 6 ? Math.ceil(want) : 1;
        let bd = 1e9, bt = -1;
        for (let dy = -r; dy <= r; dy++) for (let dx = -r; dx <= r; dx++) {
          const X = x + dx, Y = y + dy; if (X < 0 || Y < 0 || X >= W || Y >= H) continue;
          const j = Y * W + X, b = src[j]; if (b === NONE || touch[a][b]) continue;
          const d = dx * dx + dy * dy; if (d < bd && (pass > 5 || d <= want * want)) { bd = d; bt = j; }
        }
        if (bt < 0) continue;
        left++;
        const b = src[bt], p = path(a, b);
        // the side that gives way: never a real map; otherwise water and rock keep their shape, woods retreat
        const keep = (t, k) => o.wall && o.wall[k] ? 9 : isWater[t] ? 3 : isRock[t] ? 2 : isForest[t] ? 0 : 1;
        const n = p[p.length - 2], ka = keep(a, i), kb = keep(b, bt);
        if (o.wall && o.wall[i] && family[n] === 'ground') continue;
        if (real && real[bt] || ka < kb || ka === kb && a < b || pass > 5) T[i] = n;
      }
      if (!left) break;
    }
    return mend(o);
  }
  // in the band behind walkable ground no open ground fits between, so trees, rock and water may meet there
  const forced = (o, i, j, a, b) => !!o.wall && !!(o.wall[i] || o.wall[j]) && family[a] !== 'ground' && family[b] !== 'ground';
  /* Corners where three or more terrains meet: change single cells to whatever fits all their neighbours. */
  function mend(o, sweeps = 14, seed = 0) {
    const {W, H, terrain: T, real, wall} = o; let bad = 0;
    const round = i => { const x = i % W, l = []; if (x) l.push(i - 1); if (x + 1 < W) l.push(i + 1); if (i >= W) l.push(i - W); if (i + W < W * H) l.push(i + W); return l; };
    const clash = (i, t, l) => { let c = 0, same = 0; for (const j of l) { const b = T[j]; if (b === NONE) continue; if (b === t) same++;
      else if (!touch[t][b] && !(real && real[j]) && !forced(o, i, j, t, b)) c += 2; else if (!touch[t][b]) c += .4; } return c + (same ? same > 1 ? 0 : .3 : .9); };
    let todo = []; for (let i = 0; i < W * H; i++) if (!(real && real[i])) todo.push(i);
    for (let k = 0; k < sweeps && todo.length; k++) {
      const next = new Set(); bad = 0;
      for (const i of todo) {
        const l = round(i), now = clash(i, T[i], l); if (now < 2) continue;
        bad++;
        const opts = new Set(); for (const j of l) if (T[j] !== NONE) { opts.add(T[j]); for (const q of l) if (T[q] !== NONE) for (const t of path(T[j], T[q])) opts.add(t); }
        let best = T[i], bc = now + (k > 4 ? rnd(i, k, 3 + seed) * 1.5 : 0);
        for (const t of opts) { if (wall && wall[i] && family[t] === 'ground') continue; const c = clash(i, t, l) + rnd(i, t + k * 40, 4 + seed) * .3; if (c < bc) { bc = c; best = t; } }
        T[i] = best; next.add(i); for (const j of l) if (!(real && real[j])) { next.add(j); for (const q of round(j)) if (!(real && real[q])) next.add(q); }
      }
      todo = [...next];
    }
    return bad;
  }
  /* Paint a natural-edged patch: an ellipse with a wandering outline. */
  function blob(o, name, cx, cy, rx, ry = rx, rough = .35, seed = 1) {
    const {W, H, terrain: T, real} = o;
    for (let y = Math.max(0, cy - ry * 2 | 0); y < Math.min(H, cy + ry * 2); y++) for (let x = Math.max(0, cx - rx * 2 | 0); x < Math.min(W, cx + rx * 2); x++) {
      const i = y * W + x; if (real && real[i]) continue;
      if (Math.hypot((x - cx) / rx, (y - cy) / ry) < 1 + rough * 1.5 * noise(x, y, Math.max(6, Math.min(rx, ry)), seed)) T[i] = id[name];
    }
  }

  /* Give patches smaller than `min` cells to whatever surrounds them most. */
  function despeck(o, min = 14) {
    const {W, H, terrain: T, real} = o, lab = new Uint8Array(W * H);
    for (let s = 0; s < W * H; s++) {
      if (lab[s] || real && real[s]) continue;
      const q = [s], round = {}; lab[s] = 1; let fixed = false;
      for (let h = 0; h < q.length; h++) { const i = q[h], x = i % W;
        for (const j of [x ? i - 1 : -1, x + 1 < W ? i + 1 : -1, i - W, i + W]) { if (j < 0 || j >= W * H) continue;
          if (real && real[j]) { if (T[j] === T[s]) fixed = true; else if (T[j] !== NONE) round[T[j]] = (round[T[j]] || 0) + .5; continue; }
          if (T[j] !== T[s]) round[T[j]] = (round[T[j]] || 0) + 1; else if (!lab[j]) { lab[j] = 1; q.push(j); } } }
      if (q.length >= min || fixed) continue;
      const best = Object.entries(round).sort((a, b) => b[1] - a[1])[0];
      if (best) for (const i of q) if (!(o.wall && o.wall[i] && family[best[0]] === 'ground')) T[i] = +best[0];
    }
  }
  /* Behind walkable ground there must be trees, rock or water: turn open cells there into the nearest of those. */
  function barrier(o) {
    const {W, H, terrain: T, real, wall} = o; if (!wall) return;
    const src = T.slice();
    for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
      const i = y * W + x; if (real[i] || !wall[i] || family[T[i]] !== 'ground') continue;
      let bd = 1e9, b = id.jungle;
      for (let r = 1; r < 14 && bd > 1e8; r++) for (let dy = -r; dy <= r; dy++) for (let dx = -r; dx <= r; dx++) {
        if (Math.max(Math.abs(dx), Math.abs(dy)) !== r) continue;
        const X = x + dx, Y = y + dy; if (X < 0 || Y < 0 || X >= W || Y >= H) continue;
        const t = src[Y * W + X]; if (t === NONE || family[t] === 'ground') continue;
        const d = dx * dx + dy * dy; if (d < bd) { bd = d; b = t; }
      }
      T[i] = b;
    }
  }
  /* Cliffs may only drop one level at a time, and only rock is raised. */
  function settle(o) {
    const {W, H, terrain: T, real, height: Z} = o;
    for (let i = 0; i < W * H; i++) if (real[i] || !isRock[T[i]]) Z[i] = 0;
    for (let more = true; more;) { more = false;
      for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) { const i = y * W + x; if (Z[i] < 2) continue;
        for (let b = -1; b <= 1; b++) for (let a = -1; a <= 1; a++) { const X = x + a, Y = y + b; if (X < 0 || Y < 0 || X >= W || Y >= H) continue;
          const j = Y * W + X; if (!real[j] && Z[i] > Z[j] + 1) { Z[i] = Z[j] + 1; more = true; } } } }
  }
  /* Break up borders the audit called straight: push a small bump across each, one side then the other. */
  function loosen(o, found, seed = 1) {
    const {W, H, terrain: T, real, height: Z} = o;
    found.forEach(([x, y, note], n) => {
      const A = note.startsWith('straight cliff') ? Z : T, i = Math.min(H - 1, y) * W + Math.min(W - 1, x);
      let a = -1, b = -1;
      for (const j of [i, i - 1, i - W, i - W - 1]) { if (j < 0 || real[j]) continue; if (a < 0) a = A[j]; else if (A[j] !== a) b = A[j]; }
      if (b < 0) return;
      const src = A.slice();
      for (const [t, k] of [[rnd(x, y, seed) < .5 ? a : b, 0], [rnd(x, y, seed) < .5 ? b : a, 6]]) {
        const cx = x + (k ? (rnd(x, y, seed + 3) - .5) * 12 : 0), cy = y + (k ? (rnd(x, y, seed + 4) - .5) * 12 : 0), r = 2 + rnd(x, y, seed + 5) * 1.6;
        for (let Y = Math.max(0, cy - 4 | 0); Y < Math.min(H, cy + 5); Y++) for (let X = Math.max(0, cx - 4 | 0); X < Math.min(W, cx + 5); X++) {
          const j = Y * W + X; if (real[j] || Math.hypot(X + .5 - cx, Y + .5 - cy) > r || src[j] !== a && src[j] !== b) continue;
          if (A === T && o.wall && o.wall[j] && family[t] === 'ground') continue;
          A[j] = t;
        }
      }
    });
  }

  // ---------------------------------------------------------------- audit
  /* STRAIGHT: a border that stays within about a cell of a straight line, at any angle, for LONG steps.
 * Dead level or upright runs of FLAT cells count too.
   * CONTACT: two terrains that need a step between them. EDGE: the gap doesn't continue a real map's edge.
   * BARRIER: open ground right behind where the player walks. SPECK / THIN: too small to draw. HEIGHT: cliffs that skip a level or are too narrow.
   */
  function audit(w, opt = {}) {
    const LONG = opt.long || 16, FLAT = opt.flat || 10, {W, H, real, CW, corner: ct, cornerHeight: cz, terrain: T, height: Z} = w;
    const found = {STRAIGHT: [], CONTACT: [], EDGE: [], BARRIER: [], SPECK: [], THIN: [], HEIGHT: []}, add = (k, x, y, note) => found[k].push([x, y, note]);
    const seen = opt.visible || null, vis = i => !seen || seen[i];
    // borders are followed on the cell grid. A border is a run of cell sides with the same two terrains (or heights) either side
    const R = (x, y) => real[y * W + x], tied = (i, j) => w.wall && (w.wall[i] || w.wall[j]);
    function borders(val, label, kind) {
      const sides = new Map();                              // corner -> [[next corner, pair]]
      const link = (a, b, p) => { for (const [s, t] of [[a, b], [b, a]]) { if (!sides.has(s)) sides.set(s, []); sides.get(s).push([t, p]); } };
      for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
        const i = y * W + x; if (real[i]) continue;
        if (x + 1 < W && !real[i + 1] && val[i] !== val[i + 1] && vis(i) && !tied(i, i + 1)) link(y * CW + x + 1, (y + 1) * CW + x + 1, Math.min(val[i], val[i + 1]) * 256 + Math.max(val[i], val[i + 1]));
        if (y + 1 < H && !real[i + W] && val[i] !== val[i + W] && vis(i) && !tied(i, i + W)) link((y + 1) * CW + x, (y + 1) * CW + x + 1, Math.min(val[i], val[i + W]) * 256 + Math.max(val[i], val[i + W]));
      }
      const used = new Set(), key = (a, b) => a < b ? a * 2 + (b - a === 1 ? 0 : 1) : b * 2 + (a - b === 1 ? 0 : 1);
      const walk = (s, n, p) => {
        const c = [s, n]; used.add(key(s, n));
        for (;;) {
          const at = c[c.length - 1], next = sides.get(at).filter(([t, q]) => q === p && !used.has(key(at, t)));
          if (sides.get(at).length !== 2 || next.length !== 1) return c;
          used.add(key(at, next[0][0])); c.push(next[0][0]);
        }
      };
      const chains = [];
      for (const ends of [true, false]) for (const [s, l] of sides) {
        if (ends && l.length === 2) continue;
        for (const [n, p] of l) if (!used.has(key(s, n))) chains.push([walk(s, n, p), p]);
      }
      for (const [c, p] of chains) for (let k = 1, run = 1; k < c.length; k++) {
        const turn = k + 1 >= c.length || c[k + 1] - c[k] !== c[k] - c[k - 1];
        if (!turn) { run++; continue; }
        if (run >= FLAT) { const q = c[k - (run >> 1)]; add(kind, q % CW, q / CW | 0, label(p >> 8, p & 255) + ' (level, ' + run + ' cells)'); }
        run = 1;
      }
      for (const [c, p] of chains) for (let k = 0; k + LONG < c.length;) {
        const xy = c.slice(k, k + LONG + 1).map(q => [q % CW, q / CW | 0]), [x0, y0] = xy[0], [x1, y1] = xy[LONG], len = Math.hypot(x1 - x0, y1 - y0);
        let off = 0, lo = 0, hi = 0;
        if (len < LONG * .6) { k += 3; continue; }
        for (const [x, y] of xy) { const d = ((x - x0) * (y1 - y0) - (y - y0) * (x1 - x0)) / len; lo = Math.min(lo, d); hi = Math.max(hi, d); }
        off = hi - lo;
        if (off < 1.45 && x0 !== x1 && y0 !== y1) { const m = xy[LONG >> 1]; add(kind, m[0], m[1], label(p >> 8, p & 255) + ' (slanted)'); k += LONG; } else k += 3;
      }
    }
    borders(T, (a, b) => 'straight border ' + names[a] + ' / ' + names[b], 'STRAIGHT');
    borders(Z, (a, b) => 'straight cliff ' + a + ' / ' + b, 'STRAIGHT');
    let gapCells = 0;
    const open = i => T[i] !== NONE && family[T[i]] === 'ground';
    for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) {
      const i = y * W + x; if (real[i]) continue; gapCells++;
      if (!vis(i)) continue;
      if (w.wall && w.wall[i] && open(i)) add('BARRIER', x, y, names[T[i]] + ' right behind walkable ground');
      for (const [dx, dy] of [[1, 0], [0, 1], [-1, 0], [0, -1]]) {
        const X = x + dx, Y = y + dy; if (X < 0 || Y < 0 || X >= W || Y >= H) continue;
        const j = Y * W + X, a = T[i], b = T[j];
        if (real[j]) {
          continue;
        } else if ((dx > 0 || dy > 0) && !touch[a][b] && !forced(w, i, j, a, b)) add('CONTACT', x, y, names[a] + ' / ' + names[b] + ': needs ' + path(a, b).slice(1, -1).map(t => names[t]).join(', '));
        if (!real[j] && (dx > 0 || dy > 0) && Math.abs(Z[i] - Z[j]) > 1) add('HEIGHT', x, y, 'cliff jumps from level ' + Z[i] + ' to ' + Z[j]);
      }
      // drawn at all? a cell none of whose corners took its terrain has vanished
      const a = y * CW + x, t = T[i];
      if (ct[a] !== t && ct[a + 1] !== t && ct[a + CW] !== t && ct[a + CW + 1] !== t && !(Z[i] && !isRock[t])) {
        const byMap = [[1, 0], [0, 1], [-1, 0], [0, -1], [1, 1], [-1, 1], [1, -1], [-1, -1]].some(([p, q]) => x + p >= 0 && y + q >= 0 && x + p < W && y + q < H && R(x + p, y + q));
        if (!byMap) add('THIN', x, y, names[t] + ' too thin to draw');
      }
      if (Z[i] && isWater[t]) add('HEIGHT', x, y, 'raised water');
    }
    // a map's edge showing as a line: another family of terrain running along it for 8 cells or more
    for (const [dx, dy] of [[1, 0], [-1, 0], [0, 1], [0, -1]]) for (let u = 0; u < (dx ? W : H); u++) {
      let run = 0;
      for (let v = 0; v <= (dx ? H : W); v++) {
        const x = dx ? u : v, y = dx ? v : u, X = x + dx, Y = y + dy, i = y * W + x, j = Y * W + X;
        const bad = v < (dx ? H : W) && X >= 0 && Y >= 0 && X < W && Y < H && !real[i] && real[j] && vis(i) && T[j] !== NONE && !(w.wall && w.wall[i]) && family[T[i]] !== family[T[j]];
        if (bad) run++;
        else { if (run >= 8) add('EDGE', dx ? u : v - (run >> 1), dx ? v - (run >> 1) : u, run + ' cells along a real map\'s edge don\'t continue it'); run = 0; }
      }
    }
    // specks: patches under 12 cells that touch no real map
    const lab = new Uint8Array(W * H);
    for (let s = 0; s < W * H; s++) {
      if (lab[s] || real[s]) continue;
      const q = [s]; lab[s] = 1; let touches = false;
      for (let h = 0; h < q.length; h++) { const i = q[h], x = i % W;
        for (const j of [x ? i - 1 : -1, x + 1 < W ? i + 1 : -1, i - W, i + W]) { if (j < 0 || j >= W * H) continue;
          if (real[j]) { touches = true; continue; } if (!lab[j] && T[j] === T[s]) { lab[j] = 1; q.push(j); } } }
      if (q.length < 12 && !touches && vis(s)) add('SPECK', s % W, s / W | 0, names[T[s]] + ' patch of only ' + q.length);
    }
    const must = ['STRAIGHT', 'CONTACT', 'BARRIER'], count = {}; for (const k in found) count[k] = found[k].length;
    return {ok: must.every(k => !count[k]), must, count, found, gapCells};
  }
  return {index: ix, names, id, family, touch, path, world, wobble, smooth, bridge, mend, blob, despeck, barrier, settle, loosen, audit, noise, noise1, rnd, hash, isWater, isRock, isForest, NONE};
}
// little codecs for world.js: base64 of [value, run length (3 bytes)] records
SoarKit.unpack = function (s, n) {
  const bin = typeof atob === 'function' ? atob(s) : Buffer.from(s, 'base64').toString('binary'), out = new Uint8Array(n);
  let p = 0; for (let i = 0; i < bin.length; i += 4) { const r = bin.charCodeAt(i + 1) | bin.charCodeAt(i + 2) << 8 | bin.charCodeAt(i + 3) << 16; out.fill(bin.charCodeAt(i), p, p += r); }
  return out;
};
if (typeof module !== 'undefined' && module.exports) module.exports = SoarKit; else root.SoarKit = SoarKit;
})(typeof window !== 'undefined' ? window : globalThis);

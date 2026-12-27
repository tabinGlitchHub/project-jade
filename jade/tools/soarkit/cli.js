/* node cli.js JOB.json: the bridge soar_kit.py uses. Raw files hold one byte per cell.
 * job: {index, W, H, terrain, height, real, wall, treePhase, visible, land, decor, draft, audit, out}
 * writes out.tiles (per cell: count byte, then uint16 atlas numbers), out.terrain, out.height, out.json (the audit). */
'use strict';
const fs = require('fs'), path = require('path');
const job = JSON.parse(fs.readFileSync(process.argv[2], 'utf8'));
const kit = require('./soarkit.js')(JSON.parse(fs.readFileSync(job.index, 'utf8')));
const raw = k => job[k] ? new Uint8Array(fs.readFileSync(job[k])) : null, n = job.W * job.H;
const o = {W: job.W, H: job.H, terrain: raw('terrain'), height: raw('height') || new Uint8Array(n), real: raw('real') || new Uint8Array(n),
  wall: raw('wall'), treePhase: raw('treePhase'), visible: raw('visible'), land: raw('land'), fly: raw('fly'), decor: job.decor || []};
let audit = null;
if (job.draft) audit = require('./draft.js')(kit, o);
if (job.touchup) audit = require('./touchup.js')(kit, o);
const w = kit.world(o);
if (job.audit && !audit) audit = kit.audit(w, {visible: o.visible});
const buf = Buffer.alloc(n * 25); let p = 0;
for (let y = 0; y < job.H; y++) for (let x = 0; x < job.W; x++) {
  const t = w.tiles(x, y); buf[p++] = t.length;
  for (const v of t) { buf.writeUInt16LE(v, p); p += 2; }
}
fs.writeFileSync(job.out + '.tiles', buf.subarray(0, p));
fs.writeFileSync(job.out + '.terrain', o.terrain); fs.writeFileSync(job.out + '.height', o.height);
fs.writeFileSync(job.out + '.json', JSON.stringify(audit || {}));

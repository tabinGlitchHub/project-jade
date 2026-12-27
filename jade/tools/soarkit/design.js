/* YOUR DESIGN. studio.html runs this every time it loads, on top of the draft. Edit it, reload, look, repeat.
 *
 * o.terrain and o.height hold one value per cell: index y * o.W + x. Terrain values are kit.id.<name>.
 * Cells with o.real[i] === 1 are the game's real maps: anything you write there is ignored.
 * decor: [[x, y, 'boulder'], ...] single things you place by hand (names: index.object in kit/atlas.json).
 */
function design(kit, o) {
  const decor = [];

  // Start from the draft (already in o). To start from nothing instead:
  //   for (let i = 0; i < o.terrain.length; i++) if (!o.real[i]) { o.terrain[i] = kit.id.sea; o.height[i] = 0; }

  // Example: a lake with a meadow round it, in the forest west of Petalburg.
  //   kit.blob(o, 'meadow', 110, 250, 13, 9, .4, 1);
  //   kit.blob(o, 'pond',   110, 250,  7, 4, .4, 2);

  // Always finish with these, in this order. They are what keeps the map free of seams.
  finish(kit, o);
  return decor;
}

function finish(kit, o, rounds = 20) {
  const now = kit.audit(kit.world(o), {visible: o.visible});
  if (now.ok) return now;                                // already clean: change nothing
  kit.despeck(o); kit.barrier(o); kit.bridge(o); kit.settle(o);
  for (let k = 0; k < rounds; k++) {
    const r = kit.audit(kit.world(o), {visible: o.visible});
    if (r.ok) return r;
    kit.loosen(o, r.found.STRAIGHT, 200 + k * 11); kit.barrier(o); kit.mend(o, 24, k * 9 + 5); kit.settle(o);
  }
}

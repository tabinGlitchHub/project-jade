# Soaring map handover check: soar_design_curated_09

2026-12-15 20:52. pack_id 347de3dd48e6. 265843 cells delivered.

**1 errors, 2 warnings.** Not merged.

## Errors

- 1 cells touching the player's ground aren't a barrier tile (rule M10), e.g. (606,119) 0x1ae walk

## Warnings

- 156 side-by-side pairs vanilla never uses and the manifest doesn't list (rule S2), e.g. (5,230) E: 0x13d|0x13e, (6,230) N: 0x13e|0x170, (10,230) N: 0x170|0x1dc, (11,230) N: 0x123|0x1dd, (12,230) N: 0x124|0x1dc, (13,230) N: 0x125|0x1dd, (14,230) N: 0x150|0x1dc, (15,230) N: 0x165|0x1dd
- 23 cells 2-3 cells from the player's ground aren't a barrier tile (rule S9), e.g. (128,407) 0x13e walk, (129,407) 0x11c walk, (130,407) 0x13d walk, (131,407) 0x239 walk, (128,408) 0x239 walk, (129,408) 0x124 walk, (130,408) 0x124 walk, (129,409) 0x239 walk

## Notes

- phase: tiles; summary: Claude Design's tiles 09, curated by Claude Code: the Route 103/110 touch-up dropped (real maps stay untouched); thin sandbars, sand slivers and the broken strip south of the Battle Frontier made sea; tiny gap ponds made land; gap grass and sand re-tiled as forest (rock only where rock was delivered) with vanilla neighbours and forest phase; region 5's seams with regions 1 and 6 blended (north-west seam blend). Region 5 itself is still today's fill.
- zones: real map 132906, deep sea 116107, sea 83133, forest 44364, shallows / reef 16084, grassland 12542, hills / cliffs 10853, rain forest 8907, meadow 3848, beach / sand 3774, volcanic ash 2306, mountain / high rock 1466, desert sand 1022, river / lake 832
- region south-west mainland: 48452 cells
- region south-central sea: 58610 cells
- region south-east sea: 55376 cells
- region north-east sea: 68960 cells
- region north-centre land: 34400 cells
- region north-west seam blend: 45 cells
- 7 map-edge cells use a tile vanilla never puts anything beside on that side, so the M3 test skips them (check by eye): (248,366) W, (537,120) N, (538,120) N, (539,120) N, (540,120) N, (541,120) N, (542,120) N
- 372 edges where the tileset pair changes between secondary tiles (check by eye)

Previews: `out\soar_design_import\soar_design_curated_09`

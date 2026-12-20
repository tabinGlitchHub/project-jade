# Soaring map handover check: soar_design_handover_tiles_09.zip

2026-12-15 19:54. pack_id 347de3dd48e6. 265822 cells delivered.

**0 errors, 2 warnings.** Check only.

## Warnings

- 183 side-by-side pairs vanilla never uses and the manifest doesn't list (rule S2), e.g. (4,230) N: 0x13d|0x170, (5,230) N: 0x124|0x170, (6,230) N: 0x13e|0x170, (10,230) N: 0x170|0x1dc, (11,230) N: 0x123|0x1dd, (12,230) N: 0x124|0x1dc, (13,230) N: 0x125|0x1dd, (14,230) N: 0x150|0x1dc
- 9 cells 2-3 cells from the player's ground aren't a barrier tile (rule S9), e.g. (128,407) 0x13e walk, (129,407) 0x11c walk, (130,407) 0x13d walk, (131,407) 0x239 walk, (128,408) 0x239 walk, (129,408) 0x124 walk, (130,408) 0x124 walk, (129,409) 0x239 walk

## Notes

- phase: tiles; summary: Everything delivered so far in one manifest: regions 1 (south-west mainland, with the Route 103/110 touch-up), 2, 3 and 4 (south-central, south-east and north-east seas) and 6 (north-centre land). Region 5 (north-west) is not done. This is the same content as tiles 04, 06 and 07, merged; tiles 05 is superseded by 06.
- zones: real map 132906, deep sea 116107, sea 83133, forest 44364, shallows / reef 16084, grassland 12542, hills / cliffs 10853, rain forest 8907, meadow 3848, beach / sand 3774, volcanic ash 2306, mountain / high rock 1466, desert sand 1022, river / lake 832
- region south-west mainland: 48452 cells
- region Route 103/110 seam touch-up: 24 cells
- region south-central sea: 58610 cells
- region south-east sea: 55376 cells
- region north-east sea: 68960 cells
- region north-centre land: 34400 cells
- 7 map-edge cells use a tile vanilla never puts anything beside on that side, so the M3 test skips them (check by eye): (248,366) W, (537,120) N, (538,120) N, (539,120) N, (540,120) N, (541,120) N, (542,120) N
- 28 edges where the tileset pair changes between secondary tiles (check by eye)

Previews: `out\soar_design_import\soar_design_handover_tiles_09`

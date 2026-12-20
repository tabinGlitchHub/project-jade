# Soaring map handover check: ho_bad

2026-12-15 11:14. pack_id 347de3dd48e6. 48452 cells delivered.

**3 errors, 2 warnings.** Not merged.

## Errors

- 208 seam cells aren't a vanilla neighbour of the map cell they touch (rule M3), e.g. (47,263) E: 0x1dd next to 0x0c7, (47,265) E: 0x1dd next to 0x0c7, (47,267) E: 0x1dd next to 0x016, (194,267) S: 0x1dc next to 0x190, (195,267) S: 0x1dd next to 0x170, (196,267) S: 0x1dc next to 0x170, (205,267) S: 0x1dd next to 0x192, (206,267) S: 0x1dc next to 0x073
- 4 lone cells (a 1-cell pond or island, rule M6), e.g. [(194, 291, 'water'), (195, 294, 'water'), (196, 296, 'water'), (158, 359, 'land')]
- 3 cells touching the player's ground aren't a barrier tile (rule M10), e.g. (88,245) 0x001 walk, (88,246) 0x001 walk, (188,298) 0x001 walk

## Warnings

- no HANDOVER.md notes
- 1032 side-by-side pairs vanilla never uses and the manifest doesn't list (rule S2), e.g. (1,230) S: 0x170|0x1dd, (2,230) E: 0x170|0x1d5, (2,230) S: 0x170|0x1dc, (3,230) N: 0x1d5|0x170, (4,230) N: 0x1d4|0x170, (5,230) N: 0x1d5|0x170, (6,230) N: 0x1d4|0x170, (7,230) N: 0x1d5|0x170

## Notes

- phase: tiles; summary: South-west mainland, first pass.
- region region 1: 48452 cells
- 1 map-edge cells use a tile vanilla never puts anything beside on that side, so the M3 test skips them (check by eye): (248,366) W

Previews: `out\soar_design_import\ho_bad`

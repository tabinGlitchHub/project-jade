# 96 Map editor

Goal 25. Redraw, lengthen and add overworld maps in a local page: `py jade/tools/jade.py mapedit` (port 8774).
Code: `jade/tools/mapedit.py` (server, plan, apply), `jade/tools/mapedit/index.html` (the page). Drafts:
`jade/input/maps/<MAP_ID>.json`. Porymap still does what the page doesn't: new people, signs and their scripts.

```mermaid
flowchart TD
    OPEN["Page: pick a map, or New map<br/>(tiles, music, weather copied from another map)"] --> EDIT["Brush, fill, copy; walking and height;<br/>move things; add doors"]
    OPEN --> LEN["Lengthen: add or remove rows/columns<br/>anywhere; new ones repeat the last 2"]
    LEN --> LIM{"allowed?"}
    LIM -->|"(w+15) x (h+14) over 10240, an underwater twin,<br/>a second version of the map, a shared layout"| NO["refused, with the reason"]
    LIM -->|yes| DRAFT
    EDIT --> DRAFT["draft saved by itself;<br/>the game is untouched"]
    DRAFT --> PLAN["Put into the game: plan() works out every file<br/>and lists it; all drafts go in together"]
    PLAN --> AUTO["Moved by itself: objects, doors, triggers, signs;<br/>the map's script positions and warps to it from any script;<br/>neighbours' offsets on both sides; heal spots;<br/>placements.json and quests.json"]
    PLAN --> HAND["Listed to check by hand: C code naming the map,<br/>positions held in variables, shared scripts,<br/>scripted walks across the new part, dead doors"]
    AUTO & HAND --> APPLY["Apply: old files kept in out/map_backups/<br/>(taken back with one button while unchanged)"]
    APPLY --> BUILD["jade.py build, check"]
    APPLY --> SOAR["Added parts never show on the soaring map (G25-b):<br/>map_stretch.json records them; soarmap.py draws the map without them<br/>(--spots refreshes landing tiles, by itself); take-off counts back<br/>(JadeSoar_GetDrawnPos). From the air previews it"]
    LAND["Hidden maps reached only by soaring:<br/>a landing spot in the soaring screen<br/>(16 spots, kind HIDDEN, flow 60)"]
    APPLY -.-> LAND

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    class OPEN,EDIT,LEN,LIM,NO,DRAFT,PLAN,AUTO,HAND,APPLY,BUILD,SOAR done
    class LAND done
```

- **Loops:** Hoenn's maps join up in loops, but lengthening one map shows nothing on foot (the game only loads the
  neighbours) and the soaring map draws every map at its old size, so any route may grow on its own.
- **Repainted old tiles** (not the added part) show from the air only after `soarmap.py --export`; the plan says so.
  They also change the soar kit's pack id (flow 60). Lengthening alone changes neither.
- **Resizing in Porymap** a map listed in `jade/input/map_stretch.json` stops soarmap.py with a message: use the editor.
- **Saves:** a save made on a lengthened map puts the player at the old position. Save elsewhere first.
- **In the game so far (G25-c to G25-f):** Routes 101, 102, 117, 118 and 122 are bigger, 107 has a sandbank with quiet water; Route 117 has an empty house for quest givers,
  and a filler building in Rustboro and one in Slateport got a door. Rooms aren't made in the page: they were added by hand at
  the end of their town's map group, and the page's doors lead to them.
- **Route 118 (G25-e):** a wider bay to surf across, and a hidden channel to a hermit's house in Mauville. A door in a wall that has none
  needs its own metatile and opening picture (`src/field_door.c`), or the wrong wall flashes above it as it opens.
- **Hidden places (G25-g):** new maps with no way in on foot, reached by soaring: a glade, a lake, a spring, a hollow with a cave room, a meadow, a clearing, a mountain trail of two maps and a river gorge with a house. They do show on the soaring map
  (flow 60, "Hidden places"); other new maps don't.
- **Layout check:** `jade/tools/layout_check.py` compares a drawn map with the original game's maps and lists tiles that don't fit their
  neighbours. Run it on every map that is drawn and look at what it lists (KNOWLEDGE.md "Layout check").
- **Scenes that cross a map:** the page doesn't know them. Mr. Briney's boat sails tile by tile over Routes 104, 105, 106, 107, 108 and 109 (107: row 8,
  end to end), so those maps can't be lengthened along its course or get rocks on it without changing `Movement_SailTo...` too.
- **New maps** go at the end of `gMapGroup_TownsAndRoutes`, so old saves keep their map numbers. They have no wild
  Pokémon and show the copied map's name until given their own.

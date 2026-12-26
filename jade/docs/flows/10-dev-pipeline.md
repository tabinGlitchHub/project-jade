# 10 Dev pipeline

How a change becomes a tested ROM, and how the user's data (Showdown pastes, movepool lists)
gets in. Commands are `jade <cmd>` (= `py jade/tools/jade.py <cmd>`).

```mermaid
flowchart TD
    E["Edit files on Windows<br/>repo root = project-jade/"]
    B["jade build"]
    S["sync: git status + last dirty list<br/>copy only files whose SHA-1 differs<br/>→ WSL /root/jade-build/pokeemerald"]
    M["make -j22 DINFO=1 in WSL<br/>~2 min full, ~15 s no-op"]
    O["out/project-jade.gba + .elf + .map"]
    DU["dump: gdb reads the ELF<br/>→ jade/data/gamedata.json"]
    T["Data tools: learnset, validate,<br/>pss-audit, where, route"]
    C["jade check<br/>make check, ~11 min<br/>--filter test/x.c"]
    G["jade play → mGBA in-game check<br/>Select on title = quick start<br/>R+Start → Scripts → Jade battle test<br/>jade play --battle: boots into it<br/>jade play --rogue: Oldale, rogue Zorua test<br/>jade play --dexnav: Route 102 grass, DexNav ready<br/>jade play --soar: League door, holding the title, Eon Flute<br/>jade play --riki: Route 106, Riki's door<br/>jade play --granite: Route 106, Granite Cave door, Zorua meeting 2<br/>jade play --net: Slateport museum door, Zorua meeting 3<br/>jade play --meteor: Meteor Falls, Zorua meeting 4<br/>jade play --shelly: Weather Institute, Zorua meeting 5<br/>jade play --hideout: Magma Hideout 4F, Zorua meeting 6<br/>jade play --pillar: Sky Pillar's summit, Zorua meeting 7<br/>jade play --sooto: Sootopolis after Rayquaza, Zorua meeting 8<br/>jade play --lisia: Slateport north exit, Lisia's show"]
    P["commit / push<br/>only when the user asks"]

    E --> B --> S --> M --> O --> DU --> T
    O --> G
    E --> C
    C -->|"0 unexpected failures"| P
    G --> P

    subgraph IN["User data in"]
        SD["Showdown paste<br/>=== TRAINER_X === + Difficulty:"]
        V["jade validate / apply --dry-run<br/>names, Level:, legal moves"]
        A["jade apply<br/>→ src/data/trainers.party<br/>header copied from Normal"]
        TP["jade trainers<br/>local page: group › trainer › team › Pokémon › field<br/>→ jade/input/trainers.json"]
        TA["jade trainers apply<br/>→ marked blocks in trainers.party<br/>(old block kept in a comment)"]
        MP["jade movepool<br/>local page: level-up / TM / egg,<br/>legal + all moves<br/>→ jade/input/movepools.json"]
        LS["jade movepools apply<br/>→ marked arrays in gen_6.h, egg_moves.h,<br/>all_learnables.json<br/>(warns: evolve-by-move lost)"]
        AF["ability_fix.py, in every build + trainers apply<br/>a set with an ability its species lost<br/>→ best legal fit (or orb → Leftovers),<br/>review: lines for team changes<br/>→ jade/reports/ability_fixes.md"]
        SD --> V --> A
        MP --> LS
        TP --> TA
        LS -.->|"abilities changed"| AF
        AF --> TA
        PL["jade placer<br/>local page: wild slots, statics, items<br/>→ jade/input/placements.json<br/>(stale tab: save refused, reload)"]
        PA["jade placements apply<br/>vanilla wild table + placements<br/>→ wild_encounters.json, jade_statics.inc,<br/>map objects, hidden items, flags<br/>(extra flags in SaveBlock3 once the free ones ran out),<br/>Mega Stones hidden until the Theta chapter ends,<br/>generated test"]
        PL --> PA
    end
    A --> E
    LS --> E
    TA --> E
    PA --> E

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class E,B,S,M,O,DU,T,C,SD,V,A,TP,TA,MP,LS,PL,PA,P,AF done
    class G risk
```

Rules that matter:
- Never run `make` over `/mnt/c`: it takes minutes just to scan files.
- `gamedata.json` is regenerated on every build from what actually compiled. Never edit it by hand.
- `src/data/wild_encounters.json` and `data/scripts/jade_statics.inc` are written by `placements apply`:
  change placements.json (the placer page), not them.
- The repo is public: no ROM, save or `out/` file is ever committed (.gitignore covers them).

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
    G["jade play → mGBA in-game check<br/>Select on title = quick start<br/>R+Start → Scripts → Jade battle test<br/>jade play --battle: boots into it"]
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
        MP["Movepool list<br/>Species: +Move @ level"]
        LS["edit gen_6.h / all_learnables.json"]
        SD --> V --> A
        MP --> LS
    end
    A --> E
    LS --> E

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef todo fill:#f1f3f5,stroke:#868e96,color:#000
    classDef risk fill:#e7f5ff,stroke:#1971c2,color:#000
    class E,B,S,M,O,DU,T,C,SD,V,A,MP,LS,P done
    class G risk
```

Rules that matter:
- Never run `make` over `/mnt/c`: it takes minutes just to scan files.
- `gamedata.json` is regenerated on every build from what actually compiled. Never edit it by hand.
- The repo is public: no ROM, save or `out/` file is ever committed (.gitignore covers them).

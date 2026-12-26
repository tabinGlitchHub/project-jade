# 98 Mail delivery and holiday gifts

Goal 22. **Built 2026-12-26, not playtested by the user:** the Mail Box, the rolls, Delibird's scene, the gift page.
Later the same day (G22-c): fixed senders with fixed odds, and the gift list (155 gifts after the user's edit of 2026-12-27). **Not built:** the holiday gifts.
Code: `src/jade_mail.c`, `include/constants/jade_mail.h` (the numbers), `data/scripts/jade_mail.inc`; tests `test/jade_mail.c`.
Try it: `jade.py play --mail` (a delivery every 10 steps). Captures:
`jade.py shot mail jade/tools/shot/mail_delivery.txt` and `mail_box.txt`. Background: [MAIL_DELIVERY.md](../design/MAIL_DELIVERY.md).

```mermaid
flowchart TD
    MOM["Mom in Littleroot after the Pokédex, or at home in an older save:<br/>gives the MAIL BOX (key item 929), FLAG_JADE_MAIL_BOX"] --> STEP["every step counts, anywhere<br/>VAR_JADE_MAIL_STEPS"]
    STEP -->|"1500 steps"| ROLL{"10%?"}
    ROLL -->|"no"| STEP
    ROLL -->|"yes"| WHO["the sender, by the fixed odds: only those met,<br/>with a gift that can come; the rest leave<br/>their share to the others"]
    WHO --> PICK["one of the sender's gifts, by its odds;<br/>conditions and once-only as set on the page<br/>(SaveBlock3 jadeMailGiven)"]
    WHO -->|"nobody"| STEP
    PICK --> SAFE{"on foot in a town, city or route?<br/>no DexNav search, Safari game or partner"}
    SAFE -->|"no"| WAIT["the gift waits: VAR_JADE_MAIL_PENDING"] --> SAFE
    SAFE -->|"yes"| FLY["the player looks up; Delibird flies down<br/>from the top of the screen with the present"]
    FLY --> BAG{"room in the Bag?"}
    BAG -->|"yes"| GIVE["the present is handed over: item, then the sender's message"]
    BAG -->|"no"| BACK["Delibird keeps it, back in 250 steps"]
    GIVE --> LEAVE["Delibird flies off"] --> STEP
    BACK --> LEAVE
    PAGE["jade.py mail: the gift page<br/>jade/input/mail.json"] --> APPLY["jade.py mail apply<br/>src/data/jade_mail_gifts.h"] --> PICK
    NURSE["Pokémon Center nurse"] --> DATE{"a gift date on the cartridge clock,<br/>not yet claimed this year?"}
    DATE -->|"yes"| HG["holiday greeting and gift"]
    DATE -->|"no"| HEAL["the usual healing"]
    HG --> HEAL
    LIST["Q: which dates, which gifts"] -.-> DATE

    classDef done fill:#d3f9d8,stroke:#2b8a3e,color:#000
    classDef proposed fill:#fff3bf,stroke:#e67700,color:#000
    classDef question fill:#ffe3e3,stroke:#c92a2a,color:#000
    class MOM,STEP,ROLL,WHO,PICK,SAFE,WAIT,FLY,BAG,GIVE,LEAVE,BACK,PAGE,APPLY done
    class NURSE,DATE,HG,HEAL proposed
    class LIST question
```

- **Senders (user, 2026-12-26; `SENDERS` in `jade/tools/mail.py`, meetings in `JadeMail_HasMetSender` and
  `JadeChampion_HasMet`):**

  | Sender | Before the first title | After it | Joins |
  |---|---|---|---|
  | Mom | 30% | 30% | from the start |
  | Dad | 15% | 15% | the scene at Petalburg's Gym |
  | Prof. Birch | 5% | 5% | from the start |
  | May (the rival) | 14% | 10% | from the start |
  | Wally | 12% | 10% | Petalburg |
  | Steven | 12% | one of the champions | his letter in Granite Cave |
  | Devon | 12% | 10% | Mr. Stone gives the PokéNav |
  | A random champion | - | 20%, split evenly | Wallace: Cave of Origin; Lisia: her Slateport show; Scott: Petalburg; Vito: Victory Road; the Elite Four: beaten; Red, Leaf, Blue, Drake of the Orange Islands: faced in the champion room (`VAR_JADE_CHAMPIONS_MET`), won or lost |

  "After" stays on once the player has been champion, title or not (`FLAG_JADE_CHAMPION_ONCE`). Wally is left out of
  the random champions, since he has his own share (Claude's choice).
- **The page** groups the gifts by sender and keeps each sender's odds at 100: moving one slider shares the rest among
  the unlocked gifts in proportion. "Of all mail" is a gift's real share once everyone is met. The free notes are not read by the game: `mail check`
  lists them, and Claude builds the conditions they ask for (`CONDITIONS` in `jade/tools/mail.py`).
- **"After the Theta chapter"** (G22-d) reads `VAR_JADE_THETA`'s stage, since no flag marks its end (`JADE_MAIL_AFTER_THETA`). Fit for Mega
  Stones: the Mega Ring comes in that chapter, and placed stones appear at its end.
- **A gift's slot** is its bit in the save. It is never reused, so removing a gift can't mark another as received.
- A TM the player already has arrives as a Rare Candy (G17-e).

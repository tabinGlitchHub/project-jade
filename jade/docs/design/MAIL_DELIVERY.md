# Mail delivery and holiday gifts (goal 22): assessment

2026-12-26, written before building. M1, M2, M3 and M5 were built the same day (the flow has the result); M4, the holiday
gifts, is not. Verdict: both are feasible; old saves keep working. Flow: [98](../flows/98-mail-delivery.md).

## What the game already has

| Need | Already there |
|---|---|
| Mom's hand-over | Her Littleroot scene after the Pokédex stays; since G21-i she gives nothing in it (`LittlerootTown_EventScript_GiveRunningShoes`) |
| A roll every X steps | `TryStartStepCountScript` (`src/field_control_avatar.c`) already runs the League's and the Theta chapter's step calls; `JadeChampion_GetStepScript` is the same shape (count, limit, chance, allowed maps) |
| Delibird sprite | `graphics/pokemon/delibird/overworld.png`, usable as `OBJ_EVENT_GFX_SPECIES(DELIBIRD)` |
| Flying in and out | Fly's bird (`SpriteCB_FlyBirdSwoopDown`, `src/field_effect.c`) is the model; it is a private effect tied to the player's sprite, so Delibird gets its own small effect |
| Giving items | `giveitem`, with the duplicate-TM rule (G17-e) |
| The date | `OW_USE_FAKE_RTC` is FALSE: the game reads the cartridge clock, which holds year, month and day |
| The nurse | One shared script, `Common_EventScript_PkmnCenterNurse` (`data/scripts/pkmn_center_nurse.inc`), so one hook covers the Hoenn centers |

## To build

1. **M1 Mail Box:** key item 929 with its own icon and Mom's lines. A save already past the scene needs another way to
   get it (Mom at home).
2. **M2 Deliveries:** `src/jade_mail.c`: step counter, roll, gift table (sender, item, amount, weight, story condition,
   once or repeatable, message), pending gift. Tests on the picking rules.
3. **M3 Delibird scene:** the fly-in effect, the hand-over, the fly-off. The largest piece, and the one that needs playtesting.
4. **M4 Holiday gifts:** date table and the nurse hook. Independent of M1 to M3.
5. **M5** a `play --mail` boot and capture script.

Save data: two free vars for the step counter and the pending gift, one flag per once-only gift, and the last claimed
year per holiday (a byte each, appended to SaveBlock3 or in free vars). Old saves load them as zero.

## Things to watch

- **Where Delibird can land:** not while surfing, diving, biking, in a cave or building, in the Safari Zone, or with a
  DexNav search running. A roll won there stays pending.
- **Sprites:** a follower and visible wild Pokémon use palettes and object slots. The step scripts already clear wild
  Pokémon before a scene (`OWE_DespawnForCutscene`), but shinies must not be lost to a delivery: check what it spares.
- **Order of calls:** story calls and match calls share the step hook; mail goes after the story ones.
- **Balance:** repeatable gifts are farmable by walking. The gift list should mark what is once-only.
- **Nuzlocke:** a gift Pokémon or egg would need a rule; items don't.
- **Dates:** read the cartridge clock's own date, not the in-game day count, which starts from the clock Mom has the
  player set. In mGBA it follows the PC's date (checked 2026-12-27); on a flash cartridge a new game
  resets the clock to 2000 (`RtcReset`), so dates would be wrong there. Changing the PC's date gets the gift early; that
  can't be prevented. With a dead clock no gift is given.

## Answers (user, 2026-12-26: "go with your suggestions", with rarer rolls)

| ID | Question | Decision |
|---|---|---|
| ML-1 | X and the odds | a roll every **1500 steps, 10%** (the user's numbers) |
| ML-2 | Surfing or biking when a delivery comes | it waits until the player is on foot |
| ML-3 | Holiday gifts: every year or once per save | every year |
| ML-4 | Only on the day, or a window | the day itself, plus a longer window from Christmas to New Year |
| ML-5 | After a lost Nuzlocke run, can this year's holiday gift come again | yes, it is a new game |

M4 was built on 2026-12-27 (G22-e); the dates and gifts are in [flow 98](../flows/98-mail-delivery.md).

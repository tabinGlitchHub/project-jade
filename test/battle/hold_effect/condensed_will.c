#include "global.h"
#include "test/battle.h"

// Project Jade (G10-c): the Condensed Will, Zorua's held item.

ASSUMPTIONS
{
    ASSUME(gItemsInfo[ITEM_CONDENSED_WILL].holdEffect == HOLD_EFFECT_CONDENSED_WILL);
    ASSUME(GetMoveCategory(MOVE_SCRATCH) == DAMAGE_CATEGORY_PHYSICAL);
    ASSUME(GetMoveCategory(MOVE_SWIFT) == DAMAGE_CATEGORY_SPECIAL);
}

TEST("Condensed Will: works only on base-stage Pokemon that evolve")
{
    EXPECT(IsCondensedWillSpecies(SPECIES_ZORUA));
    EXPECT(IsCondensedWillSpecies(SPECIES_ZORUA_HISUI));
    EXPECT(IsCondensedWillSpecies(SPECIES_SCYTHER));    // two possible evolutions
    EXPECT(IsCondensedWillSpecies(SPECIES_CHARMANDER)); // first of three stages
    EXPECT(IsCondensedWillSpecies(SPECIES_CATERPIE));
    EXPECT(IsCondensedWillSpecies(SPECIES_PICHU));      // a baby is a base stage
    EXPECT(!IsCondensedWillSpecies(SPECIES_ZOROARK));   // final stage
    EXPECT(!IsCondensedWillSpecies(SPECIES_CHARMELEON)); // middle stage
    EXPECT(!IsCondensedWillSpecies(SPECIES_PIKACHU));   // evolves, but from Pichu
    EXPECT(!IsCondensedWillSpecies(SPECIES_TAUROS));    // never evolves
    EXPECT(IsCondensedWillSpecies(SPECIES_ZORUA));      // again, after other species (the cached answer)
}

TEST("Condensed Will: the holder can't evolve; it does nothing on other Pokemon")
{
    static const struct { enum Species species; u8 level; enum Item item; enum Species evolved; } cases[] =
    {
        { SPECIES_ZORUA,      30, ITEM_NONE,           SPECIES_ZOROARK },
        { SPECIES_ZORUA,      30, ITEM_CONDENSED_WILL, SPECIES_NONE },
        { SPECIES_CHARMANDER, 16, ITEM_CONDENSED_WILL, SPECIES_NONE },
        { SPECIES_CHARMELEON, 36, ITEM_CONDENSED_WILL, SPECIES_CHARIZARD },
    };
    struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][0];

    for (u32 j = 0; j < ARRAY_COUNT(cases); j++)
    {
        bool32 canStopEvo = TRUE;
        enum Item item = cases[j].item;

        CreateMon(mon, cases[j].species, cases[j].level, 0, OTID_STRUCT_RANDOM_NO_SHINY);
        SetMonData(mon, MON_DATA_HELD_ITEM, &item);
        EXPECT_EQ(GetEvolutionTargetSpecies(mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, &canStopEvo, CHECK_EVO), cases[j].evolved);
    }
}

SINGLE_BATTLE_TEST("Condensed Will: x1.5 Attack and Sp. Atk for an eligible holder", s16 damage)
{
    enum Move move = MOVE_NONE;
    enum Item item = ITEM_NONE;

    PARAMETRIZE { move = MOVE_SCRATCH; item = ITEM_CONDENSED_WILL; }
    PARAMETRIZE { move = MOVE_SCRATCH; item = ITEM_NONE; }
    PARAMETRIZE { move = MOVE_SWIFT;   item = ITEM_CONDENSED_WILL; }
    PARAMETRIZE { move = MOVE_SWIFT;   item = ITEM_NONE; }

    GIVEN {
        PLAYER(SPECIES_ZORUA) { Item(item); Moves(MOVE_SCRATCH, MOVE_SWIFT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[1].damage, Q_4_12(1.5), results[0].damage);
        EXPECT_MUL_EQ(results[3].damage, Q_4_12(1.5), results[2].damage);
    }
}

SINGLE_BATTLE_TEST("Condensed Will: x1.5 Defense and Sp. Def for an eligible holder", s16 damage)
{
    enum Move move = MOVE_NONE;
    enum Item item = ITEM_NONE;

    PARAMETRIZE { move = MOVE_SCRATCH; item = ITEM_CONDENSED_WILL; }
    PARAMETRIZE { move = MOVE_SCRATCH; item = ITEM_NONE; }
    PARAMETRIZE { move = MOVE_SWIFT;   item = ITEM_CONDENSED_WILL; }
    PARAMETRIZE { move = MOVE_SWIFT;   item = ITEM_NONE; }

    GIVEN {
        PLAYER(SPECIES_ZORUA) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_SCRATCH, MOVE_SWIFT); }
    } WHEN {
        TURN { MOVE(opponent, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, opponent);
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(1.5), results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Condensed Will: no boost for a Pokemon it doesn't work on", s16 damage)
{
    enum Species species = SPECIES_NONE;
    enum Item item = ITEM_NONE;

    PARAMETRIZE { species = SPECIES_ZOROARK;    item = ITEM_CONDENSED_WILL; }
    PARAMETRIZE { species = SPECIES_ZOROARK;    item = ITEM_NONE; }
    PARAMETRIZE { species = SPECIES_CHARMELEON; item = ITEM_CONDENSED_WILL; }
    PARAMETRIZE { species = SPECIES_CHARMELEON; item = ITEM_NONE; }

    GIVEN {
        PLAYER(species) { Item(item); Moves(MOVE_SCRATCH); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
    }
}

#include "global.h"
#include "event_data.h"
#include "test/overworld_script.h"
#include "test/test.h"

// Project Jade (G3-i): the event tickets come from post-game NPCs (data/scripts/jade_tickets.inc).
// The talk scripts show messages, which the immediate script context can't run, so these tests
// cover the parts that decide what happens: the gates before any message, and what each ticket unlocks.

static void ClearTicketFlags(void)
{
    FlagClear(FLAG_SYS_GAME_CLEAR);
    FlagClear(FLAG_ENABLE_SHIP_SOUTHERN_ISLAND);
    FlagClear(FLAG_ENABLE_SHIP_FARAWAY_ISLAND);
    FlagClear(FLAG_ENABLE_SHIP_BIRTH_ISLAND);
    FlagClear(FLAG_ENABLE_SHIP_NAVEL_ROCK);
    FlagClear(FLAG_RECEIVED_OLD_SEA_MAP);
    FlagClear(FLAG_RECEIVED_AURORA_TICKET);
    FlagClear(FLAG_RECEIVED_MYSTIC_TICKET);
}

TEST("Event tickets: no NPC gives one before the Hall of Fame (G3-i)")
{
    ClearTicketFlags();
    RUN_OVERWORLD_SCRIPT(
        call JadeTickets_EventScript_BrineyOldSeaMap;
        call JadeTickets_EventScript_ScientistAuroraTicket;
        call JadeTickets_EventScript_OldLadyMysticTicket;
    );
    EXPECT(!FlagGet(FLAG_ENABLE_SHIP_FARAWAY_ISLAND));
    EXPECT(!FlagGet(FLAG_ENABLE_SHIP_BIRTH_ISLAND));
    EXPECT(!FlagGet(FLAG_ENABLE_SHIP_NAVEL_ROCK));
    EXPECT(!FlagGet(FLAG_RECEIVED_OLD_SEA_MAP));
    EXPECT(!FlagGet(FLAG_RECEIVED_AURORA_TICKET));
    EXPECT(!FlagGet(FLAG_RECEIVED_MYSTIC_TICKET));
}

TEST("Event tickets: an NPC who already gave a ticket goes back to their usual talk (G3-i)")
{
    ClearTicketFlags();
    FlagSet(FLAG_SYS_GAME_CLEAR);
    FlagSet(FLAG_RECEIVED_OLD_SEA_MAP);
    FlagSet(FLAG_RECEIVED_AURORA_TICKET);
    FlagSet(FLAG_RECEIVED_MYSTIC_TICKET);
    RUN_OVERWORLD_SCRIPT(
        call JadeTickets_EventScript_BrineyOldSeaMap;
        call JadeTickets_EventScript_ScientistAuroraTicket;
        call JadeTickets_EventScript_OldLadyMysticTicket;
        setvar VAR_RESULT, 7;
    );
    // Reaching the setvar means each call returned instead of ending the script with a message.
    EXPECT_EQ(gSpecialVar_Result, 7);
    EXPECT(!FlagGet(FLAG_ENABLE_SHIP_FARAWAY_ISLAND));
    EXPECT(!FlagGet(FLAG_ENABLE_SHIP_BIRTH_ISLAND));
    EXPECT(!FlagGet(FLAG_ENABLE_SHIP_NAVEL_ROCK));
}

TEST("Event tickets: each ticket opens its ferry route at Lilycove (G3-i)")
{
    ClearTicketFlags();
    RUN_OVERWORLD_SCRIPT(
        call JadeTickets_EventScript_UnlockEonTicket;
        call JadeTickets_EventScript_UnlockOldSeaMap;
        call JadeTickets_EventScript_UnlockAuroraTicket;
        call JadeTickets_EventScript_UnlockMysticTicket;
    );
    EXPECT(FlagGet(FLAG_ENABLE_SHIP_SOUTHERN_ISLAND));
    EXPECT(FlagGet(FLAG_ENABLE_SHIP_FARAWAY_ISLAND));
    EXPECT(FlagGet(FLAG_ENABLE_SHIP_BIRTH_ISLAND));
    EXPECT(FlagGet(FLAG_ENABLE_SHIP_NAVEL_ROCK));
    EXPECT(FlagGet(FLAG_RECEIVED_OLD_SEA_MAP));
    EXPECT(FlagGet(FLAG_RECEIVED_AURORA_TICKET));
    EXPECT(FlagGet(FLAG_RECEIVED_MYSTIC_TICKET));
}

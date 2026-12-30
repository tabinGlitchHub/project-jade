#ifndef GUARD_CONSTANTS_JADE_MAIL_H
#define GUARD_CONSTANTS_JADE_MAIL_H

#include "constants/jade_champion.h"

// Project Jade (G22): Mail delivery's numbers (user, 2026-12-26).
#define JADE_MAIL_ROLL_STEPS   7500 // steps between two rolls (user 2026-12-31: 5 times the old 1500)
#define JADE_MAIL_ROLL_CHANCE  10   // %
#define JADE_MAIL_RETRY_STEPS  250  // steps until Delibird comes back when the Bag was full
#define JADE_MAIL_MAX_GIFTS    256  // slots (a bit each in SaveBlock3); jade/tools/mail.py has the same number
// A gift's `flag` when it waits for the end of the Theta chapter: that is a stage of VAR_JADE_THETA, not a flag.
#define JADE_MAIL_AFTER_THETA  0xFFFF
#define JADE_MAIL_TEST_SLOT    0xFFE // the test boot's own present, used while the gift list is empty

// Who can send a present. Their names and odds are in src/data/jade_mail_gifts.h (jade/tools/mail.py SENDERS); when
// the player has met them is in src/jade_mail.c. The champions share one draw: their id is
// JADE_MAIL_SENDER_CHAMPION + JADE_CHAMP_*.
#define JADE_MAIL_SENDER_MOM       0
#define JADE_MAIL_SENDER_DAD       1
#define JADE_MAIL_SENDER_BIRCH     2
#define JADE_MAIL_SENDER_RIVAL     3
#define JADE_MAIL_SENDER_WALLY     4
#define JADE_MAIL_SENDER_DEVON     5
#define JADE_MAIL_SENDER_CHAMPION  6
#define JADE_MAIL_SENDER_COUNT     (JADE_MAIL_SENDER_CHAMPION + JADE_CHAMP_COUNT)

#endif // GUARD_CONSTANTS_JADE_MAIL_H

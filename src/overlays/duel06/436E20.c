#include "common.h"
#include "game/board.h"
#include "duel06.h"

// Entry point: run the handler for the event this overlay was called with.
void duel06_OvlMain(void) {
    ovlEventCall(&duel06_OvlEntryTbl, omovlevtno);
}

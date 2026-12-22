#include "common.h"
#include "game/board.h"
#include "duel03.h"

OvlEntrypoint duel03_OvlEntryTbl[] = {
    { 0, duel03_GameStart },
    { 1, duel03_BoardStart0 },
    { 2, duel03_BoardStart1 },
    { 3, duel03_BoardResume },
    { -1, NULL }
};

// Entry point: run the handler for the event this overlay was called with.
void duel03_OvlMain(void) {
    ovlEventCall(duel03_OvlEntryTbl, omovlevtno);
}

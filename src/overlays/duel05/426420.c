#include "common.h"

extern OvlEntrypoint duel05_OvlEntryTbl;

// Entry point: run the handler for the event this overlay was called with.
void duel05_OvlMain(void) {
    ovlEventCall(&duel05_OvlEntryTbl, omovlevtno);
}

#include "common.h"

extern OvlEntrypoint duel10_OvlEntryTbl;

// Entry point: run the handler for the event this overlay was called with.
void duel10_OvlMain(void) {
    ovlEventCall(&duel10_OvlEntryTbl, omovlevtno);
}
